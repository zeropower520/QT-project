#include "network/NetworkManager.h"
#include "database/DatabaseManager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QFileInfo>
#include <QHttpMultiPart>
#include <QUrl>
#include <QUrlQuery>
#include <QHostAddress>
#include <QTcpSocket>
#include <QTcpServer>
#include <QAbstractSocket>
#include <QDebug>

NetworkManager::NetworkManager(QObject* parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_tcpServer(new QTcpServer(this))
    , m_tcpSocket(nullptr)
    , m_isConnected(false)
{
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &NetworkManager::onHttpFinished);
}

NetworkManager::~NetworkManager()
{
    stopTcpServer();
    disconnectFromTcpServer();
}

bool NetworkManager::startTcpServer(quint16 port)
{
    if (m_tcpServer->listen(QHostAddress::Any, port)) {
        connect(m_tcpServer, &QTcpServer::newConnection, this, &NetworkManager::onTcpNewConnection);
        qDebug() << "TCP server started on port" << port;
        return true;
    }
    
    qCritical() << "Failed to start TCP server:" << m_tcpServer->errorString();
    return false;
}

void NetworkManager::stopTcpServer()
{
    if (m_tcpServer->isListening()) {
        m_tcpServer->close();
        qDebug() << "TCP server stopped";
    }
}

bool NetworkManager::connectToTcpServer(const QString& host, quint16 port)
{
    if (m_tcpSocket) {
        m_tcpSocket->deleteLater();
    }
    
    m_tcpSocket = new QTcpSocket(this);
    
    connect(m_tcpSocket, &QTcpSocket::connected, this, &NetworkManager::tcpConnected);
    connect(m_tcpSocket, &QTcpSocket::disconnected, this, &NetworkManager::tcpDisconnected);
    connect(m_tcpSocket, &QTcpSocket::readyRead, this, &NetworkManager::onTcpReadyRead);
    connect(m_tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &NetworkManager::onTcpError);
    
    m_tcpSocket->connectToHost(host, port);
    
    if (m_tcpSocket->waitForConnected(5000)) {
        m_isConnected = true;
        return true;
    }
    
    m_isConnected = false;
    return false;
}

void NetworkManager::disconnectFromTcpServer()
{
    if (m_tcpSocket) {
        m_tcpSocket->disconnectFromHost();
        m_isConnected = false;
    }
}

void NetworkManager::sendHttpRequest(const QString& url, const QByteArray& data)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    if (data.isEmpty()) {
        m_networkManager->get(request);
    } else {
        m_networkManager->post(request, data);
    }
}

void NetworkManager::uploadBackup(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        emit httpError(tr("无法打开文件: %1").arg(filePath));
        return;
    }
    
    QByteArray fileData = file.readAll();
    file.close();
    
    QHttpMultiPart* multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    
    QHttpPart filePart;
    filePart.setHeader(QNetworkRequest::ContentDispositionHeader, 
                       QVariant("form-data; name=\"file\"; filename=\"" + QFileInfo(filePath).fileName() + "\""));
    filePart.setBody(fileData);
    
    multiPart->append(filePart);
    
    QNetworkRequest request(QUrl("http://localhost:8080/api/backup/upload"));
    QNetworkReply* reply = m_networkManager->post(request, multiPart);
    multiPart->setParent(reply);
    
    connect(reply, &QNetworkReply::uploadProgress, this, &NetworkManager::onUploadProgress);
}

void NetworkManager::downloadBackup(const QString& url, const QString& savePath)
{
    QNetworkRequest request(url);
    QNetworkReply* reply = m_networkManager->get(request);
    
    connect(reply, &QNetworkReply::downloadProgress, this, &NetworkManager::onDownloadProgress);
    
    connect(reply, &QNetworkReply::finished, [this, reply, savePath]() {
        if (reply->error() == QNetworkReply::NoError) {
            QFile file(savePath);
            if (file.open(QIODevice::WriteOnly)) {
                file.write(reply->readAll());
                file.close();
                emit httpFinished(file.readAll());
            } else {
                emit httpError(tr("无法保存文件: %1").arg(savePath));
            }
        } else {
            emit httpError(reply->errorString());
        }
        reply->deleteLater();
    });
}

void NetworkManager::syncMedicineData(const QString& url)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> medicines = db.getAllMedicines();
    
    QJsonArray medicineArray;
    for (const auto& medicine : medicines) {
        QJsonObject medObj;
        medObj["id"] = medicine.value("id").toInt();
        medObj["name"] = medicine.value("name").toString();
        medObj["specification"] = medicine.value("specification").toString();
        medObj["manufacturer"] = medicine.value("manufacturer").toString();
        medObj["price"] = medicine.value("price").toDouble();
        medObj["stock"] = medicine.value("stock").toInt();
        medObj["unit"] = medicine.value("unit").toString();
        medicineArray.append(medObj);
    }
    
    QJsonObject rootObj;
    rootObj["medicines"] = medicineArray;
    rootObj["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    QJsonDocument doc(rootObj);
    QByteArray jsonData = doc.toJson();
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply* reply = m_networkManager->post(request, jsonData);
    
    connect(reply, &QNetworkReply::uploadProgress, [this](qint64 sent, qint64 total) {
        int percentage = total > 0 ? static_cast<int>((sent * 100) / total) : 0;
        emit syncProgress(percentage);
    });
    
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            emit syncFinished(true);
        } else {
            emit syncFinished(false);
            emit httpError(reply->errorString());
        }
        reply->deleteLater();
    });
}

bool NetworkManager::isConnected() const
{
    return m_isConnected;
}

void NetworkManager::onHttpFinished()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {
        return;
    }
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        emit httpFinished(data);
    } else {
        emit httpError(reply->errorString());
    }
    
    reply->deleteLater();
}

void NetworkManager::onHttpError(QNetworkReply::NetworkError error)
{
    Q_UNUSED(error);
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (reply) {
        emit httpError(reply->errorString());
    }
}

void NetworkManager::onTcpNewConnection()
{
    QTcpSocket* clientSocket = m_tcpServer->nextPendingConnection();
    
    connect(clientSocket, &QTcpSocket::readyRead, this, [this, clientSocket]() {
        QByteArray data = clientSocket->readAll();
        emit tcpDataReceived(data);
    });
    
    connect(clientSocket, &QTcpSocket::disconnected, clientSocket, &QTcpSocket::deleteLater);
    
    qDebug() << "New TCP connection from:" << clientSocket->peerAddress().toString();
}

void NetworkManager::onTcpReadyRead()
{
    if (m_tcpSocket) {
        QByteArray data = m_tcpSocket->readAll();
        emit tcpDataReceived(data);
    }
}

void NetworkManager::onTcpDisconnected()
{
    m_isConnected = false;
    qDebug() << "TCP disconnected";
}

void NetworkManager::onTcpError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error);
    if (m_tcpSocket) {
        emit tcpError(m_tcpSocket->errorString());
    }
}

void NetworkManager::onUploadProgress(qint64 sent, qint64 total)
{
    emit uploadProgress(sent, total);
}

void NetworkManager::onDownloadProgress(qint64 received, qint64 total)
{
    emit downloadProgress(received, total);
}

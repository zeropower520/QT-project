#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTcpServer>
#include <QTcpSocket>
#include <QVector>
#include <QVariantMap>

class NetworkManager : public QObject
{
    Q_OBJECT

public:
    explicit NetworkManager(QObject* parent = nullptr);
    ~NetworkManager();

    bool startTcpServer(quint16 port);
    void stopTcpServer();
    bool connectToTcpServer(const QString& host, quint16 port);
    void disconnectFromTcpServer();

    void sendHttpRequest(const QString& url, const QByteArray& data = QByteArray());
    void uploadBackup(const QString& filePath);
    void downloadBackup(const QString& url, const QString& savePath);
    void syncMedicineData(const QString& url);

    bool isConnected() const;

signals:
    void httpFinished(const QByteArray& data);
    void httpError(const QString& error);
    void tcpConnected();
    void tcpDisconnected();
    void tcpDataReceived(const QByteArray& data);
    void tcpError(const QString& error);
    void uploadProgress(qint64 sent, qint64 total);
    void downloadProgress(qint64 received, qint64 total);
    void syncProgress(int percentage);
    void syncFinished(bool success);

private slots:
    void onHttpFinished();
    void onHttpError(QNetworkReply::NetworkError error);
    void onTcpNewConnection();
    void onTcpReadyRead();
    void onTcpDisconnected();
    void onTcpError(QAbstractSocket::SocketError error);
    void onUploadProgress(qint64 sent, qint64 total);
    void onDownloadProgress(qint64 received, qint64 total);

private:
    QNetworkAccessManager* m_networkManager;
    QTcpServer* m_tcpServer;
    QTcpSocket* m_tcpSocket;
    bool m_isConnected;
};

#endif

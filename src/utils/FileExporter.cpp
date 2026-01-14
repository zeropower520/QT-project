#include "utils/FileExporter.h"
#include "database/DatabaseManager.h"
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QXmlStreamWriter>
#include <QDebug>

FileExporter::FileExporter(QObject* parent)
    : QObject(parent)
{
}

bool FileExporter::exportPatients(const QString& filePath, ExportFormat format)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> patients = db.getAllPatients();
    
    QStringList headers = {"ID", "姓名", "性别", "出生日期", "电话", "地址", "身份证号"};
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, patients, headers);
        case JSON:
            return exportToJSON(filePath, patients);
        case XML:
            return exportToXML(filePath, patients, "patients");
        default:
            return false;
    }
}

bool FileExporter::exportDoctors(const QString& filePath, ExportFormat format)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> doctors = db.getAllDoctors();
    
    QStringList headers = {"ID", "姓名", "性别", "职称", "电话", "科室ID", "科室名称"};
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, doctors, headers);
        case JSON:
            return exportToJSON(filePath, doctors);
        case XML:
            return exportToXML(filePath, doctors, "doctors");
        default:
            return false;
    }
}

bool FileExporter::exportMedicalRecords(const QString& filePath, ExportFormat format)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> records = db.getAllMedicalRecords();
    
    QStringList headers = {"ID", "病人ID", "医生ID", "诊断", "症状", "就诊日期", "费用"};
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, records, headers);
        case JSON:
            return exportToJSON(filePath, records);
        case XML:
            return exportToXML(filePath, records, "medical_records");
        default:
            return false;
    }
}

bool FileExporter::exportMedicines(const QString& filePath, ExportFormat format)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> medicines = db.getAllMedicines();
    
    QStringList headers = {"ID", "药品名称", "规格", "生产厂家", "价格", "库存", "单位"};
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, medicines, headers);
        case JSON:
            return exportToJSON(filePath, medicines);
        case XML:
            return exportToXML(filePath, medicines, "medicines");
        default:
            return false;
    }
}

bool FileExporter::exportAppointments(const QString& filePath, ExportFormat format)
{
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> appointments = db.getAllAppointments();
    
    QStringList headers = {"ID", "病人ID", "医生ID", "预约时间", "状态", "备注"};
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, appointments, headers);
        case JSON:
            return exportToJSON(filePath, appointments);
        case XML:
            return exportToXML(filePath, appointments, "appointments");
        default:
            return false;
    }
}

bool FileExporter::exportReport(const QString& filePath, const QVector<QVariantMap>& report, ExportFormat format)
{
    QStringList headers = report.isEmpty() ? QStringList() : report.first().keys();
    
    switch (format) {
        case CSV:
            return exportToCSV(filePath, report, headers);
        case JSON:
            return exportToJSON(filePath, report);
        case XML:
            return exportToXML(filePath, report, "report");
        default:
            return false;
    }
}

bool FileExporter::importPatients(const QString& filePath)
{
    QVector<QVariantMap> patients;
    
    if (filePath.endsWith(".csv")) {
        if (!importFromCSV(filePath, patients)) {
            emit importFinished(false, tr("CSV 导入失败"));
            return false;
        }
    } else if (filePath.endsWith(".json")) {
        if (!importFromJSON(filePath, patients)) {
            emit importFinished(false, tr("JSON 导入失败"));
            return false;
        }
    } else {
        emit importFinished(false, tr("不支持的文件格式"));
        return false;
    }
    
    DatabaseManager& db = DatabaseManager::instance();
    int successCount = 0;
    
    for (int i = 0; i < patients.size(); ++i) {
        const QVariantMap& patient = patients[i];
        
        bool result = db.insertPatient(
            patient.value("name").toString(),
            patient.value("gender").toString(),
            patient.value("birth_date").toDate(),
            patient.value("phone").toString(),
            patient.value("address").toString(),
            patient.value("id_card").toString()
        );
        
        if (result) {
            successCount++;
        }
        
        int progress = static_cast<int>((i + 1) * 100 / patients.size());
        emit importProgress(progress);
    }
    
    emit importFinished(true, tr("成功导入 %1 条病人记录").arg(successCount));
    return true;
}

bool FileExporter::importMedicines(const QString& filePath)
{
    QVector<QVariantMap> medicines;
    
    if (filePath.endsWith(".csv")) {
        if (!importFromCSV(filePath, medicines)) {
            emit importFinished(false, tr("CSV 导入失败"));
            return false;
        }
    } else if (filePath.endsWith(".json")) {
        if (!importFromJSON(filePath, medicines)) {
            emit importFinished(false, tr("JSON 导入失败"));
            return false;
        }
    } else {
        emit importFinished(false, tr("不支持的文件格式"));
        return false;
    }
    
    DatabaseManager& db = DatabaseManager::instance();
    int successCount = 0;
    
    for (int i = 0; i < medicines.size(); ++i) {
        const QVariantMap& medicine = medicines[i];
        
        bool result = db.insertMedicine(
            medicine.value("name").toString(),
            medicine.value("specification").toString(),
            medicine.value("manufacturer").toString(),
            medicine.value("price").toDouble(),
            medicine.value("stock").toInt(),
            medicine.value("unit").toString()
        );
        
        if (result) {
            successCount++;
        }
        
        int progress = static_cast<int>((i + 1) * 100 / medicines.size());
        emit importProgress(progress);
    }
    
    emit importFinished(true, tr("成功导入 %1 条药品记录").arg(successCount));
    return true;
}

bool FileExporter::exportToCSV(const QString& filePath, const QVector<QVariantMap>& data, const QStringList& headers)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit exportFinished(false, tr("无法打开文件: %1").arg(filePath));
        return false;
    }
    
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    
    out << headers.join(",") << "\n";
    
    for (int i = 0; i < data.size(); ++i) {
        const QVariantMap& row = data[i];
        QStringList values;
        
        for (const QString& header : headers) {
            values.append(escapeCSV(row.value(header).toString()));
        }
        
        out << values.join(",") << "\n";
        
        int progress = static_cast<int>((i + 1) * 100 / data.size());
        emit exportProgress(progress);
    }
    
    file.close();
    emit exportFinished(true, tr("CSV 导出成功"));
    return true;
}

bool FileExporter::exportToJSON(const QString& filePath, const QVector<QVariantMap>& data)
{
    QJsonArray jsonArray;
    
    for (const QVariantMap& item : data) {
        QJsonObject obj = QJsonObject::fromVariantMap(item);
        jsonArray.append(obj);
    }
    
    QJsonDocument doc(jsonArray);
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        emit exportFinished(false, tr("无法打开文件: %1").arg(filePath));
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    
    emit exportFinished(true, tr("JSON 导出成功"));
    return true;
}

bool FileExporter::exportToXML(const QString& filePath, const QVector<QVariantMap>& data, const QString& rootName)
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit exportFinished(false, tr("无法打开文件: %1").arg(filePath));
        return false;
    }
    
    QXmlStreamWriter xml(&file);
    xml.setAutoFormatting(true);
    
    xml.writeStartDocument();
    xml.writeStartElement(rootName);
    
    for (int i = 0; i < data.size(); ++i) {
        const QVariantMap& item = data[i];
        
        xml.writeStartElement("item");
        
        for (auto it = item.constBegin(); it != item.constEnd(); ++it) {
            xml.writeTextElement(it.key(), it.value().toString());
        }
        
        xml.writeEndElement();
        
        int progress = static_cast<int>((i + 1) * 100 / data.size());
        emit exportProgress(progress);
    }
    
    xml.writeEndElement();
    xml.writeEndDocument();
    
    file.close();
    emit exportFinished(true, tr("XML 导出成功"));
    return true;
}

bool FileExporter::importFromCSV(const QString& filePath, QVector<QVariantMap>& data)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    
    if (!in.atEnd()) {
        in.readLine();
    }
    
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList values = line.split(",");
        
        QVariantMap map;
        map["name"] = values.size() > 0 ? values[0] : "";
        map["gender"] = values.size() > 1 ? values[1] : "";
        map["birth_date"] = values.size() > 2 ? values[2] : "";
        map["phone"] = values.size() > 3 ? values[3] : "";
        map["address"] = values.size() > 4 ? values[4] : "";
        map["id_card"] = values.size() > 5 ? values[5] : "";
        
        data.append(map);
    }
    
    file.close();
    return true;
}

bool FileExporter::importFromJSON(const QString& filePath, QVector<QVariantMap>& data)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray fileData = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(fileData);
    
    if (doc.isArray()) {
        QJsonArray jsonArray = doc.array();
        
        for (const QJsonValue& value : jsonArray) {
            if (value.isObject()) {
                data.append(value.toObject().toVariantMap());
            }
        }
    }
    
    return true;
}

QString FileExporter::escapeCSV(const QString& value)
{
    QString result = value;
    
    if (result.contains(",") || result.contains("\"") || result.contains("\n")) {
        result = "\"" + result.replace("\"", "\"\"") + "\"";
    }
    
    return result;
}

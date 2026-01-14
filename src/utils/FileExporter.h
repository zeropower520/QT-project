#ifndef FILEEXPORTER_H
#define FILEEXPORTER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>
#include <QString>

class FileExporter : public QObject
{
    Q_OBJECT

public:
    enum ExportFormat {
        CSV,
        JSON,
        XML,
        PDF
    };

    explicit FileExporter(QObject* parent = nullptr);

    bool exportPatients(const QString& filePath, ExportFormat format);
    bool exportDoctors(const QString& filePath, ExportFormat format);
    bool exportMedicalRecords(const QString& filePath, ExportFormat format);
    bool exportMedicines(const QString& filePath, ExportFormat format);
    bool exportAppointments(const QString& filePath, ExportFormat format);
    bool exportReport(const QString& filePath, const QVector<QVariantMap>& report, ExportFormat format);

    bool importPatients(const QString& filePath);
    bool importMedicines(const QString& filePath);

signals:
    void exportProgress(int percentage);
    void exportFinished(bool success, const QString& message);
    void importProgress(int percentage);
    void importFinished(bool success, const QString& message);

private:
    bool exportToCSV(const QString& filePath, const QVector<QVariantMap>& data, const QStringList& headers);
    bool exportToJSON(const QString& filePath, const QVector<QVariantMap>& data);
    bool exportToXML(const QString& filePath, const QVector<QVariantMap>& data, const QString& rootName);
    
    bool importFromCSV(const QString& filePath, QVector<QVariantMap>& data);
    bool importFromJSON(const QString& filePath, QVector<QVariantMap>& data);
    
    QString escapeCSV(const QString& value);
};

#endif

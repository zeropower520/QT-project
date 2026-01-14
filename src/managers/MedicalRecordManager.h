#ifndef MEDICALRECORDMANAGER_H
#define MEDICALRECORDMANAGER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>
#include <QDate>

class MedicalRecordManager : public QObject
{
    Q_OBJECT

public:
    explicit MedicalRecordManager(QObject* parent = nullptr);

    bool addMedicalRecord(int patientId, int doctorId, const QString& diagnosis,
                          const QString& symptoms, const QDate& visitDate, double cost);
    bool updateMedicalRecord(int id, int patientId, int doctorId, const QString& diagnosis,
                            const QString& symptoms, const QDate& visitDate, double cost);
    bool deleteMedicalRecord(int id);

    bool addPrescription(int medicalRecordId, int medicineId, int quantity, const QString& usage);
    bool updatePrescription(int id, int medicalRecordId, int medicineId, int quantity, const QString& usage);
    bool deletePrescription(int id);

    QVariantMap getMedicalRecordById(int id);
    QVector<QVariantMap> getAllMedicalRecords();
    QVector<QVariantMap> getMedicalRecordsByPatient(int patientId);
    QVector<QVariantMap> getMedicalRecordsByDoctor(int doctorId);

    bool loadMedicalRecords();
    void refresh();

signals:
    void medicalRecordsChanged();
    void medicalRecordAdded(const QVariantMap& record);
    void medicalRecordUpdated(const QVariantMap& record);
    void medicalRecordDeleted(int id);

private:
    QVector<QVariantMap> m_records;
};

#endif

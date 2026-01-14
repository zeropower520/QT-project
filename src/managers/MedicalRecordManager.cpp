#include "managers/MedicalRecordManager.h"
#include "database/DatabaseManager.h"
#include <QDebug>
#include <QDate>

MedicalRecordManager::MedicalRecordManager(QObject* parent)
    : QObject(parent)
{
    loadMedicalRecords();
}

bool MedicalRecordManager::addMedicalRecord(int patientId, int doctorId, const QString& diagnosis,
                                             const QString& symptoms, const QDate& visitDate, double cost)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertMedicalRecord(patientId, doctorId, diagnosis, symptoms, visitDate, cost)) {
        return false;
    }
    
    if (loadMedicalRecords()) {
        emit medicalRecordsChanged();
        return true;
    }
    
    return false;
}

bool MedicalRecordManager::updateMedicalRecord(int id, int patientId, int doctorId, const QString& diagnosis,
                                                 const QString& symptoms, const QDate& visitDate, double cost)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateMedicalRecord(id, patientId, doctorId, diagnosis, symptoms, visitDate, cost)) {
        return false;
    }
    
    if (loadMedicalRecords()) {
        emit medicalRecordsChanged();
        return true;
    }
    
    return false;
}

bool MedicalRecordManager::deleteMedicalRecord(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deleteMedicalRecord(id)) {
        return false;
    }
    
    if (loadMedicalRecords()) {
        emit medicalRecordsChanged();
        emit medicalRecordDeleted(id);
        return true;
    }
    
    return false;
}

bool MedicalRecordManager::addPrescription(int medicalRecordId, int medicineId, int quantity, const QString& usage)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertPrescription(medicalRecordId, medicineId, quantity, usage)) {
        return false;
    }
    
    db.updateMedicineStock(medicineId, -quantity);
    
    return true;
}

bool MedicalRecordManager::updatePrescription(int id, int medicalRecordId, int medicineId, int quantity, const QString& usage)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updatePrescription(id, medicalRecordId, medicineId, quantity, usage)) {
        return false;
    }
    
    return true;
}

bool MedicalRecordManager::deletePrescription(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deletePrescription(id)) {
        return false;
    }
    
    return true;
}

QVariantMap MedicalRecordManager::getMedicalRecordById(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getMedicalRecordById(id);
}

QVector<QVariantMap> MedicalRecordManager::getAllMedicalRecords()
{
    return m_records;
}

QVector<QVariantMap> MedicalRecordManager::getMedicalRecordsByPatient(int patientId)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getMedicalRecordsByPatient(patientId);
}

QVector<QVariantMap> MedicalRecordManager::getMedicalRecordsByDoctor(int doctorId)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getMedicalRecordsByDoctor(doctorId);
}

bool MedicalRecordManager::loadMedicalRecords()
{
    DatabaseManager& db = DatabaseManager::instance();
    m_records = db.getAllMedicalRecords();
    
    for (auto& record : m_records) {
        int patientId = record.value("patient_id").toInt();
        int doctorId = record.value("doctor_id").toInt();
        
        QVariantMap patient = db.getPatientById(patientId);
        QVariantMap doctor = db.getDoctorById(doctorId);
        
        record["patient_name"] = patient.value("name").toString();
        record["doctor_name"] = doctor.value("name").toString();
    }
    
    return true;
}

void MedicalRecordManager::refresh()
{
    if (loadMedicalRecords()) {
        emit medicalRecordsChanged();
    }
}

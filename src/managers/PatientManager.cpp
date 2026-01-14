#include "managers/PatientManager.h"
#include "database/DatabaseManager.h"
#include <QDebug>
#include <QDate>

PatientManager::PatientManager(QObject* parent)
    : QObject(parent)
{
    loadPatients();
}

bool PatientManager::addPatient(const QString& name, const QString& gender, const QDate& birthDate,
                                 const QString& phone, const QString& address, const QString& idCard)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertPatient(name, gender, birthDate, phone, address, idCard)) {
        return false;
    }
    
    if (loadPatients()) {
        emit patientsChanged();
        return true;
    }
    
    return false;
}

bool PatientManager::updatePatient(int id, const QString& name, const QString& gender, const QDate& birthDate,
                                    const QString& phone, const QString& address, const QString& idCard)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updatePatient(id, name, gender, birthDate, phone, address, idCard)) {
        return false;
    }
    
    if (loadPatients()) {
        emit patientsChanged();
        return true;
    }
    
    return false;
}

bool PatientManager::deletePatient(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deletePatient(id)) {
        return false;
    }
    
    if (loadPatients()) {
        emit patientsChanged();
        emit patientDeleted(id);
        return true;
    }
    
    return false;
}

QVariantMap PatientManager::getPatientById(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getPatientById(id);
}

QVector<QVariantMap> PatientManager::getAllPatients()
{
    return m_patients;
}

QVector<QVariantMap> PatientManager::searchPatients(const QString& keyword)
{
    QVector<QVariantMap> result;
    
    for (const auto& patient : m_patients) {
        QString name = patient.value("name").toString().toLower();
        QString phone = patient.value("phone").toString().toLower();
        QString idCard = patient.value("id_card").toString().toLower();
        
        if (name.contains(keyword.toLower()) || 
            phone.contains(keyword.toLower()) || 
            idCard.contains(keyword.toLower())) {
            result.append(patient);
        }
    }
    
    return result;
}

bool PatientManager::loadPatients()
{
    DatabaseManager& db = DatabaseManager::instance();
    m_patients = db.getAllPatients();
    return true;
}

void PatientManager::refresh()
{
    if (loadPatients()) {
        emit patientsChanged();
    }
}

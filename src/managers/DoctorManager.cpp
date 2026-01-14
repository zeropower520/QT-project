#include "managers/DoctorManager.h"
#include "database/DatabaseManager.h"
#include <QDebug>

DoctorManager::DoctorManager(QObject* parent)
    : QObject(parent)
{
    loadDoctors();
}

bool DoctorManager::addDoctor(const QString& name, const QString& gender, const QString& title,
                              const QString& phone, int departmentId)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertDoctor(name, gender, title, phone, departmentId)) {
        return false;
    }
    
    if (loadDoctors()) {
        emit doctorsChanged();
        return true;
    }
    
    return false;
}

bool DoctorManager::updateDoctor(int id, const QString& name, const QString& gender, const QString& title,
                                 const QString& phone, int departmentId)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateDoctor(id, name, gender, title, phone, departmentId)) {
        return false;
    }
    
    if (loadDoctors()) {
        emit doctorsChanged();
        return true;
    }
    
    return false;
}

bool DoctorManager::deleteDoctor(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deleteDoctor(id)) {
        return false;
    }
    
    if (loadDoctors()) {
        emit doctorsChanged();
        emit doctorDeleted(id);
        return true;
    }
    
    return false;
}

QVariantMap DoctorManager::getDoctorById(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getDoctorById(id);
}

QVector<QVariantMap> DoctorManager::getAllDoctors()
{
    return m_doctors;
}

QVector<QVariantMap> DoctorManager::getDoctorsByDepartment(int departmentId)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getDoctorsByDepartment(departmentId);
}

QVector<QVariantMap> DoctorManager::searchDoctors(const QString& keyword)
{
    QVector<QVariantMap> result;
    
    for (const auto& doctor : m_doctors) {
        QString name = doctor.value("name").toString().toLower();
        QString title = doctor.value("title").toString().toLower();
        QString phone = doctor.value("phone").toString().toLower();
        
        if (name.contains(keyword.toLower()) || 
            title.contains(keyword.toLower()) || 
            phone.contains(keyword.toLower())) {
            result.append(doctor);
        }
    }
    
    return result;
}

bool DoctorManager::loadDoctors()
{
    DatabaseManager& db = DatabaseManager::instance();
    m_doctors = db.getAllDoctors();
    
    for (auto& doctor : m_doctors) {
        int deptId = doctor.value("department_id").toInt();
        QVariantMap dept = db.getDepartmentById(deptId);
        doctor["department_name"] = dept.value("name").toString();
    }
    
    return true;
}

void DoctorManager::refresh()
{
    if (loadDoctors()) {
        emit doctorsChanged();
    }
}

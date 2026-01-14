#include "managers/AppointmentManager.h"
#include "database/DatabaseManager.h"
#include <QDebug>
#include <QDateTime>

AppointmentManager::AppointmentManager(QObject* parent)
    : QObject(parent)
{
    loadAppointments();
}

bool AppointmentManager::addAppointment(int patientId, int doctorId, const QDateTime& appointmentTime,
                                         const QString& status, const QString& notes)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertAppointment(patientId, doctorId, appointmentTime, status, notes)) {
        return false;
    }
    
    if (loadAppointments()) {
        emit appointmentsChanged();
        return true;
    }
    
    return false;
}

bool AppointmentManager::updateAppointment(int id, int patientId, int doctorId, const QDateTime& appointmentTime,
                                               const QString& status, const QString& notes)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateAppointment(id, patientId, doctorId, appointmentTime, status, notes)) {
        return false;
    }
    
    if (loadAppointments()) {
        emit appointmentsChanged();
        return true;
    }
    
    return false;
}

bool AppointmentManager::deleteAppointment(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deleteAppointment(id)) {
        return false;
    }
    
    if (loadAppointments()) {
        emit appointmentsChanged();
        emit appointmentDeleted(id);
        return true;
    }
    
    return false;
}

bool AppointmentManager::addSchedule(int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertSchedule(doctorId, date, timeSlot, isAvailable)) {
        return false;
    }
    
    return true;
}

bool AppointmentManager::updateSchedule(int id, int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateSchedule(id, doctorId, date, timeSlot, isAvailable)) {
        return false;
    }
    
    return true;
}

bool AppointmentManager::deleteSchedule(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deleteSchedule(id)) {
        return false;
    }
    
    return true;
}

QVariantMap AppointmentManager::getAppointmentById(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getAppointmentById(id);
}

QVector<QVariantMap> AppointmentManager::getAllAppointments()
{
    return m_appointments;
}

QVector<QVariantMap> AppointmentManager::getAppointmentsByPatient(int patientId)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getAppointmentsByPatient(patientId);
}

QVector<QVariantMap> AppointmentManager::getAppointmentsByDoctor(int doctorId)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getAppointmentsByDoctor(doctorId);
}

QVector<QVariantMap> AppointmentManager::getSchedulesByDoctorAndDate(int doctorId, const QDate& date)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getSchedulesByDoctorAndDate(doctorId, date);
}

bool AppointmentManager::loadAppointments()
{
    DatabaseManager& db = DatabaseManager::instance();
    m_appointments = db.getAllAppointments();
    
    for (auto& appointment : m_appointments) {
        int patientId = appointment.value("patient_id").toInt();
        int doctorId = appointment.value("doctor_id").toInt();
        
        QVariantMap patient = db.getPatientById(patientId);
        QVariantMap doctor = db.getDoctorById(doctorId);
        
        appointment["patient_name"] = patient.value("name").toString();
        appointment["doctor_name"] = doctor.value("name").toString();
    }
    
    return true;
}

void AppointmentManager::refresh()
{
    if (loadAppointments()) {
        emit appointmentsChanged();
    }
}

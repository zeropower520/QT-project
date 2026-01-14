#ifndef APPOINTMENTMANAGER_H
#define APPOINTMENTMANAGER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>
#include <QDateTime>
#include <QDate>

class AppointmentManager : public QObject
{
    Q_OBJECT

public:
    explicit AppointmentManager(QObject* parent = nullptr);

    bool addAppointment(int patientId, int doctorId, const QDateTime& appointmentTime,
                        const QString& status, const QString& notes);
    bool updateAppointment(int id, int patientId, int doctorId, const QDateTime& appointmentTime,
                          const QString& status, const QString& notes);
    bool deleteAppointment(int id);

    bool addSchedule(int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable);
    bool updateSchedule(int id, int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable);
    bool deleteSchedule(int id);

    QVariantMap getAppointmentById(int id);
    QVector<QVariantMap> getAllAppointments();
    QVector<QVariantMap> getAppointmentsByPatient(int patientId);
    QVector<QVariantMap> getAppointmentsByDoctor(int doctorId);
    QVector<QVariantMap> getSchedulesByDoctorAndDate(int doctorId, const QDate& date);

    bool loadAppointments();
    void refresh();

signals:
    void appointmentsChanged();
    void appointmentAdded(const QVariantMap& appointment);
    void appointmentUpdated(const QVariantMap& appointment);
    void appointmentDeleted(int id);

private:
    QVector<QVariantMap> m_appointments;
};

#endif

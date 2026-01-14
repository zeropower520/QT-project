#ifndef PATIENTMANAGER_H
#define PATIENTMANAGER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>
#include <QDate>

class PatientManager : public QObject
{
    Q_OBJECT

public:
    explicit PatientManager(QObject* parent = nullptr);

    bool addPatient(const QString& name, const QString& gender, const QDate& birthDate,
                    const QString& phone, const QString& address, const QString& idCard);
    bool updatePatient(int id, const QString& name, const QString& gender, const QDate& birthDate,
                       const QString& phone, const QString& address, const QString& idCard);
    bool deletePatient(int id);

    QVariantMap getPatientById(int id);
    QVector<QVariantMap> getAllPatients();
    QVector<QVariantMap> searchPatients(const QString& keyword);

    bool loadPatients();
    void refresh();

signals:
    void patientsChanged();
    void patientAdded(const QVariantMap& patient);
    void patientUpdated(const QVariantMap& patient);
    void patientDeleted(int id);

private:
    QVector<QVariantMap> m_patients;
};

#endif

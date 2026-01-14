#ifndef DOCTORMANAGER_H
#define DOCTORMANAGER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>

class DoctorManager : public QObject
{
    Q_OBJECT

public:
    explicit DoctorManager(QObject* parent = nullptr);

    bool addDoctor(const QString& name, const QString& gender, const QString& title,
                   const QString& phone, int departmentId);
    bool updateDoctor(int id, const QString& name, const QString& gender, const QString& title,
                      const QString& phone, int departmentId);
    bool deleteDoctor(int id);

    QVariantMap getDoctorById(int id);
    QVector<QVariantMap> getAllDoctors();
    QVector<QVariantMap> getDoctorsByDepartment(int departmentId);
    QVector<QVariantMap> searchDoctors(const QString& keyword);

    bool loadDoctors();
    void refresh();

signals:
    void doctorsChanged();
    void doctorAdded(const QVariantMap& doctor);
    void doctorUpdated(const QVariantMap& doctor);
    void doctorDeleted(int id);

private:
    QVector<QVariantMap> m_doctors;
};

#endif

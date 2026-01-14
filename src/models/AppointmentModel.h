#ifndef APPOINTMENTMODEL_H
#define APPOINTMENTMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class AppointmentModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        PatientIdRole,
        PatientNameRole,
        DoctorIdRole,
        DoctorNameRole,
        AppointmentTimeRole,
        StatusRole,
        NotesRole,
        CreatedAtRole
    };

    explicit AppointmentModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setAppointments(const QVector<QVariantMap>& appointments);
    void addAppointment(const QVariantMap& appointment);
    void updateAppointment(int row, const QVariantMap& appointment);
    void removeAppointment(int row);

    QVariantMap getAppointment(int row) const;
    int getAppointmentId(int row) const;

private:
    QVector<QVariantMap> m_appointments;
};

#endif

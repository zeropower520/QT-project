#include "models/AppointmentModel.h"
#include <QDateTime>

AppointmentModel::AppointmentModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int AppointmentModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_appointments.size();
}

int AppointmentModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 8;
}

QVariant AppointmentModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_appointments.size()) {
        return QVariant();
    }

    const QVariantMap& appointment = m_appointments[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return appointment.value("id").toInt();
            case 1: return appointment.value("patient_name").toString();
            case 2: return appointment.value("doctor_name").toString();
            case 3: return appointment.value("appointment_time").toDateTime();
            case 4: return appointment.value("status").toString();
            case 5: return appointment.value("notes").toString();
            case 6: return appointment.value("patient_id").toInt();
            case 7: return appointment.value("doctor_id").toInt();
        }
    }

    if (role == IdRole) return appointment.value("id");
    if (role == PatientIdRole) return appointment.value("patient_id");
    if (role == PatientNameRole) return appointment.value("patient_name");
    if (role == DoctorIdRole) return appointment.value("doctor_id");
    if (role == DoctorNameRole) return appointment.value("doctor_name");
    if (role == AppointmentTimeRole) return appointment.value("appointment_time");
    if (role == StatusRole) return appointment.value("status");
    if (role == NotesRole) return appointment.value("notes");
    if (role == CreatedAtRole) return appointment.value("created_at");

    return QVariant();
}

QVariant AppointmentModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("病人姓名");
        case 2: return tr("医生姓名");
        case 3: return tr("预约时间");
        case 4: return tr("状态");
        case 5: return tr("备注");
        case 6: return tr("病人ID");
        case 7: return tr("医生ID");
    }

    return QVariant();
}

QHash<int, QByteArray> AppointmentModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[PatientIdRole] = "patientId";
    roles[PatientNameRole] = "patientName";
    roles[DoctorIdRole] = "doctorId";
    roles[DoctorNameRole] = "doctorName";
    roles[AppointmentTimeRole] = "appointmentTime";
    roles[StatusRole] = "status";
    roles[NotesRole] = "notes";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void AppointmentModel::setAppointments(const QVector<QVariantMap>& appointments)
{
    beginResetModel();
    m_appointments = appointments;
    endResetModel();
}

void AppointmentModel::addAppointment(const QVariantMap& appointment)
{
    beginInsertRows(QModelIndex(), m_appointments.size(), m_appointments.size());
    m_appointments.append(appointment);
    endInsertRows();
}

void AppointmentModel::updateAppointment(int row, const QVariantMap& appointment)
{
    if (row < 0 || row >= m_appointments.size()) {
        return;
    }

    m_appointments[row] = appointment;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void AppointmentModel::removeAppointment(int row)
{
    if (row < 0 || row >= m_appointments.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_appointments.removeAt(row);
    endRemoveRows();
}

QVariantMap AppointmentModel::getAppointment(int row) const
{
    if (row < 0 || row >= m_appointments.size()) {
        return QVariantMap();
    }
    return m_appointments[row];
}

int AppointmentModel::getAppointmentId(int row) const
{
    if (row < 0 || row >= m_appointments.size()) {
        return -1;
    }
    return m_appointments[row].value("id").toInt();
}

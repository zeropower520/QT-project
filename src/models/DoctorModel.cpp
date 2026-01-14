#include "models/DoctorModel.h"

DoctorModel::DoctorModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int DoctorModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_doctors.size();
}

int DoctorModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 7;
}

QVariant DoctorModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_doctors.size()) {
        return QVariant();
    }

    const QVariantMap& doctor = m_doctors[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return doctor.value("id").toInt();
            case 1: return doctor.value("name").toString();
            case 2: return doctor.value("gender").toString();
            case 3: return doctor.value("title").toString();
            case 4: return doctor.value("phone").toString();
            case 5: return doctor.value("department_id").toInt();
            case 6: return doctor.value("department_name").toString();
        }
    }

    if (role == IdRole) return doctor.value("id");
    if (role == NameRole) return doctor.value("name");
    if (role == GenderRole) return doctor.value("gender");
    if (role == TitleRole) return doctor.value("title");
    if (role == PhoneRole) return doctor.value("phone");
    if (role == DepartmentIdRole) return doctor.value("department_id");
    if (role == DepartmentNameRole) return doctor.value("department_name");
    if (role == CreatedAtRole) return doctor.value("created_at");

    return QVariant();
}

QVariant DoctorModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("姓名");
        case 2: return tr("性别");
        case 3: return tr("职称");
        case 4: return tr("电话");
        case 5: return tr("科室ID");
        case 6: return tr("科室");
    }

    return QVariant();
}

QHash<int, QByteArray> DoctorModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[GenderRole] = "gender";
    roles[TitleRole] = "title";
    roles[PhoneRole] = "phone";
    roles[DepartmentIdRole] = "departmentId";
    roles[DepartmentNameRole] = "departmentName";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void DoctorModel::setDoctors(const QVector<QVariantMap>& doctors)
{
    beginResetModel();
    m_doctors = doctors;
    endResetModel();
}

void DoctorModel::addDoctor(const QVariantMap& doctor)
{
    beginInsertRows(QModelIndex(), m_doctors.size(), m_doctors.size());
    m_doctors.append(doctor);
    endInsertRows();
}

void DoctorModel::updateDoctor(int row, const QVariantMap& doctor)
{
    if (row < 0 || row >= m_doctors.size()) {
        return;
    }

    m_doctors[row] = doctor;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void DoctorModel::removeDoctor(int row)
{
    if (row < 0 || row >= m_doctors.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_doctors.removeAt(row);
    endRemoveRows();
}

QVariantMap DoctorModel::getDoctor(int row) const
{
    if (row < 0 || row >= m_doctors.size()) {
        return QVariantMap();
    }
    return m_doctors[row];
}

int DoctorModel::getDoctorId(int row) const
{
    if (row < 0 || row >= m_doctors.size()) {
        return -1;
    }
    return m_doctors[row].value("id").toInt();
}

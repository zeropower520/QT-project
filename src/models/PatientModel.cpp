#include "models/PatientModel.h"
#include <QDate>

PatientModel::PatientModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int PatientModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_patients.size();
}

int PatientModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 7;
}

QVariant PatientModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_patients.size()) {
        return QVariant();
    }

    const QVariantMap& patient = m_patients[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return patient.value("id").toInt();
            case 1: return patient.value("name").toString();
            case 2: return patient.value("gender").toString();
            case 3: return patient.value("birth_date").toDate();
            case 4: return patient.value("phone").toString();
            case 5: return patient.value("address").toString();
            case 6: return patient.value("id_card").toString();
        }
    }

    if (role == IdRole) return patient.value("id");
    if (role == NameRole) return patient.value("name");
    if (role == GenderRole) return patient.value("gender");
    if (role == BirthDateRole) return patient.value("birth_date");
    if (role == PhoneRole) return patient.value("phone");
    if (role == AddressRole) return patient.value("address");
    if (role == IdCardRole) return patient.value("id_card");
    if (role == CreatedAtRole) return patient.value("created_at");

    return QVariant();
}

QVariant PatientModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("姓名");
        case 2: return tr("性别");
        case 3: return tr("出生日期");
        case 4: return tr("电话");
        case 5: return tr("地址");
        case 6: return tr("身份证号");
    }

    return QVariant();
}

QHash<int, QByteArray> PatientModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[GenderRole] = "gender";
    roles[BirthDateRole] = "birthDate";
    roles[PhoneRole] = "phone";
    roles[AddressRole] = "address";
    roles[IdCardRole] = "idCard";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void PatientModel::setPatients(const QVector<QVariantMap>& patients)
{
    beginResetModel();
    m_patients = patients;
    endResetModel();
}

void PatientModel::addPatient(const QVariantMap& patient)
{
    beginInsertRows(QModelIndex(), m_patients.size(), m_patients.size());
    m_patients.append(patient);
    endInsertRows();
}

void PatientModel::updatePatient(int row, const QVariantMap& patient)
{
    if (row < 0 || row >= m_patients.size()) {
        return;
    }

    m_patients[row] = patient;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void PatientModel::removePatient(int row)
{
    if (row < 0 || row >= m_patients.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_patients.removeAt(row);
    endRemoveRows();
}

QVariantMap PatientModel::getPatient(int row) const
{
    if (row < 0 || row >= m_patients.size()) {
        return QVariantMap();
    }
    return m_patients[row];
}

int PatientModel::getPatientId(int row) const
{
    if (row < 0 || row >= m_patients.size()) {
        return -1;
    }
    return m_patients[row].value("id").toInt();
}

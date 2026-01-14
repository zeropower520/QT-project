#include "models/MedicalRecordModel.h"
#include <QDate>

MedicalRecordModel::MedicalRecordModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int MedicalRecordModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_records.size();
}

int MedicalRecordModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 9;
}

QVariant MedicalRecordModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_records.size()) {
        return QVariant();
    }

    const QVariantMap& record = m_records[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return record.value("id").toInt();
            case 1: return record.value("patient_name").toString();
            case 2: return record.value("doctor_name").toString();
            case 3: return record.value("visit_date").toDate();
            case 4: return record.value("diagnosis").toString();
            case 5: return record.value("symptoms").toString();
            case 6: return record.value("cost").toDouble();
            case 7: return record.value("patient_id").toInt();
            case 8: return record.value("doctor_id").toInt();
        }
    }

    if (role == IdRole) return record.value("id");
    if (role == PatientIdRole) return record.value("patient_id");
    if (role == PatientNameRole) return record.value("patient_name");
    if (role == DoctorIdRole) return record.value("doctor_id");
    if (role == DoctorNameRole) return record.value("doctor_name");
    if (role == DiagnosisRole) return record.value("diagnosis");
    if (role == SymptomsRole) return record.value("symptoms");
    if (role == VisitDateRole) return record.value("visit_date");
    if (role == CostRole) return record.value("cost");
    if (role == CreatedAtRole) return record.value("created_at");

    return QVariant();
}

QVariant MedicalRecordModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("病人姓名");
        case 2: return tr("医生姓名");
        case 3: return tr("就诊日期");
        case 4: return tr("诊断");
        case 5: return tr("症状");
        case 6: return tr("费用");
        case 7: return tr("病人ID");
        case 8: return tr("医生ID");
    }

    return QVariant();
}

QHash<int, QByteArray> MedicalRecordModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[PatientIdRole] = "patientId";
    roles[PatientNameRole] = "patientName";
    roles[DoctorIdRole] = "doctorId";
    roles[DoctorNameRole] = "doctorName";
    roles[DiagnosisRole] = "diagnosis";
    roles[SymptomsRole] = "symptoms";
    roles[VisitDateRole] = "visitDate";
    roles[CostRole] = "cost";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void MedicalRecordModel::setMedicalRecords(const QVector<QVariantMap>& records)
{
    beginResetModel();
    m_records = records;
    endResetModel();
}

void MedicalRecordModel::addMedicalRecord(const QVariantMap& record)
{
    beginInsertRows(QModelIndex(), m_records.size(), m_records.size());
    m_records.append(record);
    endInsertRows();
}

void MedicalRecordModel::updateMedicalRecord(int row, const QVariantMap& record)
{
    if (row < 0 || row >= m_records.size()) {
        return;
    }

    m_records[row] = record;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void MedicalRecordModel::removeMedicalRecord(int row)
{
    if (row < 0 || row >= m_records.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_records.removeAt(row);
    endRemoveRows();
}

QVariantMap MedicalRecordModel::getMedicalRecord(int row) const
{
    if (row < 0 || row >= m_records.size()) {
        return QVariantMap();
    }
    return m_records[row];
}

int MedicalRecordModel::getMedicalRecordId(int row) const
{
    if (row < 0 || row >= m_records.size()) {
        return -1;
    }
    return m_records[row].value("id").toInt();
}

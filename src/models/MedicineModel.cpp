#include "models/MedicineModel.h"

MedicineModel::MedicineModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int MedicineModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_medicines.size();
}

int MedicineModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 7;
}

QVariant MedicineModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_medicines.size()) {
        return QVariant();
    }

    const QVariantMap& medicine = m_medicines[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return medicine.value("id").toInt();
            case 1: return medicine.value("name").toString();
            case 2: return medicine.value("specification").toString();
            case 3: return medicine.value("manufacturer").toString();
            case 4: return medicine.value("price").toDouble();
            case 5: return medicine.value("stock").toInt();
            case 6: return medicine.value("unit").toString();
        }
    }

    if (role == IdRole) return medicine.value("id");
    if (role == NameRole) return medicine.value("name");
    if (role == SpecificationRole) return medicine.value("specification");
    if (role == ManufacturerRole) return medicine.value("manufacturer");
    if (role == PriceRole) return medicine.value("price");
    if (role == StockRole) return medicine.value("stock");
    if (role == UnitRole) return medicine.value("unit");
    if (role == CreatedAtRole) return medicine.value("created_at");

    return QVariant();
}

QVariant MedicineModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("药品名称");
        case 2: return tr("规格");
        case 3: return tr("生产厂家");
        case 4: return tr("价格");
        case 5: return tr("库存");
        case 6: return tr("单位");
    }

    return QVariant();
}

QHash<int, QByteArray> MedicineModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[SpecificationRole] = "specification";
    roles[ManufacturerRole] = "manufacturer";
    roles[PriceRole] = "price";
    roles[StockRole] = "stock";
    roles[UnitRole] = "unit";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void MedicineModel::setMedicines(const QVector<QVariantMap>& medicines)
{
    beginResetModel();
    m_medicines = medicines;
    endResetModel();
}

void MedicineModel::addMedicine(const QVariantMap& medicine)
{
    beginInsertRows(QModelIndex(), m_medicines.size(), m_medicines.size());
    m_medicines.append(medicine);
    endInsertRows();
}

void MedicineModel::updateMedicine(int row, const QVariantMap& medicine)
{
    if (row < 0 || row >= m_medicines.size()) {
        return;
    }

    m_medicines[row] = medicine;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void MedicineModel::removeMedicine(int row)
{
    if (row < 0 || row >= m_medicines.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_medicines.removeAt(row);
    endRemoveRows();
}

QVariantMap MedicineModel::getMedicine(int row) const
{
    if (row < 0 || row >= m_medicines.size()) {
        return QVariantMap();
    }
    return m_medicines[row];
}

int MedicineModel::getMedicineId(int row) const
{
    if (row < 0 || row >= m_medicines.size()) {
        return -1;
    }
    return m_medicines[row].value("id").toInt();
}

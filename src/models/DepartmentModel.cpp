#include "models/DepartmentModel.h"

DepartmentModel::DepartmentModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

int DepartmentModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_departments.size();
}

int DepartmentModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return 3;
}

QVariant DepartmentModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_departments.size()) {
        return QVariant();
    }

    const QVariantMap& department = m_departments[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return department.value("id").toInt();
            case 1: return department.value("name").toString();
            case 2: return department.value("description").toString();
        }
    }

    if (role == IdRole) return department.value("id");
    if (role == NameRole) return department.value("name");
    if (role == DescriptionRole) return department.value("description");
    if (role == CreatedAtRole) return department.value("created_at");

    return QVariant();
}

QVariant DepartmentModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
        case 0: return tr("ID");
        case 1: return tr("科室名称");
        case 2: return tr("描述");
    }

    return QVariant();
}

QHash<int, QByteArray> DepartmentModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[NameRole] = "name";
    roles[DescriptionRole] = "description";
    roles[CreatedAtRole] = "createdAt";
    return roles;
}

void DepartmentModel::setDepartments(const QVector<QVariantMap>& departments)
{
    beginResetModel();
    m_departments = departments;
    endResetModel();
}

void DepartmentModel::addDepartment(const QVariantMap& department)
{
    beginInsertRows(QModelIndex(), m_departments.size(), m_departments.size());
    m_departments.append(department);
    endInsertRows();
}

void DepartmentModel::updateDepartment(int row, const QVariantMap& department)
{
    if (row < 0 || row >= m_departments.size()) {
        return;
    }

    m_departments[row] = department;
    emit dataChanged(index(row, 0), index(row, columnCount() - 1));
}

void DepartmentModel::removeDepartment(int row)
{
    if (row < 0 || row >= m_departments.size()) {
        return;
    }

    beginRemoveRows(QModelIndex(), row, row);
    m_departments.removeAt(row);
    endRemoveRows();
}

QVariantMap DepartmentModel::getDepartment(int row) const
{
    if (row < 0 || row >= m_departments.size()) {
        return QVariantMap();
    }
    return m_departments[row];
}

int DepartmentModel::getDepartmentId(int row) const
{
    if (row < 0 || row >= m_departments.size()) {
        return -1;
    }
    return m_departments[row].value("id").toInt();
}

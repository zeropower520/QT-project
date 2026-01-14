#ifndef DEPARTMENTMODEL_H
#define DEPARTMENTMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class DepartmentModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        DescriptionRole,
        CreatedAtRole
    };

    explicit DepartmentModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setDepartments(const QVector<QVariantMap>& departments);
    void addDepartment(const QVariantMap& department);
    void updateDepartment(int row, const QVariantMap& department);
    void removeDepartment(int row);

    QVariantMap getDepartment(int row) const;
    int getDepartmentId(int row) const;

private:
    QVector<QVariantMap> m_departments;
};

#endif

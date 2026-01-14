#ifndef MEDICINEMODEL_H
#define MEDICINEMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class MedicineModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        SpecificationRole,
        ManufacturerRole,
        PriceRole,
        StockRole,
        UnitRole,
        CreatedAtRole
    };

    explicit MedicineModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setMedicines(const QVector<QVariantMap>& medicines);
    void addMedicine(const QVariantMap& medicine);
    void updateMedicine(int row, const QVariantMap& medicine);
    void removeMedicine(int row);

    QVariantMap getMedicine(int row) const;
    int getMedicineId(int row) const;

private:
    QVector<QVariantMap> m_medicines;
};

#endif

#ifndef MEDICINEMANAGER_H
#define MEDICINEMANAGER_H

#include <QObject>
#include <QVector>
#include <QVariantMap>

class MedicineManager : public QObject
{
    Q_OBJECT

public:
    explicit MedicineManager(QObject* parent = nullptr);

    bool addMedicine(const QString& name, const QString& specification, const QString& manufacturer,
                     double price, int stock, const QString& unit);
    bool updateMedicine(int id, const QString& name, const QString& specification, const QString& manufacturer,
                        double price, int stock, const QString& unit);
    bool deleteMedicine(int id);

    bool updateStock(int id, int delta);

    QVariantMap getMedicineById(int id);
    QVector<QVariantMap> getAllMedicines();
    QVector<QVariantMap> searchMedicines(const QString& keyword);
    QVector<QVariantMap> getLowStockMedicines(int threshold);

    bool loadMedicines();
    void refresh();

signals:
    void medicinesChanged();
    void medicineAdded(const QVariantMap& medicine);
    void medicineUpdated(const QVariantMap& medicine);
    void medicineDeleted(int id);
    void stockChanged(int id, int newStock);

private:
    QVector<QVariantMap> m_medicines;
};

#endif

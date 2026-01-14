#include "managers/MedicineManager.h"
#include "database/DatabaseManager.h"
#include <QDebug>

MedicineManager::MedicineManager(QObject* parent)
    : QObject(parent)
{
    loadMedicines();
}

bool MedicineManager::addMedicine(const QString& name, const QString& specification, const QString& manufacturer,
                                    double price, int stock, const QString& unit)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.insertMedicine(name, specification, manufacturer, price, stock, unit)) {
        return false;
    }
    
    if (loadMedicines()) {
        emit medicinesChanged();
        return true;
    }
    
    return false;
}

bool MedicineManager::updateMedicine(int id, const QString& name, const QString& specification, const QString& manufacturer,
                                      double price, int stock, const QString& unit)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateMedicine(id, name, specification, manufacturer, price, stock, unit)) {
        return false;
    }
    
    if (loadMedicines()) {
        emit medicinesChanged();
        return true;
    }
    
    return false;
}

bool MedicineManager::deleteMedicine(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.deleteMedicine(id)) {
        return false;
    }
    
    if (loadMedicines()) {
        emit medicinesChanged();
        emit medicineDeleted(id);
        return true;
    }
    
    return false;
}

bool MedicineManager::updateStock(int id, int delta)
{
    DatabaseManager& db = DatabaseManager::instance();
    
    if (!db.updateMedicineStock(id, delta)) {
        return false;
    }
    
    if (loadMedicines()) {
        for (const auto& medicine : m_medicines) {
            if (medicine.value("id").toInt() == id) {
                int newStock = medicine.value("stock").toInt();
                emit stockChanged(id, newStock);
                break;
            }
        }
        emit medicinesChanged();
        return true;
    }
    
    return false;
}

QVariantMap MedicineManager::getMedicineById(int id)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getMedicineById(id);
}

QVector<QVariantMap> MedicineManager::getAllMedicines()
{
    return m_medicines;
}

QVector<QVariantMap> MedicineManager::searchMedicines(const QString& keyword)
{
    QVector<QVariantMap> result;
    
    for (const auto& medicine : m_medicines) {
        QString name = medicine.value("name").toString().toLower();
        QString manufacturer = medicine.value("manufacturer").toString().toLower();
        QString specification = medicine.value("specification").toString().toLower();
        
        if (name.contains(keyword.toLower()) || 
            manufacturer.contains(keyword.toLower()) || 
            specification.contains(keyword.toLower())) {
            result.append(medicine);
        }
    }
    
    return result;
}

QVector<QVariantMap> MedicineManager::getLowStockMedicines(int threshold)
{
    QVector<QVariantMap> result;
    
    for (const auto& medicine : m_medicines) {
        int stock = medicine.value("stock").toInt();
        if (stock <= threshold) {
            result.append(medicine);
        }
    }
    
    return result;
}

bool MedicineManager::loadMedicines()
{
    DatabaseManager& db = DatabaseManager::instance();
    m_medicines = db.getAllMedicines();
    return true;
}

void MedicineManager::refresh()
{
    if (loadMedicines()) {
        emit medicinesChanged();
    }
}

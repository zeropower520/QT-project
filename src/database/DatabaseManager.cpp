#include "database/DatabaseManager.h"
#include <QSqlError>
#include <QSqlRecord>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDebug>

DatabaseManager::DatabaseManager()
{
}

DatabaseManager::~DatabaseManager()
{
    if (isOpen()) {
        close();
    }
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::initialize()
{
    if (isOpen()) {
        return true;
    }
    
    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName("medical_system.db");
    
    if (!m_database.open()) {
        qCritical() << "Failed to open database:" << m_database.lastError().text();
        return false;
    }
    
    return createTables();
}

bool DatabaseManager::isOpen() const
{
    return m_database.isOpen();
}

void DatabaseManager::close()
{
    if (isOpen()) {
        m_database.close();
    }
}

bool DatabaseManager::executeQuery(const QString& query)
{
    QSqlQuery sqlQuery(m_database);
    if (!sqlQuery.exec(query)) {
        qCritical() << "Query failed:" << sqlQuery.lastError().text();
        qCritical() << "Query:" << query;
        return false;
    }
    return true;
}

QSqlQuery DatabaseManager::executeSelect(const QString& query)
{
    QSqlQuery sqlQuery(m_database);
    if (!sqlQuery.exec(query)) {
        qCritical() << "Select query failed:" << sqlQuery.lastError().text();
    }
    return sqlQuery;
}

bool DatabaseManager::createTables()
{
    if (!createDepartmentTable()) return false;
    if (!createPatientTable()) return false;
    if (!createDoctorTable()) return false;
    if (!createMedicineTable()) return false;
    if (!createMedicalRecordTable()) return false;
    if (!createPrescriptionTable()) return false;
    if (!createAppointmentTable()) return false;
    if (!createScheduleTable()) return false;
    
    return true;
}

bool DatabaseManager::createDepartmentTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS departments (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE,
            description TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createPatientTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS patients (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            gender TEXT NOT NULL,
            birth_date DATE NOT NULL,
            phone TEXT,
            address TEXT,
            id_card TEXT UNIQUE,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createDoctorTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS doctors (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            gender TEXT NOT NULL,
            title TEXT,
            phone TEXT,
            department_id INTEGER,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (department_id) REFERENCES departments(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createMedicineTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS medicines (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE,
            specification TEXT,
            manufacturer TEXT,
            price REAL NOT NULL,
            stock INTEGER NOT NULL DEFAULT 0,
            unit TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createMedicalRecordTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS medical_records (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            patient_id INTEGER NOT NULL,
            doctor_id INTEGER NOT NULL,
            diagnosis TEXT,
            symptoms TEXT,
            visit_date DATE NOT NULL,
            cost REAL DEFAULT 0.0,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (patient_id) REFERENCES patients(id),
            FOREIGN KEY (doctor_id) REFERENCES doctors(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createPrescriptionTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS prescriptions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            medical_record_id INTEGER NOT NULL,
            medicine_id INTEGER NOT NULL,
            quantity INTEGER NOT NULL,
            usage TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (medical_record_id) REFERENCES medical_records(id),
            FOREIGN KEY (medicine_id) REFERENCES medicines(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createAppointmentTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS appointments (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            patient_id INTEGER NOT NULL,
            doctor_id INTEGER NOT NULL,
            appointment_time DATETIME NOT NULL,
            status TEXT DEFAULT 'pending',
            notes TEXT,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (patient_id) REFERENCES patients(id),
            FOREIGN KEY (doctor_id) REFERENCES doctors(id)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::createScheduleTable()
{
    QString query = R"(
        CREATE TABLE IF NOT EXISTS schedules (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            doctor_id INTEGER NOT NULL,
            date DATE NOT NULL,
            time_slot TEXT NOT NULL,
            is_available BOOLEAN DEFAULT 1,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (doctor_id) REFERENCES doctors(id),
            UNIQUE(doctor_id, date, time_slot)
        )
    )";
    return executeQuery(query);
}

bool DatabaseManager::insertPatient(const QString& name, const QString& gender, const QDate& birthDate,
                                     const QString& phone, const QString& address, const QString& idCard)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO patients (name, gender, birth_date, phone, address, id_card) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(gender);
    query.addBindValue(birthDate);
    query.addBindValue(phone);
    query.addBindValue(address);
    query.addBindValue(idCard);
    
    if (!query.exec()) {
        qCritical() << "Insert patient failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updatePatient(int id, const QString& name, const QString& gender, const QDate& birthDate,
                                     const QString& phone, const QString& address, const QString& idCard)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE patients SET name=?, gender=?, birth_date=?, phone=?, address=?, id_card=? "
                  "WHERE id=?");
    query.addBindValue(name);
    query.addBindValue(gender);
    query.addBindValue(birthDate);
    query.addBindValue(phone);
    query.addBindValue(address);
    query.addBindValue(idCard);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update patient failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deletePatient(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM patients WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete patient failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertDoctor(const QString& name, const QString& gender, const QString& title,
                                    const QString& phone, int departmentId)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO doctors (name, gender, title, phone, department_id) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(gender);
    query.addBindValue(title);
    query.addBindValue(phone);
    query.addBindValue(departmentId);
    
    if (!query.exec()) {
        qCritical() << "Insert doctor failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateDoctor(int id, const QString& name, const QString& gender, const QString& title,
                                    const QString& phone, int departmentId)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE doctors SET name=?, gender=?, title=?, phone=?, department_id=? "
                  "WHERE id=?");
    query.addBindValue(name);
    query.addBindValue(gender);
    query.addBindValue(title);
    query.addBindValue(phone);
    query.addBindValue(departmentId);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update doctor failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteDoctor(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM doctors WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete doctor failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertDepartment(const QString& name, const QString& description)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO departments (name, description) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(description);
    
    if (!query.exec()) {
        qCritical() << "Insert department failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateDepartment(int id, const QString& name, const QString& description)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE departments SET name=?, description=? WHERE id=?");
    query.addBindValue(name);
    query.addBindValue(description);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update department failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteDepartment(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM departments WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete department failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertMedicalRecord(int patientId, int doctorId, const QString& diagnosis,
                                          const QString& symptoms, const QDate& visitDate, double cost)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO medical_records (patient_id, doctor_id, diagnosis, symptoms, visit_date, cost) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(patientId);
    query.addBindValue(doctorId);
    query.addBindValue(diagnosis);
    query.addBindValue(symptoms);
    query.addBindValue(visitDate);
    query.addBindValue(cost);
    
    if (!query.exec()) {
        qCritical() << "Insert medical record failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateMedicalRecord(int id, int patientId, int doctorId, const QString& diagnosis,
                                          const QString& symptoms, const QDate& visitDate, double cost)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE medical_records SET patient_id=?, doctor_id=?, diagnosis=?, symptoms=?, "
                  "visit_date=?, cost=? WHERE id=?");
    query.addBindValue(patientId);
    query.addBindValue(doctorId);
    query.addBindValue(diagnosis);
    query.addBindValue(symptoms);
    query.addBindValue(visitDate);
    query.addBindValue(cost);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update medical record failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteMedicalRecord(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM medical_records WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete medical record failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertPrescription(int medicalRecordId, int medicineId, int quantity, const QString& usage)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO prescriptions (medical_record_id, medicine_id, quantity, usage) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(medicalRecordId);
    query.addBindValue(medicineId);
    query.addBindValue(quantity);
    query.addBindValue(usage);
    
    if (!query.exec()) {
        qCritical() << "Insert prescription failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updatePrescription(int id, int medicalRecordId, int medicineId, int quantity, const QString& usage)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE prescriptions SET medical_record_id=?, medicine_id=?, quantity=?, usage=? "
                  "WHERE id=?");
    query.addBindValue(medicalRecordId);
    query.addBindValue(medicineId);
    query.addBindValue(quantity);
    query.addBindValue(usage);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update prescription failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deletePrescription(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM prescriptions WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete prescription failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertMedicine(const QString& name, const QString& specification, const QString& manufacturer,
                                     double price, int stock, const QString& unit)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO medicines (name, specification, manufacturer, price, stock, unit) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(specification);
    query.addBindValue(manufacturer);
    query.addBindValue(price);
    query.addBindValue(stock);
    query.addBindValue(unit);
    
    if (!query.exec()) {
        qCritical() << "Insert medicine failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateMedicine(int id, const QString& name, const QString& specification, const QString& manufacturer,
                                     double price, int stock, const QString& unit)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE medicines SET name=?, specification=?, manufacturer=?, price=?, stock=?, unit=? "
                  "WHERE id=?");
    query.addBindValue(name);
    query.addBindValue(specification);
    query.addBindValue(manufacturer);
    query.addBindValue(price);
    query.addBindValue(stock);
    query.addBindValue(unit);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update medicine failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteMedicine(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM medicines WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete medicine failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateMedicineStock(int id, int delta)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE medicines SET stock = stock + ? WHERE id=?");
    query.addBindValue(delta);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update medicine stock failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertAppointment(int patientId, int doctorId, const QDateTime& appointmentTime,
                                        const QString& status, const QString& notes)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO appointments (patient_id, doctor_id, appointment_time, status, notes) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(patientId);
    query.addBindValue(doctorId);
    query.addBindValue(appointmentTime);
    query.addBindValue(status);
    query.addBindValue(notes);
    
    if (!query.exec()) {
        qCritical() << "Insert appointment failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateAppointment(int id, int patientId, int doctorId, const QDateTime& appointmentTime,
                                        const QString& status, const QString& notes)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE appointments SET patient_id=?, doctor_id=?, appointment_time=?, status=?, notes=? "
                  "WHERE id=?");
    query.addBindValue(patientId);
    query.addBindValue(doctorId);
    query.addBindValue(appointmentTime);
    query.addBindValue(status);
    query.addBindValue(notes);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update appointment failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteAppointment(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM appointments WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete appointment failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::insertSchedule(int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable)
{
    QSqlQuery query(m_database);
    query.prepare("INSERT INTO schedules (doctor_id, date, time_slot, is_available) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(doctorId);
    query.addBindValue(date);
    query.addBindValue(timeSlot);
    query.addBindValue(isAvailable);
    
    if (!query.exec()) {
        qCritical() << "Insert schedule failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateSchedule(int id, int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable)
{
    QSqlQuery query(m_database);
    query.prepare("UPDATE schedules SET doctor_id=?, date=?, time_slot=?, is_available=? WHERE id=?");
    query.addBindValue(doctorId);
    query.addBindValue(date);
    query.addBindValue(timeSlot);
    query.addBindValue(isAvailable);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Update schedule failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteSchedule(int id)
{
    QSqlQuery query(m_database);
    query.prepare("DELETE FROM schedules WHERE id=?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qCritical() << "Delete schedule failed:" << query.lastError().text();
        return false;
    }
    return true;
}

QVariantMap DatabaseManager::getPatientById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM patients WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVariantMap DatabaseManager::getDoctorById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM doctors WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVariantMap DatabaseManager::getDepartmentById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM departments WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVariantMap DatabaseManager::getMedicalRecordById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM medical_records WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVariantMap DatabaseManager::getMedicineById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM medicines WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVariantMap DatabaseManager::getAppointmentById(int id)
{
    QVariantMap result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM appointments WHERE id=?");
    query.addBindValue(id);
    
    if (query.exec() && query.next()) {
        for (int i = 0; i < query.record().count(); ++i) {
            result[query.record().fieldName(i)] = query.value(i);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllPatients()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM patients ORDER BY created_at DESC");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllDoctors()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM doctors ORDER BY created_at DESC");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllDepartments()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM departments ORDER BY name");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllMedicalRecords()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM medical_records ORDER BY visit_date DESC");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllMedicines()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM medicines ORDER BY name");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAllAppointments()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect("SELECT * FROM appointments ORDER BY appointment_time");
    
    while (query.next()) {
        QVariantMap map;
        for (int i = 0; i < query.record().count(); ++i) {
            map[query.record().fieldName(i)] = query.value(i);
        }
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getSchedulesByDoctorAndDate(int doctorId, const QDate& date)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM schedules WHERE doctor_id=? AND date=? ORDER BY time_slot");
    query.addBindValue(doctorId);
    query.addBindValue(date);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getMedicalRecordsByPatient(int patientId)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM medical_records WHERE patient_id=? ORDER BY visit_date DESC");
    query.addBindValue(patientId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getMedicalRecordsByDoctor(int doctorId)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM medical_records WHERE doctor_id=? ORDER BY visit_date DESC");
    query.addBindValue(doctorId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAppointmentsByPatient(int patientId)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM appointments WHERE patient_id=? ORDER BY appointment_time");
    query.addBindValue(patientId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getAppointmentsByDoctor(int doctorId)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM appointments WHERE doctor_id=? ORDER BY appointment_time");
    query.addBindValue(doctorId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getDoctorsByDepartment(int departmentId)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT * FROM doctors WHERE department_id=? ORDER BY name");
    query.addBindValue(departmentId);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            for (int i = 0; i < query.record().count(); ++i) {
                map[query.record().fieldName(i)] = query.value(i);
            }
            result.append(map);
        }
    }
    return result;
}

QMap<QString, int> DatabaseManager::getStatistics()
{
    QMap<QString, int> stats;
    
    QSqlQuery query(m_database);
    
    if (query.exec("SELECT COUNT(*) FROM patients") && query.next()) {
        stats["patient_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT COUNT(*) FROM doctors") && query.next()) {
        stats["doctor_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT COUNT(*) FROM departments") && query.next()) {
        stats["department_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT COUNT(*) FROM medical_records") && query.next()) {
        stats["medical_record_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT COUNT(*) FROM medicines") && query.next()) {
        stats["medicine_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT COUNT(*) FROM appointments") && query.next()) {
        stats["appointment_count"] = query.value(0).toInt();
    }
    
    if (query.exec("SELECT SUM(cost) FROM medical_records") && query.next()) {
        stats["total_revenue"] = query.value(0).toDouble();
    }
    
    return stats;
}

QVector<QVariantMap> DatabaseManager::getDailyStatistics(const QDate& startDate, const QDate& endDate)
{
    QVector<QVariantMap> result;
    QSqlQuery query(m_database);
    query.prepare("SELECT visit_date, COUNT(*) as count, SUM(cost) as total_cost "
                  "FROM medical_records WHERE visit_date BETWEEN ? AND ? "
                  "GROUP BY visit_date ORDER BY visit_date");
    query.addBindValue(startDate);
    query.addBindValue(endDate);
    
    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            map["date"] = query.value(0).toDate();
            map["count"] = query.value(1).toInt();
            map["total_cost"] = query.value(2).toDouble();
            result.append(map);
        }
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getDepartmentStatistics()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect(
        "SELECT d.id, d.name, COUNT(mr.id) as patient_count, "
        "SUM(mr.cost) as total_revenue "
        "FROM departments d "
        "LEFT JOIN doctors doc ON d.id = doc.department_id "
        "LEFT JOIN medical_records mr ON doc.id = mr.doctor_id "
        "GROUP BY d.id, d.name "
        "ORDER BY patient_count DESC"
    );
    
    while (query.next()) {
        QVariantMap map;
        map["department_id"] = query.value(0).toInt();
        map["department_name"] = query.value(1).toString();
        map["patient_count"] = query.value(2).toInt();
        map["total_revenue"] = query.value(3).toDouble();
        result.append(map);
    }
    return result;
}

QVector<QVariantMap> DatabaseManager::getMedicineStatistics()
{
    QVector<QVariantMap> result;
    QSqlQuery query = executeSelect(
        "SELECT m.id, m.name, m.stock, SUM(p.quantity) as total_used "
        "FROM medicines m "
        "LEFT JOIN prescriptions p ON m.id = p.medicine_id "
        "GROUP BY m.id, m.name, m.stock "
        "ORDER BY total_used DESC"
    );
    
    while (query.next()) {
        QVariantMap map;
        map["medicine_id"] = query.value(0).toInt();
        map["medicine_name"] = query.value(1).toString();
        map["stock"] = query.value(2).toInt();
        map["total_used"] = query.value(3).toInt();
        result.append(map);
    }
    return result;
}

bool DatabaseManager::backupDatabase(const QString& filePath)
{
    QFile sourceFile(m_database.databaseName());
    if (!sourceFile.exists()) {
        qCritical() << "Database file does not exist";
        return false;
    }
    
    return sourceFile.copy(filePath);
}

bool DatabaseManager::restoreDatabase(const QString& filePath)
{
    close();
    
    QFile sourceFile(filePath);
    if (!sourceFile.exists()) {
        qCritical() << "Backup file does not exist";
        return false;
    }
    
    QFile destFile(m_database.databaseName());
    if (destFile.exists()) {
        if (!destFile.remove()) {
            qCritical() << "Failed to remove existing database file";
            return false;
        }
    }
    
    if (!sourceFile.copy(m_database.databaseName())) {
        qCritical() << "Failed to copy backup file";
        return false;
    }
    
    return initialize();
}

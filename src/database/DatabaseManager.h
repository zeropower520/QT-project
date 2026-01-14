#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QVariant>
#include <QVector>
#include <QMap>
#include <QDate>

class DatabaseManager
{
public:
    static DatabaseManager& instance();
    
    bool initialize();
    bool isOpen() const;
    void close();
    
    bool executeQuery(const QString& query);
    QSqlQuery executeSelect(const QString& query);
    
    bool insertPatient(const QString& name, const QString& gender, const QDate& birthDate,
                       const QString& phone, const QString& address, const QString& idCard);
    bool updatePatient(int id, const QString& name, const QString& gender, const QDate& birthDate,
                       const QString& phone, const QString& address, const QString& idCard);
    bool deletePatient(int id);
    
    bool insertDoctor(const QString& name, const QString& gender, const QString& title,
                      const QString& phone, int departmentId);
    bool updateDoctor(int id, const QString& name, const QString& gender, const QString& title,
                      const QString& phone, int departmentId);
    bool deleteDoctor(int id);
    
    bool insertDepartment(const QString& name, const QString& description);
    bool updateDepartment(int id, const QString& name, const QString& description);
    bool deleteDepartment(int id);
    
    bool insertMedicalRecord(int patientId, int doctorId, const QString& diagnosis,
                            const QString& symptoms, const QDate& visitDate, double cost);
    bool updateMedicalRecord(int id, int patientId, int doctorId, const QString& diagnosis,
                            const QString& symptoms, const QDate& visitDate, double cost);
    bool deleteMedicalRecord(int id);
    
    bool insertPrescription(int medicalRecordId, int medicineId, int quantity, const QString& usage);
    bool updatePrescription(int id, int medicalRecordId, int medicineId, int quantity, const QString& usage);
    bool deletePrescription(int id);
    
    bool insertMedicine(const QString& name, const QString& specification, const QString& manufacturer,
                       double price, int stock, const QString& unit);
    bool updateMedicine(int id, const QString& name, const QString& specification, const QString& manufacturer,
                       double price, int stock, const QString& unit);
    bool deleteMedicine(int id);
    bool updateMedicineStock(int id, int delta);
    
    bool insertAppointment(int patientId, int doctorId, const QDateTime& appointmentTime,
                          const QString& status, const QString& notes);
    bool updateAppointment(int id, int patientId, int doctorId, const QDateTime& appointmentTime,
                          const QString& status, const QString& notes);
    bool deleteAppointment(int id);
    
    bool insertSchedule(int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable);
    bool updateSchedule(int id, int doctorId, const QDate& date, const QString& timeSlot, bool isAvailable);
    bool deleteSchedule(int id);
    
    QVariantMap getPatientById(int id);
    QVariantMap getDoctorById(int id);
    QVariantMap getDepartmentById(int id);
    QVariantMap getMedicalRecordById(int id);
    QVariantMap getMedicineById(int id);
    QVariantMap getAppointmentById(int id);
    
    QVector<QVariantMap> getAllPatients();
    QVector<QVariantMap> getAllDoctors();
    QVector<QVariantMap> getAllDepartments();
    QVector<QVariantMap> getAllMedicalRecords();
    QVector<QVariantMap> getAllMedicines();
    QVector<QVariantMap> getAllAppointments();
    QVector<QVariantMap> getSchedulesByDoctorAndDate(int doctorId, const QDate& date);
    
    QVector<QVariantMap> getMedicalRecordsByPatient(int patientId);
    QVector<QVariantMap> getMedicalRecordsByDoctor(int doctorId);
    QVector<QVariantMap> getAppointmentsByPatient(int patientId);
    QVector<QVariantMap> getAppointmentsByDoctor(int doctorId);
    QVector<QVariantMap> getDoctorsByDepartment(int departmentId);
    
    QMap<QString, int> getStatistics();
    QVector<QVariantMap> getDailyStatistics(const QDate& startDate, const QDate& endDate);
    QVector<QVariantMap> getDepartmentStatistics();
    QVector<QVariantMap> getMedicineStatistics();
    
    bool backupDatabase(const QString& filePath);
    bool restoreDatabase(const QString& filePath);
    
private:
    DatabaseManager();
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
    
    bool createTables();
    bool createPatientTable();
    bool createDoctorTable();
    bool createDepartmentTable();
    bool createMedicalRecordTable();
    bool createPrescriptionTable();
    bool createMedicineTable();
    bool createAppointmentTable();
    bool createScheduleTable();
    
    QSqlDatabase m_database;
};

#endif

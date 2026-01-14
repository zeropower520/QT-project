#include "workers/StatisticsWorker.h"
#include "database/DatabaseManager.h"
#include <QDebug>
#include <QDate>

StatisticsWorker::StatisticsWorker(QObject* parent)
    : QObject(parent)
{
}

void StatisticsWorker::generateStatistics()
{
    emit progressChanged(0);
    
    try {
        DatabaseManager& db = DatabaseManager::instance();
        emit progressChanged(20);
        
        QMap<QString, int> stats = db.getStatistics();
        emit progressChanged(100);
        
        emit statisticsReady(stats);
    } catch (const std::exception& e) {
        emit errorOccurred(QString("生成统计失败: %1").arg(e.what()));
    }
}

void StatisticsWorker::generateReport(ReportType type, const QDate& startDate, const QDate& endDate)
{
    emit progressChanged(0);
    
    try {
        DatabaseManager& db = DatabaseManager::instance();
        emit progressChanged(20);
        
        QVector<QVariantMap> report;
        QString reportName;
        
        switch (type) {
            case DailyReport:
            case WeeklyReport:
            case MonthlyReport:
                report = db.getDailyStatistics(startDate, endDate);
                reportName = QString("报表_%1_%2").arg(startDate.toString("yyyyMMdd"), endDate.toString("yyyyMMdd"));
                break;
            case DepartmentReport:
                report = db.getDepartmentStatistics();
                reportName = "科室统计报表";
                break;
            case MedicineReport:
                report = db.getMedicineStatistics();
                reportName = "药品统计报表";
                break;
            case DoctorReport:
                report = generateDoctorReport();
                reportName = "医生统计报表";
                break;
        }
        
        emit progressChanged(80);
        emit progressChanged(100);
        
        emit reportReady(report, reportName);
    } catch (const std::exception& e) {
        emit errorOccurred(QString("生成报表失败: %1").arg(e.what()));
    }
}

QMap<QString, int> StatisticsWorker::calculateBasicStatistics()
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getStatistics();
}

QVector<QVariantMap> StatisticsWorker::generateDailyReport(const QDate& startDate, const QDate& endDate)
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getDailyStatistics(startDate, endDate);
}

QVector<QVariantMap> StatisticsWorker::generateDepartmentReport()
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getDepartmentStatistics();
}

QVector<QVariantMap> StatisticsWorker::generateMedicineReport()
{
    DatabaseManager& db = DatabaseManager::instance();
    return db.getMedicineStatistics();
}

QVector<QVariantMap> StatisticsWorker::generateDoctorReport()
{
    QVector<QVariantMap> report;
    DatabaseManager& db = DatabaseManager::instance();
    
    QVector<QVariantMap> doctors = db.getAllDoctors();
    
    for (const auto& doctor : doctors) {
        int doctorId = doctor.value("id").toInt();
        QVector<QVariantMap> records = db.getMedicalRecordsByDoctor(doctorId);
        
        QVariantMap doctorStats;
        doctorStats["doctor_id"] = doctorId;
        doctorStats["doctor_name"] = doctor.value("name").toString();
        doctorStats["department_name"] = doctor.value("department_name").toString();
        doctorStats["patient_count"] = records.size();
        
        double totalRevenue = 0.0;
        for (const auto& record : records) {
            totalRevenue += record.value("cost").toDouble();
        }
        doctorStats["total_revenue"] = totalRevenue;
        
        report.append(doctorStats);
    }
    
    return report;
}

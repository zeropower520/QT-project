#ifndef STATISTICSWORKER_H
#define STATISTICSWORKER_H

#include <QObject>
#include <QThread>
#include <QVector>
#include <QVariantMap>
#include <QDate>

class StatisticsWorker : public QObject
{
    Q_OBJECT

public:
    enum ReportType {
        DailyReport,
        WeeklyReport,
        MonthlyReport,
        DepartmentReport,
        MedicineReport,
        DoctorReport
    };

    explicit StatisticsWorker(QObject* parent = nullptr);

public slots:
    void generateStatistics();
    void generateReport(ReportType type, const QDate& startDate = QDate(), const QDate& endDate = QDate());

signals:
    void statisticsReady(const QMap<QString, int>& stats);
    void reportReady(const QVector<QVariantMap>& report, const QString& reportName);
    void progressChanged(int percentage);
    void errorOccurred(const QString& error);

private:
    QMap<QString, int> calculateBasicStatistics();
    QVector<QVariantMap> generateDailyReport(const QDate& startDate, const QDate& endDate);
    QVector<QVariantMap> generateDepartmentReport();
    QVector<QVariantMap> generateMedicineReport();
    QVector<QVariantMap> generateDoctorReport();
};

#endif

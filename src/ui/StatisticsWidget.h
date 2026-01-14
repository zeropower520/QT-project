#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QDateEdit>
#include <QThread>
#include <QGroupBox>
#include <QGridLayout>

class StatisticsWorker;

class StatisticsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatisticsWidget(QWidget* parent = nullptr);

    void loadData();
    void updateStatistics(const QMap<QString, int>& stats);
    void updateReport(const QVector<QVariantMap>& report, const QString& reportName);

private slots:
    void onGenerateStatistics();
    void onGenerateReport();
    void onExportReport();

private:
    void createUI();
    void updateStatisticsDisplay();

    QTableView* m_tableView;
    StatisticsWorker* m_statisticsWorker;
    
    QLabel* m_patientCountLabel;
    QLabel* m_doctorCountLabel;
    QLabel* m_departmentCountLabel;
    QLabel* m_recordCountLabel;
    QLabel* m_medicineCountLabel;
    QLabel* m_appointmentCountLabel;
    QLabel* m_revenueLabel;
    
    QComboBox* m_reportTypeCombo;
    QDateEdit* m_startDateEdit;
    QDateEdit* m_endDateEdit;
    
    QPushButton* m_generateStatsButton;
    QPushButton* m_generateReportButton;
    QPushButton* m_exportReportButton;
    
    QVector<QVariantMap> m_currentReport;
    QString m_currentReportName;
};

#endif

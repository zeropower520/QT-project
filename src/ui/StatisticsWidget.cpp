#include "ui/StatisticsWidget.h"
#include "workers/StatisticsWorker.h"
#include "database/DatabaseManager.h"
#include "utils/FileExporter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QAbstractTableModel>
#include <QVariantMap>
#include <QVector>

class ReportTableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit ReportTableModel(QObject* parent = nullptr) : QAbstractTableModel(parent) {}

    int rowCount(const QModelIndex& parent = QModelIndex()) const override {
        Q_UNUSED(parent);
        return m_data.size();
    }

    int columnCount(const QModelIndex& parent = QModelIndex()) const override {
        Q_UNUSED(parent);
        return m_headers.size();
    }

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override {
        if (!index.isValid() || index.row() >= m_data.size()) {
            return QVariant();
        }

        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            const QVariantMap& row = m_data[index.row()];
            QString key = m_headers[index.column()];
            return row.value(key);
        }

        return QVariant();
    }

    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override {
        if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
            return QVariant();
        }
        return m_headers.value(section);
    }

    void setReport(const QVector<QVariantMap>& report, const QStringList& headers) {
        beginResetModel();
        m_data = report;
        m_headers = headers;
        endResetModel();
    }

private:
    QVector<QVariantMap> m_data;
    QStringList m_headers;
};

StatisticsWidget::StatisticsWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_statisticsWorker(nullptr)
    , m_patientCountLabel(nullptr)
    , m_doctorCountLabel(nullptr)
    , m_departmentCountLabel(nullptr)
    , m_recordCountLabel(nullptr)
    , m_medicineCountLabel(nullptr)
    , m_appointmentCountLabel(nullptr)
    , m_revenueLabel(nullptr)
    , m_reportTypeCombo(nullptr)
    , m_startDateEdit(nullptr)
    , m_endDateEdit(nullptr)
    , m_generateStatsButton(nullptr)
    , m_generateReportButton(nullptr)
    , m_exportReportButton(nullptr)
{
    m_statisticsWorker = new StatisticsWorker(this);
    
    connect(m_statisticsWorker, &StatisticsWorker::statisticsReady, this, &StatisticsWidget::updateStatistics);
    connect(m_statisticsWorker, &StatisticsWorker::reportReady, this, &StatisticsWidget::updateReport);
    
    createUI();
    loadData();
}

void StatisticsWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QGroupBox* statsGroup = new QGroupBox(tr("基本统计"), this);
    QGridLayout* statsLayout = new QGridLayout(statsGroup);
    
    m_patientCountLabel = new QLabel(tr("0"), this);
    m_doctorCountLabel = new QLabel(tr("0"), this);
    m_departmentCountLabel = new QLabel(tr("0"), this);
    m_recordCountLabel = new QLabel(tr("0"), this);
    m_medicineCountLabel = new QLabel(tr("0"), this);
    m_appointmentCountLabel = new QLabel(tr("0"), this);
    m_revenueLabel = new QLabel(tr("0.00"), this);
    
    statsLayout->addWidget(new QLabel(tr("病人数量:"), this), 0, 0);
    statsLayout->addWidget(m_patientCountLabel, 0, 1);
    statsLayout->addWidget(new QLabel(tr("医生数量:"), this), 0, 2);
    statsLayout->addWidget(m_doctorCountLabel, 0, 3);
    statsLayout->addWidget(new QLabel(tr("科室数量:"), this), 1, 0);
    statsLayout->addWidget(m_departmentCountLabel, 1, 1);
    statsLayout->addWidget(new QLabel(tr("就诊记录:"), this), 1, 2);
    statsLayout->addWidget(m_recordCountLabel, 1, 3);
    statsLayout->addWidget(new QLabel(tr("药品数量:"), this), 2, 0);
    statsLayout->addWidget(m_medicineCountLabel, 2, 1);
    statsLayout->addWidget(new QLabel(tr("预约数量:"), this), 2, 2);
    statsLayout->addWidget(m_appointmentCountLabel, 2, 3);
    statsLayout->addWidget(new QLabel(tr("总收入:"), this), 3, 0);
    statsLayout->addWidget(m_revenueLabel, 3, 1);
    
    mainLayout->addWidget(statsGroup);
    
    QGroupBox* reportGroup = new QGroupBox(tr("报表生成"), this);
    QFormLayout* reportLayout = new QFormLayout(reportGroup);
    
    m_reportTypeCombo = new QComboBox(this);
    m_reportTypeCombo->addItem(tr("日报表"), static_cast<int>(StatisticsWorker::DailyReport));
    m_reportTypeCombo->addItem(tr("周报表"), static_cast<int>(StatisticsWorker::WeeklyReport));
    m_reportTypeCombo->addItem(tr("月报表"), static_cast<int>(StatisticsWorker::MonthlyReport));
    m_reportTypeCombo->addItem(tr("科室报表"), static_cast<int>(StatisticsWorker::DepartmentReport));
    m_reportTypeCombo->addItem(tr("药品报表"), static_cast<int>(StatisticsWorker::MedicineReport));
    m_reportTypeCombo->addItem(tr("医生报表"), static_cast<int>(StatisticsWorker::DoctorReport));
    
    m_startDateEdit = new QDateEdit(this);
    m_startDateEdit->setCalendarPopup(true);
    m_startDateEdit->setDate(QDate::currentDate().addDays(-30));
    
    m_endDateEdit = new QDateEdit(this);
    m_endDateEdit->setCalendarPopup(true);
    m_endDateEdit->setDate(QDate::currentDate());
    
    reportLayout->addRow(tr("报表类型:"), m_reportTypeCombo);
    reportLayout->addRow(tr("开始日期:"), m_startDateEdit);
    reportLayout->addRow(tr("结束日期:"), m_endDateEdit);
    
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    m_generateStatsButton = new QPushButton(tr("刷新统计"), this);
    m_generateReportButton = new QPushButton(tr("生成报表"), this);
    m_exportReportButton = new QPushButton(tr("导出报表"), this);
    
    buttonLayout->addWidget(m_generateStatsButton);
    buttonLayout->addWidget(m_generateReportButton);
    buttonLayout->addWidget(m_exportReportButton);
    buttonLayout->addStretch();
    
    reportLayout->addRow(buttonLayout);
    
    mainLayout->addWidget(reportGroup);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(new ReportTableModel(this));
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->resizeColumnsToContents();
    
    mainLayout->addWidget(m_tableView);
    
    connect(m_generateStatsButton, &QPushButton::clicked, this, &StatisticsWidget::onGenerateStatistics);
    connect(m_generateReportButton, &QPushButton::clicked, this, &StatisticsWidget::onGenerateReport);
    connect(m_exportReportButton, &QPushButton::clicked, this, &StatisticsWidget::onExportReport);
}

void StatisticsWidget::loadData()
{
    DatabaseManager& db = DatabaseManager::instance();
    QMap<QString, int> stats = db.getStatistics();
    updateStatistics(stats);
}

void StatisticsWidget::updateStatistics(const QMap<QString, int>& stats)
{
    m_patientCountLabel->setText(QString::number(stats.value("patient_count")));
    m_doctorCountLabel->setText(QString::number(stats.value("doctor_count")));
    m_departmentCountLabel->setText(QString::number(stats.value("department_count")));
    m_recordCountLabel->setText(QString::number(stats.value("medical_record_count")));
    m_medicineCountLabel->setText(QString::number(stats.value("medicine_count")));
    m_appointmentCountLabel->setText(QString::number(stats.value("appointment_count")));
    m_revenueLabel->setText(QString::number(stats.value("total_revenue"), 'f', 2));
}

void StatisticsWidget::updateReport(const QVector<QVariantMap>& report, const QString& reportName)
{
    m_currentReport = report;
    m_currentReportName = reportName;
    
    if (report.isEmpty()) {
        return;
    }
    
    QStringList headers = report.first().keys();
    
    ReportTableModel* model = qobject_cast<ReportTableModel*>(m_tableView->model());
    if (model) {
        model->setReport(report, headers);
    }
}

void StatisticsWidget::onGenerateStatistics()
{
    m_statisticsWorker->generateStatistics();
}

void StatisticsWidget::onGenerateReport()
{
    int reportType = m_reportTypeCombo->currentData().toInt();
    QDate startDate = m_startDateEdit->date();
    QDate endDate = m_endDateEdit->date();
    
    m_statisticsWorker->generateReport(static_cast<StatisticsWorker::ReportType>(reportType), startDate, endDate);
}

void StatisticsWidget::onExportReport()
{
    if (m_currentReport.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("没有可导出的报表数据"));
        return;
    }
    
    QString filePath = QFileDialog::getSaveFileName(this, tr("导出报表"), m_currentReportName + ".csv", 
                                                     tr("CSV 文件 (*.csv);;JSON 文件 (*.json);;XML 文件 (*.xml)"));
    if (filePath.isEmpty()) {
        return;
    }
    
    FileExporter::ExportFormat format;
    if (filePath.endsWith(".csv")) {
        format = FileExporter::CSV;
    } else if (filePath.endsWith(".json")) {
        format = FileExporter::JSON;
    } else if (filePath.endsWith(".xml")) {
        format = FileExporter::XML;
    } else {
        QMessageBox::warning(this, tr("警告"), tr("不支持的文件格式"));
        return;
    }
    
    FileExporter exporter;
    if (exporter.exportReport(filePath, m_currentReport, format)) {
        QMessageBox::information(this, tr("成功"), tr("报表导出成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("报表导出失败"));
    }
}

#include "StatisticsWidget.moc"

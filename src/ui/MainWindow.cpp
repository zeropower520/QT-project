#include "ui/MainWindow.h"
#include "ui/PatientWidget.h"
#include "ui/DoctorWidget.h"
#include "ui/MedicalRecordWidget.h"
#include "ui/MedicineWidget.h"
#include "ui/AppointmentWidget.h"
#include "ui/StatisticsWidget.h"
#include "database/DatabaseManager.h"
#include "network/NetworkManager.h"
#include "utils/FileExporter.h"
#include "workers/StatisticsWorker.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVariantMap>
#include <QVector>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_tabWidget(nullptr)
    , m_patientWidget(nullptr)
    , m_doctorWidget(nullptr)
    , m_medicalRecordWidget(nullptr)
    , m_medicineWidget(nullptr)
    , m_appointmentWidget(nullptr)
    , m_statisticsWidget(nullptr)
    , m_backupAction(nullptr)
    , m_restoreAction(nullptr)
    , m_exportAction(nullptr)
    , m_importAction(nullptr)
    , m_networkAction(nullptr)
    , m_aboutAction(nullptr)
    , m_exitAction(nullptr)
    , m_statusLabel(nullptr)
    , m_workerThread(nullptr)
    , m_statisticsWorker(nullptr)
{
    DatabaseManager& db = DatabaseManager::instance();
    if (!db.initialize()) {
        QMessageBox::critical(this, tr("错误"), tr("无法初始化数据库"));
        return;
    }
    
    setWindowTitle(tr("社区医疗信息管理系统"));
    resize(1200, 800);
    
    createActions();
    createMenus();
    createToolBar();
    createStatusBar();
    createTabWidget();
    
    m_workerThread = new QThread(this);
    m_statisticsWorker = new StatisticsWorker();
    m_statisticsWorker->moveToThread(m_workerThread);
    
    connect(m_workerThread, &QThread::finished, m_statisticsWorker, &QObject::deleteLater);
    connect(m_statisticsWorker, &StatisticsWorker::statisticsReady, this, &MainWindow::onStatisticsReady);
    connect(m_statisticsWorker, &StatisticsWorker::reportReady, this, &MainWindow::onReportReady);
    
    m_workerThread->start();
    
    updateStatusBar();
}

MainWindow::~MainWindow()
{
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
    }
    
    DatabaseManager& db = DatabaseManager::instance();
    db.close();
}

void MainWindow::createActions()
{
    m_backupAction = new QAction(tr("备份数据库"), this);
    m_backupAction->setShortcut(QKeySequence::Save);
    connect(m_backupAction, &QAction::triggered, this, &MainWindow::onBackupDatabase);
    
    m_restoreAction = new QAction(tr("恢复数据库"), this);
    connect(m_restoreAction, &QAction::triggered, this, &MainWindow::onRestoreDatabase);
    
    m_exportAction = new QAction(tr("导出数据"), this);
    connect(m_exportAction, &QAction::triggered, this, &MainWindow::onExportData);
    
    m_importAction = new QAction(tr("导入数据"), this);
    connect(m_importAction, &QAction::triggered, this, &MainWindow::onImportData);
    
    m_networkAction = new QAction(tr("网络设置"), this);
    connect(m_networkAction, &QAction::triggered, this, &MainWindow::onNetworkSettings);
    
    m_aboutAction = new QAction(tr("关于"), this);
    connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
    
    m_exitAction = new QAction(tr("退出"), this);
    m_exitAction->setShortcut(QKeySequence::Quit);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::createMenus()
{
    QMenuBar* menuBar = this->menuBar();
    
    QMenu* fileMenu = menuBar->addMenu(tr("文件"));
    fileMenu->addAction(m_backupAction);
    fileMenu->addAction(m_restoreAction);
    fileMenu->addSeparator();
    fileMenu->addAction(m_exportAction);
    fileMenu->addAction(m_importAction);
    fileMenu->addSeparator();
    fileMenu->addAction(m_exitAction);
    
    QMenu* toolsMenu = menuBar->addMenu(tr("工具"));
    toolsMenu->addAction(m_networkAction);
    
    QMenu* helpMenu = menuBar->addMenu(tr("帮助"));
    helpMenu->addAction(m_aboutAction);
}

void MainWindow::createToolBar()
{
    QToolBar* toolBar = addToolBar(tr("工具栏"));
    toolBar->addAction(m_backupAction);
    toolBar->addAction(m_restoreAction);
    toolBar->addSeparator();
    toolBar->addAction(m_exportAction);
    toolBar->addAction(m_importAction);
}

void MainWindow::createStatusBar()
{
    QStatusBar* statusBar = this->statusBar();
    m_statusLabel = new QLabel(tr("就绪"));
    statusBar->addWidget(m_statusLabel);
}

void MainWindow::createTabWidget()
{
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);
    
    m_patientWidget = new PatientWidget(this);
    m_doctorWidget = new DoctorWidget(this);
    m_medicalRecordWidget = new MedicalRecordWidget(this);
    m_medicineWidget = new MedicineWidget(this);
    m_appointmentWidget = new AppointmentWidget(this);
    m_statisticsWidget = new StatisticsWidget(this);
    
    m_tabWidget->addTab(m_patientWidget, tr("病人管理"));
    m_tabWidget->addTab(m_doctorWidget, tr("医生管理"));
    m_tabWidget->addTab(m_medicalRecordWidget, tr("就诊记录"));
    m_tabWidget->addTab(m_medicineWidget, tr("药品管理"));
    m_tabWidget->addTab(m_appointmentWidget, tr("预约管理"));
    m_tabWidget->addTab(m_statisticsWidget, tr("统计报表"));
    
    connect(m_tabWidget, &QTabWidget::currentChanged, [this](int index) {
        switch (index) {
            case 0: onPatientTabChanged(); break;
            case 1: onDoctorTabChanged(); break;
            case 2: onMedicalRecordTabChanged(); break;
            case 3: onMedicineTabChanged(); break;
            case 4: onAppointmentTabChanged(); break;
            case 5: onStatisticsTabChanged(); break;
        }
    });
}

void MainWindow::onPatientTabChanged()
{
    m_statusLabel->setText(tr("病人管理"));
    m_patientWidget->loadData();
}

void MainWindow::onDoctorTabChanged()
{
    m_statusLabel->setText(tr("医生管理"));
    m_doctorWidget->loadData();
}

void MainWindow::onMedicalRecordTabChanged()
{
    m_statusLabel->setText(tr("就诊记录"));
    m_medicalRecordWidget->loadData();
}

void MainWindow::onMedicineTabChanged()
{
    m_statusLabel->setText(tr("药品管理"));
    m_medicineWidget->loadData();
}

void MainWindow::onAppointmentTabChanged()
{
    m_statusLabel->setText(tr("预约管理"));
    m_appointmentWidget->loadData();
}

void MainWindow::onStatisticsTabChanged()
{
    m_statusLabel->setText(tr("统计报表"));
    m_statisticsWidget->loadData();
}

void MainWindow::onBackupDatabase()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("备份数据库"), "", tr("数据库文件 (*.db)"));
    if (filePath.isEmpty()) {
        return;
    }
    
    DatabaseManager& db = DatabaseManager::instance();
    if (db.backupDatabase(filePath)) {
        QMessageBox::information(this, tr("成功"), tr("数据库备份成功"));
        m_statusLabel->setText(tr("数据库备份成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("数据库备份失败"));
    }
}

void MainWindow::onRestoreDatabase()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("恢复数据库"), "", tr("数据库文件 (*.db)"));
    if (filePath.isEmpty()) {
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要恢复数据库吗？当前数据将被覆盖！"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    DatabaseManager& db = DatabaseManager::instance();
    if (db.restoreDatabase(filePath)) {
        QMessageBox::information(this, tr("成功"), tr("数据库恢复成功"));
        m_statusLabel->setText(tr("数据库恢复成功"));
        updateStatusBar();
    } else {
        QMessageBox::critical(this, tr("错误"), tr("数据库恢复失败"));
    }
}

void MainWindow::onExportData()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("导出数据"), "", tr("CSV 文件 (*.csv);;JSON 文件 (*.json);;XML 文件 (*.xml)"));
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
    
    int currentIndex = m_tabWidget->currentIndex();
    bool success = false;
    
    switch (currentIndex) {
        case 0:
            success = m_patientWidget->exportData(filePath, format);
            break;
        case 1:
            success = m_doctorWidget->exportData(filePath, format);
            break;
        case 2:
            success = m_medicalRecordWidget->exportData(filePath, format);
            break;
        case 3:
            success = m_medicineWidget->exportData(filePath, format);
            break;
        case 4:
            success = m_appointmentWidget->exportData(filePath, format);
            break;
        default:
            QMessageBox::warning(this, tr("警告"), tr("当前标签页不支持导出"));
            return;
    }
    
    if (success) {
        QMessageBox::information(this, tr("成功"), tr("数据导出成功"));
        m_statusLabel->setText(tr("数据导出成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("数据导出失败"));
    }
}

void MainWindow::onImportData()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("导入数据"), "", tr("CSV 文件 (*.csv);;JSON 文件 (*.json)"));
    if (filePath.isEmpty()) {
        return;
    }
    
    int currentIndex = m_tabWidget->currentIndex();
    bool success = false;
    
    switch (currentIndex) {
        case 0:
            success = m_patientWidget->importData(filePath);
            break;
        case 3:
            success = m_medicineWidget->importData(filePath);
            break;
        default:
            QMessageBox::warning(this, tr("警告"), tr("当前标签页不支持导入"));
            return;
    }
    
    if (success) {
        QMessageBox::information(this, tr("成功"), tr("数据导入成功"));
        m_statusLabel->setText(tr("数据导入成功"));
        updateStatusBar();
    } else {
        QMessageBox::critical(this, tr("错误"), tr("数据导入失败"));
    }
}

void MainWindow::onNetworkSettings()
{
    QMessageBox::information(this, tr("网络设置"), tr("网络设置功能开发中..."));
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, tr("关于"), 
        tr("<h2>社区医疗信息管理系统</h2>"
           "<p>版本: 1.0</p>"
           "<p>一个完整的医疗信息管理系统，包含病人管理、医生管理、"
           "就诊记录、药品管理、预约管理和统计报表等功能。</p>"
           "<p>技术栈: Qt6, SQLite, Model/View, 多线程, 网络通信</p>"));
}

void MainWindow::onStatisticsReady(const QMap<QString, int>& stats)
{
    if (m_statisticsWidget) {
        m_statisticsWidget->updateStatistics(stats);
    }
}

void MainWindow::onReportReady(const QVector<QVariantMap>& report, const QString& reportName)
{
    if (m_statisticsWidget) {
        m_statisticsWidget->updateReport(report, reportName);
    }
}

void MainWindow::updateStatusBar()
{
    DatabaseManager& db = DatabaseManager::instance();
    QMap<QString, int> stats = db.getStatistics();
    
    QString statusText = tr("病人: %1 | 医生: %2 | 科室: %3 | 就诊记录: %4 | 药品: %5 | 预约: %6")
        .arg(stats.value("patient_count"))
        .arg(stats.value("doctor_count"))
        .arg(stats.value("department_count"))
        .arg(stats.value("medical_record_count"))
        .arg(stats.value("medicine_count"))
        .arg(stats.value("appointment_count"));
    
    m_statusLabel->setText(statusText);
}

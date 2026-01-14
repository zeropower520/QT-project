#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QAction>
#include <QLabel>
#include <QThread>

class PatientWidget;
class DoctorWidget;
class MedicalRecordWidget;
class MedicineWidget;
class AppointmentWidget;
class StatisticsWidget;
class DatabaseManager;
class NetworkManager;
class FileExporter;
class StatisticsWorker;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onPatientTabChanged();
    void onDoctorTabChanged();
    void onMedicalRecordTabChanged();
    void onMedicineTabChanged();
    void onAppointmentTabChanged();
    void onStatisticsTabChanged();
    
    void onBackupDatabase();
    void onRestoreDatabase();
    void onExportData();
    void onImportData();
    void onNetworkSettings();
    void onAbout();
    
    void onStatisticsReady(const QMap<QString, int>& stats);
    void onReportReady(const QVector<QVariantMap>& report, const QString& reportName);

private:
    void createActions();
    void createMenus();
    void createToolBar();
    void createStatusBar();
    void createTabWidget();
    
    void updateStatusBar();
    
    QTabWidget* m_tabWidget;
    
    PatientWidget* m_patientWidget;
    DoctorWidget* m_doctorWidget;
    MedicalRecordWidget* m_medicalRecordWidget;
    MedicineWidget* m_medicineWidget;
    AppointmentWidget* m_appointmentWidget;
    StatisticsWidget* m_statisticsWidget;
    
    QAction* m_backupAction;
    QAction* m_restoreAction;
    QAction* m_exportAction;
    QAction* m_importAction;
    QAction* m_networkAction;
    QAction* m_aboutAction;
    QAction* m_exitAction;
    
    QLabel* m_statusLabel;
    
    QThread* m_workerThread;
    StatisticsWorker* m_statisticsWorker;
};

#endif

#include "ui/MedicalRecordWidget.h"
#include "models/MedicalRecordModel.h"
#include "managers/MedicalRecordManager.h"
#include "utils/FileExporter.h"
#include "database/DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QDialogButtonBox>

MedicalRecordWidget::MedicalRecordWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_recordModel(nullptr)
    , m_recordManager(nullptr)
    , m_addButton(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
{
    m_recordModel = new MedicalRecordModel(this);
    m_recordManager = new MedicalRecordManager(this);
    
    connect(m_recordManager, &MedicalRecordManager::medicalRecordsChanged, this, [this]() {
        m_recordModel->setMedicalRecords(m_recordManager->getAllMedicalRecords());
    });
    
    createUI();
    loadData();
}

void MedicalRecordWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_recordModel);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->resizeColumnsToContents();
    
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    m_addButton = new QPushButton(tr("添加"), this);
    m_editButton = new QPushButton(tr("编辑"), this);
    m_deleteButton = new QPushButton(tr("删除"), this);
    
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();
    
    connect(m_addButton, &QPushButton::clicked, this, &MedicalRecordWidget::onAddRecord);
    connect(m_editButton, &QPushButton::clicked, this, &MedicalRecordWidget::onEditRecord);
    connect(m_deleteButton, &QPushButton::clicked, this, &MedicalRecordWidget::onDeleteRecord);
    
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(buttonLayout);
}

void MedicalRecordWidget::loadData()
{
    m_recordManager->refresh();
    m_recordModel->setMedicalRecords(m_recordManager->getAllMedicalRecords());
}

bool MedicalRecordWidget::exportData(const QString& filePath, FileExporter::ExportFormat format)
{
    FileExporter exporter;
    return exporter.exportMedicalRecords(filePath, format);
}

void MedicalRecordWidget::onAddRecord()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("添加就诊记录"));
    createRecordDialog(&dialog, false);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void MedicalRecordWidget::onEditRecord()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要编辑的就诊记录"));
        return;
    }
    
    int row = selected.first().row();
    int recordId = m_recordModel->getMedicalRecordId(row);
    
    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑就诊记录"));
    createRecordDialog(&dialog, true, recordId);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void MedicalRecordWidget::onDeleteRecord()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要删除的就诊记录"));
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要删除选中的就诊记录吗？"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    int row = selected.first().row();
    int recordId = m_recordModel->getMedicalRecordId(row);
    
    if (m_recordManager->deleteMedicalRecord(recordId)) {
        QMessageBox::information(this, tr("成功"), tr("就诊记录删除成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("就诊记录删除失败"));
    }
}

void MedicalRecordWidget::createRecordDialog(QDialog* dialog, bool isEdit, int recordId)
{
    QVariantMap recordData;
    if (isEdit) {
        recordData = m_recordManager->getMedicalRecordById(recordId);
    }
    
    QFormLayout* formLayout = new QFormLayout(dialog);
    
    QComboBox* patientCombo = new QComboBox(dialog);
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> patients = db.getAllPatients();
    for (const auto& patient : patients) {
        patientCombo->addItem(patient.value("name").toString(), patient.value("id"));
    }
    int patientId = recordData.value("patient_id").toInt();
    for (int i = 0; i < patientCombo->count(); ++i) {
        if (patientCombo->itemData(i).toInt() == patientId) {
            patientCombo->setCurrentIndex(i);
            break;
        }
    }
    
    QComboBox* doctorCombo = new QComboBox(dialog);
    QVector<QVariantMap> doctors = db.getAllDoctors();
    for (const auto& doctor : doctors) {
        doctorCombo->addItem(doctor.value("name").toString(), doctor.value("id"));
    }
    int doctorId = recordData.value("doctor_id").toInt();
    for (int i = 0; i < doctorCombo->count(); ++i) {
        if (doctorCombo->itemData(i).toInt() == doctorId) {
            doctorCombo->setCurrentIndex(i);
            break;
        }
    }
    
    QDateEdit* visitDateEdit = new QDateEdit(dialog);
    visitDateEdit->setCalendarPopup(true);
    visitDateEdit->setDate(recordData.value("visit_date").toDate().isValid() ? 
                             recordData.value("visit_date").toDate() : QDate::currentDate());
    
    QTextEdit* symptomsEdit = new QTextEdit(dialog);
    symptomsEdit->setMaximumHeight(100);
    symptomsEdit->setPlainText(recordData.value("symptoms").toString());
    
    QTextEdit* diagnosisEdit = new QTextEdit(dialog);
    diagnosisEdit->setMaximumHeight(100);
    diagnosisEdit->setPlainText(recordData.value("diagnosis").toString());
    
    QDoubleSpinBox* costSpin = new QDoubleSpinBox(dialog);
    costSpin->setRange(0, 100000);
    costSpin->setDecimals(2);
    costSpin->setValue(recordData.value("cost").toDouble());
    
    formLayout->addRow(tr("病人:"), patientCombo);
    formLayout->addRow(tr("医生:"), doctorCombo);
    formLayout->addRow(tr("就诊日期:"), visitDateEdit);
    formLayout->addRow(tr("症状:"), symptomsEdit);
    formLayout->addRow(tr("诊断:"), diagnosisEdit);
    formLayout->addRow(tr("费用:"), costSpin);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, dialog);
    
    connect(buttonBox, &QDialogButtonBox::accepted, dialog, [this, dialog, isEdit, recordId, patientCombo, doctorCombo, visitDateEdit, symptomsEdit, diagnosisEdit, costSpin]() {
        int patientId = patientCombo->currentData().toInt();
        int doctorId = doctorCombo->currentData().toInt();
        QDate visitDate = visitDateEdit->date();
        QString symptoms = symptomsEdit->toPlainText().trimmed();
        QString diagnosis = diagnosisEdit->toPlainText().trimmed();
        double cost = costSpin->value();
        
        if (patientId <= 0) {
            QMessageBox::warning(dialog, tr("警告"), tr("请选择病人"));
            return;
        }
        
        if (doctorId <= 0) {
            QMessageBox::warning(dialog, tr("警告"), tr("请选择医生"));
            return;
        }
        
        bool success;
        if (isEdit) {
            success = m_recordManager->updateMedicalRecord(recordId, patientId, doctorId, diagnosis, symptoms, visitDate, cost);
        } else {
            success = m_recordManager->addMedicalRecord(patientId, doctorId, diagnosis, symptoms, visitDate, cost);
        }
        
        if (success) {
            dialog->accept();
        } else {
            QMessageBox::critical(dialog, tr("错误"), isEdit ? tr("更新就诊记录失败") : tr("添加就诊记录失败"));
        }
    });
    
    connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    
    formLayout->addRow(buttonBox);
}

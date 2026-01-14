#include "ui/AppointmentWidget.h"
#include "models/AppointmentModel.h"
#include "managers/AppointmentManager.h"
#include "utils/FileExporter.h"
#include "database/DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDateTimeEdit>
#include <QTextEdit>
#include <QDialogButtonBox>

AppointmentWidget::AppointmentWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_appointmentModel(nullptr)
    , m_appointmentManager(nullptr)
    , m_addButton(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
{
    m_appointmentModel = new AppointmentModel(this);
    m_appointmentManager = new AppointmentManager(this);
    
    connect(m_appointmentManager, &AppointmentManager::appointmentsChanged, this, [this]() {
        m_appointmentModel->setAppointments(m_appointmentManager->getAllAppointments());
    });
    
    createUI();
    loadData();
}

void AppointmentWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_appointmentModel);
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
    
    connect(m_addButton, &QPushButton::clicked, this, &AppointmentWidget::onAddAppointment);
    connect(m_editButton, &QPushButton::clicked, this, &AppointmentWidget::onEditAppointment);
    connect(m_deleteButton, &QPushButton::clicked, this, &AppointmentWidget::onDeleteAppointment);
    
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(buttonLayout);
}

void AppointmentWidget::loadData()
{
    m_appointmentManager->refresh();
    m_appointmentModel->setAppointments(m_appointmentManager->getAllAppointments());
}

bool AppointmentWidget::exportData(const QString& filePath, FileExporter::ExportFormat format)
{
    FileExporter exporter;
    return exporter.exportAppointments(filePath, format);
}

void AppointmentWidget::onAddAppointment()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("添加预约"));
    createAppointmentDialog(&dialog, false);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void AppointmentWidget::onEditAppointment()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要编辑的预约"));
        return;
    }
    
    int row = selected.first().row();
    int appointmentId = m_appointmentModel->getAppointmentId(row);
    
    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑预约"));
    createAppointmentDialog(&dialog, true, appointmentId);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void AppointmentWidget::onDeleteAppointment()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要删除的预约"));
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要删除选中的预约吗？"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    int row = selected.first().row();
    int appointmentId = m_appointmentModel->getAppointmentId(row);
    
    if (m_appointmentManager->deleteAppointment(appointmentId)) {
        QMessageBox::information(this, tr("成功"), tr("预约删除成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("预约删除失败"));
    }
}

void AppointmentWidget::createAppointmentDialog(QDialog* dialog, bool isEdit, int appointmentId)
{
    QVariantMap appointmentData;
    if (isEdit) {
        appointmentData = m_appointmentManager->getAppointmentById(appointmentId);
    }
    
    QFormLayout* formLayout = new QFormLayout(dialog);
    
    QComboBox* patientCombo = new QComboBox(dialog);
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> patients = db.getAllPatients();
    for (const auto& patient : patients) {
        patientCombo->addItem(patient.value("name").toString(), patient.value("id"));
    }
    int patientId = appointmentData.value("patient_id").toInt();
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
    int doctorId = appointmentData.value("doctor_id").toInt();
    for (int i = 0; i < doctorCombo->count(); ++i) {
        if (doctorCombo->itemData(i).toInt() == doctorId) {
            doctorCombo->setCurrentIndex(i);
            break;
        }
    }
    
    QDateTimeEdit* appointmentTimeEdit = new QDateTimeEdit(dialog);
    appointmentTimeEdit->setCalendarPopup(true);
    appointmentTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    appointmentTimeEdit->setDateTime(appointmentData.value("appointment_time").toDateTime().isValid() ? 
                                      appointmentData.value("appointment_time").toDateTime() : QDateTime::currentDateTime());
    
    QComboBox* statusCombo = new QComboBox(dialog);
    statusCombo->addItem(tr("待确认"), "pending");
    statusCombo->addItem(tr("已确认"), "confirmed");
    statusCombo->addItem(tr("已完成"), "completed");
    statusCombo->addItem(tr("已取消"), "cancelled");
    statusCombo->setCurrentText(appointmentData.value("status").toString());
    
    QTextEdit* notesEdit = new QTextEdit(dialog);
    notesEdit->setMaximumHeight(100);
    notesEdit->setPlainText(appointmentData.value("notes").toString());
    
    formLayout->addRow(tr("病人:"), patientCombo);
    formLayout->addRow(tr("医生:"), doctorCombo);
    formLayout->addRow(tr("预约时间:"), appointmentTimeEdit);
    formLayout->addRow(tr("状态:"), statusCombo);
    formLayout->addRow(tr("备注:"), notesEdit);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, dialog);
    
    connect(buttonBox, &QDialogButtonBox::accepted, dialog, [this, dialog, isEdit, appointmentId, patientCombo, doctorCombo, appointmentTimeEdit, statusCombo, notesEdit]() {
        int patientId = patientCombo->currentData().toInt();
        int doctorId = doctorCombo->currentData().toInt();
        QDateTime appointmentTime = appointmentTimeEdit->dateTime();
        QString status = statusCombo->currentData().toString();
        QString notes = notesEdit->toPlainText().trimmed();
        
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
            success = m_appointmentManager->updateAppointment(appointmentId, patientId, doctorId, appointmentTime, status, notes);
        } else {
            success = m_appointmentManager->addAppointment(patientId, doctorId, appointmentTime, status, notes);
        }
        
        if (success) {
            dialog->accept();
        } else {
            QMessageBox::critical(dialog, tr("错误"), isEdit ? tr("更新预约失败") : tr("添加预约失败"));
        }
    });
    
    connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    
    formLayout->addRow(buttonBox);
}

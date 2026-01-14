#include "ui/PatientWidget.h"
#include "models/PatientModel.h"
#include "managers/PatientManager.h"
#include "utils/FileExporter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QDialogButtonBox>
#include <QDialog>
#include <QFormLayout>
#include <QDateEdit>
#include <QComboBox>

PatientWidget::PatientWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_patientModel(nullptr)
    , m_patientManager(nullptr)
    , m_searchEdit(nullptr)
    , m_addButton(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
    , m_searchButton(nullptr)
{
    m_patientModel = new PatientModel(this);
    m_patientManager = new PatientManager(this);
    
    connect(m_patientManager, &PatientManager::patientsChanged, this, [this]() {
        m_patientModel->setPatients(m_patientManager->getAllPatients());
    });
    
    createUI();
    loadData();
}

void PatientWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout* searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("搜索病人..."));
    m_searchButton = new QPushButton(tr("搜索"), this);
    
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchButton);
    
    connect(m_searchButton, &QPushButton::clicked, this, &PatientWidget::onSearchPatient);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PatientWidget::onSearchPatient);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_patientModel);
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
    
    connect(m_addButton, &QPushButton::clicked, this, &PatientWidget::onAddPatient);
    connect(m_editButton, &QPushButton::clicked, this, &PatientWidget::onEditPatient);
    connect(m_deleteButton, &QPushButton::clicked, this, &PatientWidget::onDeletePatient);
    
    mainLayout->addLayout(searchLayout);
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(buttonLayout);
}

void PatientWidget::loadData()
{
    m_patientManager->refresh();
    m_patientModel->setPatients(m_patientManager->getAllPatients());
}

bool PatientWidget::exportData(const QString& filePath, FileExporter::ExportFormat format)
{
    FileExporter exporter;
    return exporter.exportPatients(filePath, format);
}

bool PatientWidget::importData(const QString& filePath)
{
    FileExporter exporter;
    return exporter.importPatients(filePath);
}

void PatientWidget::onAddPatient()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("添加病人"));
    createPatientDialog(&dialog, false);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void PatientWidget::onEditPatient()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要编辑的病人"));
        return;
    }
    
    int row = selected.first().row();
    int patientId = m_patientModel->getPatientId(row);
    
    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑病人"));
    createPatientDialog(&dialog, true, patientId);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void PatientWidget::onDeletePatient()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要删除的病人"));
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要删除选中的病人吗？"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    int row = selected.first().row();
    int patientId = m_patientModel->getPatientId(row);
    
    if (m_patientManager->deletePatient(patientId)) {
        QMessageBox::information(this, tr("成功"), tr("病人删除成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("病人删除失败"));
    }
}

void PatientWidget::onSearchPatient()
{
    QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        m_patientModel->setPatients(m_patientManager->getAllPatients());
    } else {
        m_patientModel->setPatients(m_patientManager->searchPatients(keyword));
    }
}

void PatientWidget::createPatientDialog(QDialog* dialog, bool isEdit, int patientId)
{
    QVariantMap patientData;
    if (isEdit) {
        patientData = m_patientManager->getPatientById(patientId);
    }
    
    QFormLayout* formLayout = new QFormLayout(dialog);
    
    QLineEdit* nameEdit = new QLineEdit(dialog);
    nameEdit->setText(patientData.value("name").toString());
    
    QComboBox* genderCombo = new QComboBox(dialog);
    genderCombo->addItem(tr("男"), "男");
    genderCombo->addItem(tr("女"), "女");
    genderCombo->setCurrentText(patientData.value("gender").toString());
    
    QDateEdit* birthDateEdit = new QDateEdit(dialog);
    birthDateEdit->setCalendarPopup(true);
    birthDateEdit->setDate(patientData.value("birth_date").toDate().isValid() ? 
                             patientData.value("birth_date").toDate() : QDate::currentDate());
    
    QLineEdit* phoneEdit = new QLineEdit(dialog);
    phoneEdit->setText(patientData.value("phone").toString());
    
    QLineEdit* addressEdit = new QLineEdit(dialog);
    addressEdit->setText(patientData.value("address").toString());
    
    QLineEdit* idCardEdit = new QLineEdit(dialog);
    idCardEdit->setText(patientData.value("id_card").toString());
    
    formLayout->addRow(tr("姓名:"), nameEdit);
    formLayout->addRow(tr("性别:"), genderCombo);
    formLayout->addRow(tr("出生日期:"), birthDateEdit);
    formLayout->addRow(tr("电话:"), phoneEdit);
    formLayout->addRow(tr("地址:"), addressEdit);
    formLayout->addRow(tr("身份证号:"), idCardEdit);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, dialog);
    
    connect(buttonBox, &QDialogButtonBox::accepted, dialog, [this, dialog, isEdit, patientId, nameEdit, genderCombo, birthDateEdit, phoneEdit, addressEdit, idCardEdit]() {
        QString name = nameEdit->text().trimmed();
        QString gender = genderCombo->currentData().toString();
        QDate birthDate = birthDateEdit->date();
        QString phone = phoneEdit->text().trimmed();
        QString address = addressEdit->text().trimmed();
        QString idCard = idCardEdit->text().trimmed();
        
        if (name.isEmpty()) {
            QMessageBox::warning(dialog, tr("警告"), tr("姓名不能为空"));
            return;
        }
        
        bool success;
        if (isEdit) {
            success = m_patientManager->updatePatient(patientId, name, gender, birthDate, phone, address, idCard);
        } else {
            success = m_patientManager->addPatient(name, gender, birthDate, phone, address, idCard);
        }
        
        if (success) {
            dialog->accept();
        } else {
            QMessageBox::critical(dialog, tr("错误"), isEdit ? tr("更新病人失败") : tr("添加病人失败"));
        }
    });
    
    connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    
    formLayout->addRow(buttonBox);
}

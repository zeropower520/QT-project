#include "ui/DoctorWidget.h"
#include "models/DoctorModel.h"
#include "managers/DoctorManager.h"
#include "utils/FileExporter.h"
#include "database/DatabaseManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDateEdit>
#include <QDialogButtonBox>

DoctorWidget::DoctorWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_doctorModel(nullptr)
    , m_doctorManager(nullptr)
    , m_searchEdit(nullptr)
    , m_addButton(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
    , m_searchButton(nullptr)
{
    m_doctorModel = new DoctorModel(this);
    m_doctorManager = new DoctorManager(this);
    
    connect(m_doctorManager, &DoctorManager::doctorsChanged, this, [this]() {
        m_doctorModel->setDoctors(m_doctorManager->getAllDoctors());
    });
    
    createUI();
    loadData();
}

void DoctorWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout* searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("搜索医生..."));
    m_searchButton = new QPushButton(tr("搜索"), this);
    
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchButton);
    
    connect(m_searchButton, &QPushButton::clicked, this, &DoctorWidget::onSearchDoctor);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &DoctorWidget::onSearchDoctor);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_doctorModel);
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
    
    connect(m_addButton, &QPushButton::clicked, this, &DoctorWidget::onAddDoctor);
    connect(m_editButton, &QPushButton::clicked, this, &DoctorWidget::onEditDoctor);
    connect(m_deleteButton, &QPushButton::clicked, this, &DoctorWidget::onDeleteDoctor);
    
    mainLayout->addLayout(searchLayout);
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(buttonLayout);
}

void DoctorWidget::loadData()
{
    m_doctorManager->refresh();
    m_doctorModel->setDoctors(m_doctorManager->getAllDoctors());
}

bool DoctorWidget::exportData(const QString& filePath, FileExporter::ExportFormat format)
{
    FileExporter exporter;
    return exporter.exportDoctors(filePath, format);
}

void DoctorWidget::onAddDoctor()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("添加医生"));
    createDoctorDialog(&dialog, false);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void DoctorWidget::onEditDoctor()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要编辑的医生"));
        return;
    }
    
    int row = selected.first().row();
    int doctorId = m_doctorModel->getDoctorId(row);
    
    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑医生"));
    createDoctorDialog(&dialog, true, doctorId);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void DoctorWidget::onDeleteDoctor()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要删除的医生"));
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要删除选中的医生吗？"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    int row = selected.first().row();
    int doctorId = m_doctorModel->getDoctorId(row);
    
    if (m_doctorManager->deleteDoctor(doctorId)) {
        QMessageBox::information(this, tr("成功"), tr("医生删除成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("医生删除失败"));
    }
}

void DoctorWidget::onSearchDoctor()
{
    QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        m_doctorModel->setDoctors(m_doctorManager->getAllDoctors());
    } else {
        m_doctorModel->setDoctors(m_doctorManager->searchDoctors(keyword));
    }
}

void DoctorWidget::createDoctorDialog(QDialog* dialog, bool isEdit, int doctorId)
{
    QVariantMap doctorData;
    if (isEdit) {
        doctorData = m_doctorManager->getDoctorById(doctorId);
    }
    
    QFormLayout* formLayout = new QFormLayout(dialog);
    
    QLineEdit* nameEdit = new QLineEdit(dialog);
    nameEdit->setText(doctorData.value("name").toString());
    
    QComboBox* genderCombo = new QComboBox(dialog);
    genderCombo->addItem(tr("男"), "男");
    genderCombo->addItem(tr("女"), "女");
    genderCombo->setCurrentText(doctorData.value("gender").toString());
    
    QLineEdit* titleEdit = new QLineEdit(dialog);
    titleEdit->setText(doctorData.value("title").toString());
    
    QLineEdit* phoneEdit = new QLineEdit(dialog);
    phoneEdit->setText(doctorData.value("phone").toString());
    
    QComboBox* deptCombo = new QComboBox(dialog);
    DatabaseManager& db = DatabaseManager::instance();
    QVector<QVariantMap> departments = db.getAllDepartments();
    for (const auto& dept : departments) {
        deptCombo->addItem(dept.value("name").toString(), dept.value("id"));
    }
    int deptId = doctorData.value("department_id").toInt();
    for (int i = 0; i < deptCombo->count(); ++i) {
        if (deptCombo->itemData(i).toInt() == deptId) {
            deptCombo->setCurrentIndex(i);
            break;
        }
    }
    
    formLayout->addRow(tr("姓名:"), nameEdit);
    formLayout->addRow(tr("性别:"), genderCombo);
    formLayout->addRow(tr("职称:"), titleEdit);
    formLayout->addRow(tr("电话:"), phoneEdit);
    formLayout->addRow(tr("科室:"), deptCombo);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, dialog);
    
    connect(buttonBox, &QDialogButtonBox::accepted, dialog, [this, dialog, isEdit, doctorId, nameEdit, genderCombo, titleEdit, phoneEdit, deptCombo]() {
        QString name = nameEdit->text().trimmed();
        QString gender = genderCombo->currentData().toString();
        QString title = titleEdit->text().trimmed();
        QString phone = phoneEdit->text().trimmed();
        int deptId = deptCombo->currentData().toInt();
        
        if (name.isEmpty()) {
            QMessageBox::warning(dialog, tr("警告"), tr("姓名不能为空"));
            return;
        }
        
        bool success;
        if (isEdit) {
            success = m_doctorManager->updateDoctor(doctorId, name, gender, title, phone, deptId);
        } else {
            success = m_doctorManager->addDoctor(name, gender, title, phone, deptId);
        }
        
        if (success) {
            dialog->accept();
        } else {
            QMessageBox::critical(dialog, tr("错误"), isEdit ? tr("更新医生失败") : tr("添加医生失败"));
        }
    });
    
    connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    
    formLayout->addRow(buttonBox);
}

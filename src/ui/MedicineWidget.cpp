#include "ui/MedicineWidget.h"
#include "models/MedicineModel.h"
#include "managers/MedicineManager.h"
#include "utils/FileExporter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QDialogButtonBox>

MedicineWidget::MedicineWidget(QWidget* parent)
    : QWidget(parent)
    , m_tableView(nullptr)
    , m_medicineModel(nullptr)
    , m_medicineManager(nullptr)
    , m_searchEdit(nullptr)
    , m_addButton(nullptr)
    , m_editButton(nullptr)
    , m_deleteButton(nullptr)
    , m_searchButton(nullptr)
{
    m_medicineModel = new MedicineModel(this);
    m_medicineManager = new MedicineManager(this);
    
    connect(m_medicineManager, &MedicineManager::medicinesChanged, this, [this]() {
        m_medicineModel->setMedicines(m_medicineManager->getAllMedicines());
    });
    
    createUI();
    loadData();
}

void MedicineWidget::createUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout* searchLayout = new QHBoxLayout();
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("搜索药品..."));
    m_searchButton = new QPushButton(tr("搜索"), this);
    
    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchButton);
    
    connect(m_searchButton, &QPushButton::clicked, this, &MedicineWidget::onSearchMedicine);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MedicineWidget::onSearchMedicine);
    
    m_tableView = new QTableView(this);
    m_tableView->setModel(m_medicineModel);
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
    
    connect(m_addButton, &QPushButton::clicked, this, &MedicineWidget::onAddMedicine);
    connect(m_editButton, &QPushButton::clicked, this, &MedicineWidget::onEditMedicine);
    connect(m_deleteButton, &QPushButton::clicked, this, &MedicineWidget::onDeleteMedicine);
    
    mainLayout->addLayout(searchLayout);
    mainLayout->addWidget(m_tableView);
    mainLayout->addLayout(buttonLayout);
}

void MedicineWidget::loadData()
{
    m_medicineManager->refresh();
    m_medicineModel->setMedicines(m_medicineManager->getAllMedicines());
}

bool MedicineWidget::exportData(const QString& filePath, FileExporter::ExportFormat format)
{
    FileExporter exporter;
    return exporter.exportMedicines(filePath, format);
}

bool MedicineWidget::importData(const QString& filePath)
{
    FileExporter exporter;
    return exporter.importMedicines(filePath);
}

void MedicineWidget::onAddMedicine()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("添加药品"));
    createMedicineDialog(&dialog, false);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void MedicineWidget::onEditMedicine()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要编辑的药品"));
        return;
    }
    
    int row = selected.first().row();
    int medicineId = m_medicineModel->getMedicineId(row);
    
    QDialog dialog(this);
    dialog.setWindowTitle(tr("编辑药品"));
    createMedicineDialog(&dialog, true, medicineId);
    
    if (dialog.exec() == QDialog::Accepted) {
        loadData();
    }
}

void MedicineWidget::onDeleteMedicine()
{
    QModelIndexList selected = m_tableView->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, tr("警告"), tr("请选择要删除的药品"));
        return;
    }
    
    int result = QMessageBox::question(this, tr("确认"), tr("确定要删除选中的药品吗？"));
    if (result != QMessageBox::Yes) {
        return;
    }
    
    int row = selected.first().row();
    int medicineId = m_medicineModel->getMedicineId(row);
    
    if (m_medicineManager->deleteMedicine(medicineId)) {
        QMessageBox::information(this, tr("成功"), tr("药品删除成功"));
    } else {
        QMessageBox::critical(this, tr("错误"), tr("药品删除失败"));
    }
}

void MedicineWidget::onSearchMedicine()
{
    QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        m_medicineModel->setMedicines(m_medicineManager->getAllMedicines());
    } else {
        m_medicineModel->setMedicines(m_medicineManager->searchMedicines(keyword));
    }
}

void MedicineWidget::createMedicineDialog(QDialog* dialog, bool isEdit, int medicineId)
{
    QVariantMap medicineData;
    if (isEdit) {
        medicineData = m_medicineManager->getMedicineById(medicineId);
    }
    
    QFormLayout* formLayout = new QFormLayout(dialog);
    
    QLineEdit* nameEdit = new QLineEdit(dialog);
    nameEdit->setText(medicineData.value("name").toString());
    
    QLineEdit* specEdit = new QLineEdit(dialog);
    specEdit->setText(medicineData.value("specification").toString());
    
    QLineEdit* manufacturerEdit = new QLineEdit(dialog);
    manufacturerEdit->setText(medicineData.value("manufacturer").toString());
    
    QDoubleSpinBox* priceSpin = new QDoubleSpinBox(dialog);
    priceSpin->setRange(0, 100000);
    priceSpin->setDecimals(2);
    priceSpin->setValue(medicineData.value("price").toDouble());
    
    QSpinBox* stockSpin = new QSpinBox(dialog);
    stockSpin->setRange(0, 100000);
    stockSpin->setValue(medicineData.value("stock").toInt());
    
    QLineEdit* unitEdit = new QLineEdit(dialog);
    unitEdit->setText(medicineData.value("unit").toString());
    
    formLayout->addRow(tr("药品名称:"), nameEdit);
    formLayout->addRow(tr("规格:"), specEdit);
    formLayout->addRow(tr("生产厂家:"), manufacturerEdit);
    formLayout->addRow(tr("价格:"), priceSpin);
    formLayout->addRow(tr("库存:"), stockSpin);
    formLayout->addRow(tr("单位:"), unitEdit);
    
    QDialogButtonBox* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, dialog);
    
    connect(buttonBox, &QDialogButtonBox::accepted, dialog, [this, dialog, isEdit, medicineId, nameEdit, specEdit, manufacturerEdit, priceSpin, stockSpin, unitEdit]() {
        QString name = nameEdit->text().trimmed();
        QString spec = specEdit->text().trimmed();
        QString manufacturer = manufacturerEdit->text().trimmed();
        double price = priceSpin->value();
        int stock = stockSpin->value();
        QString unit = unitEdit->text().trimmed();
        
        if (name.isEmpty()) {
            QMessageBox::warning(dialog, tr("警告"), tr("药品名称不能为空"));
            return;
        }
        
        bool success;
        if (isEdit) {
            success = m_medicineManager->updateMedicine(medicineId, name, spec, manufacturer, price, stock, unit);
        } else {
            success = m_medicineManager->addMedicine(name, spec, manufacturer, price, stock, unit);
        }
        
        if (success) {
            dialog->accept();
        } else {
            QMessageBox::critical(dialog, tr("错误"), isEdit ? tr("更新药品失败") : tr("添加药品失败"));
        }
    });
    
    connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::reject);
    
    formLayout->addRow(buttonBox);
}

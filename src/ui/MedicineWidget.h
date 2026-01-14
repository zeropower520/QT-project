#ifndef MEDICINEWIDGET_H
#define MEDICINEWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include "utils/FileExporter.h"

class MedicineModel;
class MedicineManager;

class MedicineWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MedicineWidget(QWidget* parent = nullptr);

    void loadData();
    bool exportData(const QString& filePath, FileExporter::ExportFormat format);
    bool importData(const QString& filePath);

private slots:
    void onAddMedicine();
    void onEditMedicine();
    void onDeleteMedicine();
    void onSearchMedicine();

private:
    void createUI();
    void createMedicineDialog(QDialog* dialog, bool isEdit = false, int medicineId = -1);

    QTableView* m_tableView;
    MedicineModel* m_medicineModel;
    MedicineManager* m_medicineManager;
    
    QLineEdit* m_searchEdit;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_searchButton;
};

#endif

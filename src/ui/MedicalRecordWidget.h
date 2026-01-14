#ifndef MEDICALRECORDWIDGET_H
#define MEDICALRECORDWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include "utils/FileExporter.h"

class MedicalRecordModel;
class MedicalRecordManager;

class MedicalRecordWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MedicalRecordWidget(QWidget* parent = nullptr);

    void loadData();
    bool exportData(const QString& filePath, FileExporter::ExportFormat format);

private slots:
    void onAddRecord();
    void onEditRecord();
    void onDeleteRecord();

private:
    void createUI();
    void createRecordDialog(QDialog* dialog, bool isEdit = false, int recordId = -1);

    QTableView* m_tableView;
    MedicalRecordModel* m_recordModel;
    MedicalRecordManager* m_recordManager;
    
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
};

#endif

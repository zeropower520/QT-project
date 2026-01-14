#ifndef PATIENTWIDGET_H
#define PATIENTWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QFormLayout>
#include <QDialog>
#include <QDateEdit>
#include <QComboBox>
#include <QTextEdit>
#include "utils/FileExporter.h"

class PatientModel;
class PatientManager;

class PatientWidget : public QWidget
{
    Q_OBJECT

public:
    explicit PatientWidget(QWidget* parent = nullptr);

    void loadData();
    bool exportData(const QString& filePath, FileExporter::ExportFormat format);
    bool importData(const QString& filePath);

private slots:
    void onAddPatient();
    void onEditPatient();
    void onDeletePatient();
    void onSearchPatient();

private:
    void createUI();
    void createPatientDialog(QDialog* dialog, bool isEdit = false, int patientId = -1);

    QTableView* m_tableView;
    PatientModel* m_patientModel;
    PatientManager* m_patientManager;
    
    QLineEdit* m_searchEdit;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_searchButton;
};

#endif

#ifndef DOCTORWIDGET_H
#define DOCTORWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include "utils/FileExporter.h"

class DoctorModel;
class DoctorManager;

class DoctorWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorWidget(QWidget* parent = nullptr);

    void loadData();
    bool exportData(const QString& filePath, FileExporter::ExportFormat format);

private slots:
    void onAddDoctor();
    void onEditDoctor();
    void onDeleteDoctor();
    void onSearchDoctor();

private:
    void createUI();
    void createDoctorDialog(QDialog* dialog, bool isEdit = false, int doctorId = -1);

    QTableView* m_tableView;
    DoctorModel* m_doctorModel;
    DoctorManager* m_doctorManager;
    
    QLineEdit* m_searchEdit;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
    QPushButton* m_searchButton;
};

#endif

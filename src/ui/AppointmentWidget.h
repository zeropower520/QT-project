#ifndef APPOINTMENTWIDGET_H
#define APPOINTMENTWIDGET_H

#include <QWidget>
#include <QTableView>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include "utils/FileExporter.h"

class AppointmentModel;
class AppointmentManager;

class AppointmentWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AppointmentWidget(QWidget* parent = nullptr);

    void loadData();
    bool exportData(const QString& filePath, FileExporter::ExportFormat format);

private slots:
    void onAddAppointment();
    void onEditAppointment();
    void onDeleteAppointment();

private:
    void createUI();
    void createAppointmentDialog(QDialog* dialog, bool isEdit = false, int appointmentId = -1);

    QTableView* m_tableView;
    AppointmentModel* m_appointmentModel;
    AppointmentManager* m_appointmentManager;
    
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
};

#endif

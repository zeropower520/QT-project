#ifndef MEDICALRECORDMODEL_H
#define MEDICALRECORDMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class MedicalRecordModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        PatientIdRole,
        PatientNameRole,
        DoctorIdRole,
        DoctorNameRole,
        DiagnosisRole,
        SymptomsRole,
        VisitDateRole,
        CostRole,
        CreatedAtRole
    };

    explicit MedicalRecordModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setMedicalRecords(const QVector<QVariantMap>& records);
    void addMedicalRecord(const QVariantMap& record);
    void updateMedicalRecord(int row, const QVariantMap& record);
    void removeMedicalRecord(int row);

    QVariantMap getMedicalRecord(int row) const;
    int getMedicalRecordId(int row) const;

private:
    QVector<QVariantMap> m_records;
};

#endif

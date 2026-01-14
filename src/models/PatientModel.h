#ifndef PATIENTMODEL_H
#define PATIENTMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class PatientModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        GenderRole,
        BirthDateRole,
        PhoneRole,
        AddressRole,
        IdCardRole,
        CreatedAtRole
    };

    explicit PatientModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setPatients(const QVector<QVariantMap>& patients);
    void addPatient(const QVariantMap& patient);
    void updatePatient(int row, const QVariantMap& patient);
    void removePatient(int row);

    QVariantMap getPatient(int row) const;
    int getPatientId(int row) const;

private:
    QVector<QVariantMap> m_patients;
};

#endif

#ifndef DOCTORMODEL_H
#define DOCTORMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include <QVariantMap>

class DoctorModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        GenderRole,
        TitleRole,
        PhoneRole,
        DepartmentIdRole,
        DepartmentNameRole,
        CreatedAtRole
    };

    explicit DoctorModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    void setDoctors(const QVector<QVariantMap>& doctors);
    void addDoctor(const QVariantMap& doctor);
    void updateDoctor(int row, const QVariantMap& doctor);
    void removeDoctor(int row);

    QVariantMap getDoctor(int row) const;
    int getDoctorId(int row) const;

private:
    QVector<QVariantMap> m_doctors;
};

#endif

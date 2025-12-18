#ifndef DOCSTABLEMODEL_H
#define DOCSTABLEMODEL_H

#include <QAbstractTableModel>
#include <QJsonArray>

class DocsTableModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit DocsTableModel(QObject *parent = nullptr);

    // Обновить данные в таблице
    void setData(const QJsonArray& data);

    // Обязательные методы для Qt модели
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

private:
    QJsonArray m_data;
    QStringList m_headers;
};

#endif // DOCSTABLEMODEL_H
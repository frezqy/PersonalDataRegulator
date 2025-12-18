#include "DocsTableModel.h"
#include <QJsonObject>

DocsTableModel::DocsTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    // Заголовки столбцов
    m_headers << "ID" << "Номер" << "Название" << "Категория" << "Дата" << "Статус";
}

void DocsTableModel::setData(const QJsonArray& data) {
    beginResetModel(); // Сообщаем таблице, что данные полностью меняются
    m_data = data;
    endResetModel();
}

int DocsTableModel::rowCount(const QModelIndex &) const {
    return m_data.size();
}

int DocsTableModel::columnCount(const QModelIndex &) const {
    return m_headers.size();
}

QVariant DocsTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        return m_headers.value(section);
    }
    return QVariant();
}

QVariant DocsTableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole)
        return QVariant();

    QJsonObject item = m_data[index.row()].toObject();

    switch (index.column()) {
        case 0: return item["id"].toInt();
        case 1: return item["number"].toString();
        case 2: return item["title"].toString();
        case 3: return item["category"].toString();
        case 4: return item["date"].toString();
        case 5: return item["status"].toString();
    }
    return QVariant();
}
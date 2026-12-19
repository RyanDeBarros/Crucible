#pragma once

#include <crucible/gui/storage/type_selector/type_selector.hpp>

#include <crucible/gui/util/element_table_model.hpp>

#include <QStyledItemDelegate>

namespace crucible::core::typing
{

struct Simplex;

} // crucible::core::typing

namespace crucible::gui
{

class TypeSelectorDelegate
    : public QStyledItemDelegate
{
    Q_OBJECT

public:
    using Config = TypeSelector::Config;

private:
    Config config_;

public:
    explicit TypeSelectorDelegate(Config config = {}, QObject* parent = nullptr);

    QWidget* createEditor(
        QWidget* parent,
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override;

    void paint(
        QPainter* painter,
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override;

    void setEditorData(QWidget* editor, const QModelIndex& index) const override;

    void setModelData(
        QWidget* editor,
        QAbstractItemModel* model,
        const QModelIndex& index) const override;

    QSize sizeHint(
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override;
};

template<typename Element>
struct TypeSelectorColumn
    : public DelegateColumn<Element>
{
    using Super = DelegateColumn<Element>;

    using GetterFn = std::function<OptType(size_t row, const Element& element)>;
    using SetterFn = std::function<bool(size_t row, Element& element, OptType type)>;
    using Config = TypeSelectorDelegate::Config;

    GetterFn get_type;
    SetterFn set_type;
    Config config;

    TypeSelectorColumn(
        GetterFn get_type,
        SetterFn set_type,
        Config config,
        ColumnConfig column_config = ColumnConfig::kStretchXFitY)
        : Super(std::move(column_config))
        , get_type(std::move(get_type))
        , set_type(std::move(set_type))
        , config(std::move(config))
    {
    }

    QAbstractItemDelegate* newDelegate(ElementTableModelBase& table) const override
    {
        return new TypeSelectorDelegate(config, &table);
    }

    QVariant data(size_t row, const Element& element, int role) const override
    {
        if (role == Qt::DisplayRole || role == Qt::EditRole)
            return QVariant::fromValue(get_type(row, element));
        else
            return {};
    }

    bool setData(size_t row, Element& element, const QVariant& value, int role) override
    {
        if (role != Qt::EditRole)
            return false;

        if (value.canConvert<OptType>())
            return set_type(row, element, value.value<OptType>());
        else
            return false;
    }
};

} // crucible::gui

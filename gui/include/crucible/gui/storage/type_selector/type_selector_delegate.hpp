#pragma once

#include <crucible/gui/util/element_table_model.hpp>

#include <QStyledItemDelegate>

namespace crucible::core::typing
{

struct Simplex;

} // crucible::core::typing

namespace crucible::gui
{

struct OptType;

class TypeSelectorDelegate
    : public QStyledItemDelegate
{
    Q_OBJECT

public:
    using FilterFn = std::function<bool(const core::typing::Simplex&)>;

private:
    FilterFn filter_;

public:
    explicit TypeSelectorDelegate(FilterFn filter, QObject* parent = nullptr);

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
    using FilterFn = TypeSelectorDelegate::FilterFn;

    GetterFn get_type;
    SetterFn set_type;
    FilterFn filter;

    TypeSelectorColumn(
        GetterFn get_type,
        SetterFn set_type,
        FilterFn filter,
        ColumnConfig config = ColumnConfig::kStretchXFitY)
        : Super(std::move(config))
        , get_type(std::move(get_type))
        , set_type(std::move(set_type))
        , filter(std::move(filter))
    {
    }

    QAbstractItemDelegate* newDelegate(ElementTableModelBase& table) const override
    {
        return new TypeSelectorDelegate(filter, &table);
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

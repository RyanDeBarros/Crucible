#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

#include <crucible/gui/storage/data_entry/bool_data_entry.hpp>
#include <crucible/gui/storage/data_entry/enum_data_entry.hpp>
#include <crucible/gui/storage/data_entry/float_data_entry.hpp>
#include <crucible/gui/storage/data_entry/int_data_entry.hpp>
#include <crucible/gui/storage/data_entry/joker_data_entry.hpp>
#include <crucible/gui/storage/data_entry/list_data_entry.hpp>
#include <crucible/gui/storage/data_entry/map_data_entry.hpp>
#include <crucible/gui/storage/data_entry/pointer_data_entry.hpp>
#include <crucible/gui/storage/data_entry/set_data_entry.hpp>
#include <crucible/gui/storage/data_entry/string_data_entry.hpp>
#include <crucible/gui/storage/data_entry/struct_data_entry.hpp>

#include <crucible/core/typing/storage.hpp>

namespace crucible::gui
{

DataEntryWidget::DataEntryWidget(Type type, QWidget* parent)
    : QWidget(parent)
    , type_(type)
{
}

bool DataEntryWidget::isComplete() const
{
    return true;
}

const DataEntryWidget::Type& DataEntryWidget::type() const
{
    return type_;
}

DataEntryWidget::Storage DataEntryWidget::makeStorage() const
{
    switch (storageState())
    {
    case StorageState::Null:
        return Storage::make_null(type_);

    case StorageState::Uninitialized:
        return Storage::make_uninitialized(type_);

    case StorageState::Initialized:
        return Storage::make_initialized(type_, makePayload());

    default:
        throw std::runtime_error("Unsupported storage state");
    }
}

DataEntryWidget* DataEntryWidget::makeNew(const DataEntryWidget::Type& type, QWidget* parent)
{
    switch (type.simplex().kind)
    {
    case Kind::Bool:
        return new BoolDataEntry(parent);

    case Kind::Int:
        return new IntDataEntry(parent);

    case Kind::Float:
        return new FloatDataEntry(parent);

    case Kind::String:
        return new StringDataEntry(parent);

    case Kind::Pointer:
        return new PointerDataEntry(type.underlying(0), parent);

    case Kind::Enum:
        return new EnumDataEntry(type.simplex().user, parent);

    case Kind::List:
        return new ListDataEntry(type.underlying(0), parent);

    case Kind::Set:
        return new SetDataEntry(type.underlying(0), parent);

    case Kind::Map:
        return new MapDataEntry(type.underlying(0), type.underlying(1), parent);

    case Kind::Struct:
        return new StructDataEntry(type.simplex().user, parent);

    case Kind::Joker:
        return new JokerDataEntry(parent);

    default:
        throw std::runtime_error("Unsupported type");
    }
}

} // crucible::gui

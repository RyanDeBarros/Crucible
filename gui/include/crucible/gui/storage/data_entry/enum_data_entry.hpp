#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QComboBox;

namespace crucible::core::typing
{

struct EnumPayload;

} // crucible::core::typing

namespace crucible::gui
{

struct EnumObserver;

class EnumDataEntry
    : public DataEntryWidget
{
    friend struct EnumObserver;

    QComboBox* combo_box_ = nullptr;
    std::unique_ptr<EnumObserver> enum_observer_;

public:
    explicit EnumDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;
    
    void setData(StorageState state, const core::typing::EnumPayload& payload);

private:
    void configureItems();
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::EnumPayload>
{
    using Widget = EnumDataEntry;
};

} // detail

} // crucible::gui

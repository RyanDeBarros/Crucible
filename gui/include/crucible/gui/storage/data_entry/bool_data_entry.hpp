#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QCheckBox;

namespace crucible::core::typing
{

struct BoolPayload;

} // crucible::core::typing

namespace crucible::gui
{

class BoolDataEntry
    : public DataEntryWidget
{
    QCheckBox* check_box_ = nullptr;

public:
    explicit BoolDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::BoolPayload& payload);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::BoolPayload>
{
    using Widget = BoolDataEntry;
};

} // detail

} // crucible::gui

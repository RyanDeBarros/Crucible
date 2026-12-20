#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QDoubleSpinBox;

namespace crucible::core::typing
{

struct FloatPayload;

} // crucible::core::typing

namespace crucible::gui
{

class FloatDataEntry
    : public DataEntryWidget
{
    QDoubleSpinBox* spin_box_ = nullptr;

public:
    explicit FloatDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::FloatPayload& payload);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::FloatPayload>
{
    using Widget = FloatDataEntry;
};

} // detail

} // crucible::gui

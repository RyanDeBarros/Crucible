#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QSpinBox;

namespace crucible::core::typing
{

struct IntPayload;

} // crucible::core::typing

namespace crucible::gui
{

class IntDataEntry
    : public DataEntryWidget
{
    QSpinBox* spin_box_ = nullptr;

public:
    explicit IntDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::IntPayload& payload);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::IntPayload>
{
    using Widget = IntDataEntry;
};

} // detail

} // crucible::gui

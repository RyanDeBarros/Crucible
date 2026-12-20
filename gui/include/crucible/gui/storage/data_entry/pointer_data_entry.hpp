#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QComboBox;

namespace crucible::core::typing
{

struct PointerPayload;

} // crucible::core::typing

namespace crucible::gui
{

class PointerDataEntry
    : public DataEntryWidget
{
    QComboBox* combo_box_ = nullptr;

public:
    explicit PointerDataEntry(const Type& underlying_type, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::PointerPayload& payload);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::PointerPayload>
{
    using Widget = PointerDataEntry;
};

} // detail

} // crucible::gui

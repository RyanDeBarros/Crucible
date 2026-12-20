#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

class QLineEdit;

namespace crucible::core::typing
{

struct StringPayload;

} // crucible::core::typing

namespace crucible::gui
{

class StringDataEntry
    : public DataEntryWidget
{
    QLineEdit* line_edit_ = nullptr;

public:
    explicit StringDataEntry(QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::StringPayload& payload);
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::StringPayload>
{
    using Widget = StringDataEntry;
};

} // detail

} // crucible::gui

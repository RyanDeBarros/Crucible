#pragma once

#include <crucible/gui/storage/data_entry/data_entry_widget.hpp>

namespace crucible::core::typing
{

struct StructPayload;

} // crucible::core::typing

namespace crucible::gui
{

class StandardTree;

struct StructObserver;

class StructDataEntry
    : public DataEntryWidget
{
    friend struct StructObserver;

    StandardTree* tree_;
    std::vector<DataEntryWidget*> field_widgets_;
    std::unique_ptr<StructObserver> struct_observer_;

public:
    explicit StructDataEntry(UserInstance user, QWidget* parent = nullptr);

    reflector::box makePayload() const override;
    void setData(StorageState state, const reflector::box& payload) override;

    void setData(StorageState state, const core::typing::StructPayload& payload);

private:
    void configureFields();
};

namespace detail
{

template<>
struct DataEntryExtension<core::typing::StructPayload>
{
    using Widget = StructDataEntry;
};

} // detail

} // crucible::gui

#pragma once

#include <crucible/core/typing/type.hpp>

#include <crucible/core/util/false.hpp>

#include <QWidget>

namespace reflector
{

class box;

} // reflector

namespace crucible::core::typing
{

enum class StorageState;
class Storage;

} // crucible::core::typing

namespace crucible::gui
{

class DataEntryWidget
    : public QWidget
{
    Q_OBJECT;

public:
    using Kind = core::typing::Kind;
    using Storage = core::typing::Storage;
    using StorageState = core::typing::StorageState;
    using Type = core::typing::Type;
    using UserInstance = core::typing::UserInstance;

private:
    Type type_;

public:
    explicit DataEntryWidget(Type type, QWidget* parent = nullptr);

    virtual ~DataEntryWidget() = default;

signals:
    void editingFinished();

public:
    virtual reflector::box makePayload() const = 0;
    virtual void setData(StorageState state, const reflector::box& payload) = 0;
    virtual StorageState storageState() const;
    virtual bool isComplete() const;
    
    const Type& type() const;

    Storage makeStorage() const;

    static DataEntryWidget* makeNew(const DataEntryWidget::Type& type, QWidget* parent = nullptr);
};

namespace detail
{

template<typename Payload>
struct DataEntryExtension
{
    static_assert(kFalse<Payload>);
};

} // detail

template<typename Payload>
using DataEntryExtension = detail::DataEntryExtension<Payload>::Widget;

} // crucible::gui

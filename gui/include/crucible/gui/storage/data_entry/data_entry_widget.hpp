#pragma once

#include <crucible/core/typing/type.hpp>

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
    virtual StorageState storageState() const = 0;
    virtual bool isComplete() const;
    
    const Type& type() const;

    Storage makeStorage() const;

    static DataEntryWidget* makeNew(const DataEntryWidget::Type& type, QWidget* parent = nullptr);
};

} // crucible::gui

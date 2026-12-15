#pragma once

#include <crucible/core/typing/storage.hpp>

#include <QWidget>

namespace crucible::gui
{

class DataEntryWidget
    : public QWidget
{
    Q_OBJECT;

public:
    using Kind = core::typing::Kind;
    using UserInstance = core::typing::UserInstance;
    using Type = core::typing::Type;
    using Storage = core::typing::Storage;
    using StorageState = core::typing::StorageState;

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
    
    const Type& type() const;

    Storage makeStorage() const;

    static DataEntryWidget* makeNew(const DataEntryWidget::Type& type, QWidget* parent = nullptr);
};

} // crucible::gui

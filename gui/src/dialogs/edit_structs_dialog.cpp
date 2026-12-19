#include <crucible/gui/dialogs/edit_structs_dialog.hpp>

#include <crucible/gui/storage/type_selector/type_selector.hpp>
#include <crucible/gui/storage/type_selector/type_selector_delegate.hpp>

#include <crucible/gui/util/alerts.hpp>
#include <crucible/gui/util/colors.hpp>
#include <crucible/gui/util/delegate_columns.hpp>
#include <crucible/gui/util/item_delegates.hpp>
#include <crucible/gui/util/layout_helpers.hpp>
#include <crucible/gui/util/repr.hpp>
#include <crucible/gui/util/stylesheet.hpp>

#include <crucible/core/typing/enum_registry.hpp>
#include <crucible/core/typing/struct_registry.hpp>
#include <crucible/core/typing/type.hpp>

#include <QCloseEvent>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <generated/strings.h>

namespace crucible::gui
{

StructListView::StructListView(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QHBoxLayout(this);

    layout->addWidget(initTable(), 1);
    addSeparator(*layout);
    layout->addLayout(initOptions());
}

void StructListView::loadStructs()
{
    std::vector<StructTemplate> structs;

    auto lock = core::typing::gStructRegistry.read();
    for (auto [handle, element] : lock().range())
    {
        structs.push_back({
            .title = QString::fromStdString(element.title),
            .user = handle,
            .id = hexToString(handle)
        });
    }

    model_->setElements(std::move(structs));
}

QTableView* StructListView::initTable()
{
    TableModel::ColumnList columns{
        std::make_unique<DataColumn<StructTemplate>>(
            [](size_t row, const StructTemplate& element, int role) -> QVariant {
                if (role == Qt::DisplayRole)
                    return element.title;
                else
                    return {};
            }),
        std::make_unique<EditButtonColumn<StructTemplate>>(),
        std::make_unique<DataColumn<StructTemplate>>(
            [](size_t row, const StructTemplate& element, int role) -> QVariant {
                if (role == Qt::DisplayRole)
                    return element.id;
                else
                    return {};
            }),
        std::make_unique<DeleteButtonColumn<StructTemplate>>()
    };

    auto* table = new QTableView(this);
    model_ = new TableModel(
        std::move(columns),
        *table,
        {
            .pre_delete_check = [this](size_t row) -> bool {
                auto reply = QMessageBox::question(
                    this,
                    en::Structs.Delete(),
                    en::Structs.ConfirmDelete().arg(model_->at(row).title),
                    { QMessageBox::Yes, QMessageBox::No },
                    QMessageBox::No);

                return reply == QMessageBox::Yes;
            }
        },
        this);

    connect(model_, &TableModel::editRequested, this, [this](size_t row) {
        Q_EMIT editRequested(model_->at(row).user);
    });
    connect(model_, &TableModel::deleteRequested, this, [this](size_t row) {
        Q_EMIT deleteRequested(model_->at(row).user);
    });

    table->setSelectionMode(QAbstractItemView::NoSelection);

    return table;
}

QVBoxLayout* StructListView::initOptions()
{
    auto* layout = new QVBoxLayout();

    auto* add_button = new QPushButton(loadIcon(Icon::Plus), en::Structs.New(), this);
    add_button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(add_button, &QPushButton::clicked, this, &StructListView::newStruct);
    layout->addWidget(add_button);

    layout->addStretch();

    return layout;
}

void StructListView::newStruct()
{
    QString title = en::Structs.New();
    core::typing::UserInstance user;

    {
        auto lock = core::typing::gStructRegistry.write();

        std::unordered_set<std::string> titles;
        for (const auto& entry : lock().read().range())
            titles.insert(entry.element.title);

        std::string std_title = title.toStdString();
        size_t suffix = 0;
        while (titles.contains(std_title))
            std_title = std::format("{} ({})", title.toStdString(), ++suffix);
        title = QString::fromStdString(std_title);

        user = lock().add({
            .title = title.toStdString(),
            .fields = {}
        });
    }

    model_->addElement({
        .title = std::move(title),
        .user = user,
        .id = hexToString(user)
    });
}

StructEditView::StructEditView(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QHBoxLayout(this);

    layout->addLayout(initMainLayout(), 1);
    addSeparator(*layout);
    layout->addLayout(initOptions());
}

void StructEditView::loadStruct(core::typing::UserInstance user)
{
    user_ = user;

    {
        QSignalBlocker blockers[] = {
            QSignalBlocker(title_edit_),
            QSignalBlocker(model_),
        };

        auto lock = core::typing::gStructRegistry.read();

        const auto& struct_data = lock().get(user_);

        id_label_->setText(hexToString(user_));
        title_edit_->setText(QString::fromStdString(struct_data.title));

        std::vector<FieldTemplate> fields;
        for (const auto& field : struct_data.fields)
        {
            fields.push_back({
                .name = QString::fromStdString(field.first),
                .type = field.second,
                .repr = typeToString(core::typing::gEnumRegistry.read()(), lock(), field.second)
            });
        }
        model_->setElements(std::move(fields));
    }

    Q_EMIT title_edit_->textChanged(title_edit_->text());
    model_->externalReset();

    title_edit_->setFocus();

    syncDirtyState();
}

void StructEditView::setFieldType(size_t field_idx, core::typing::Type type)
{
    model_->at(field_idx).repr = typeToString(type);
    model_->at(field_idx).type = std::move(type);
}

bool StructEditView::unsavedChanges() const
{
    auto lock = core::typing::gStructRegistry.read();

    const auto& struct_data = lock().get(user_);

    if (struct_data.title != title_edit_->text())
        return true;

    const auto& fields = model_->getElements();
    if (fields.size() != struct_data.fields.size())
        return true;

    for (size_t i = 0; i < fields.size(); ++i)
    {
        if (fields[i].name != struct_data.fields[i].first)
            return true;

        if (auto type = fields[i].type.toType())
        {
            if (*type != struct_data.fields[i].second)
                return true;
        }
        else
            return true;
    }

    return false;
}

bool StructEditView::alertUnsavedChanges()
{
    if (!unsavedChanges())
        return true;

    auto reply = QMessageBox::warning(
        this,
        en::Dialog.UnsavedChanges(),
        en::Dialog.UnsavedChangesDecision(),
        { QMessageBox::Save, QMessageBox::Discard, QMessageBox::Cancel },
        QMessageBox::Cancel);

    if (reply == QMessageBox::Save)
        return applyChanges();
    else if (reply == QMessageBox::Discard)
    {
        cancelChanges();
        return true;
    }
    else
        return false;
}

QVBoxLayout* StructEditView::initMainLayout()
{
    auto* layout = new QVBoxLayout();

    auto* form = new QFormLayout();

    id_label_ = new QLineEdit(this);
    id_label_->setReadOnly(true);
    form->addRow(en::Structs.ID(), id_label_);

    title_edit_ = new QLineEdit(this);
    connect(title_edit_, &QLineEdit::editingFinished, this, &StructEditView::syncDirtyState);
    connect(title_edit_, &QLineEdit::editingFinished, this, &StructEditView::syncTitleStatus);
    form->addRow(en::Structs.Name(), title_edit_);

    layout->addLayout(form);

    layout->addWidget(initTable());

    return layout;
}

static constexpr size_t kFieldNameColumn = 1;
static constexpr size_t kTypeSelectorColumn = 2;

QTableView* StructEditView::initTable()
{
    fields_table_ = new QTableView(this);

    TableModel::ColumnList columns{
        std::make_unique<DragHandleColumn<FieldTemplate>>(),
        std::make_unique<LineEditColumn<FieldTemplate>>(
            [](size_t, const FieldTemplate& element, int role) -> QVariant {
                if (role == Qt::EditRole)
                    return element.name;
                else
                    return {};
            },
            [](size_t, FieldTemplate& element, const QVariant& value, int role) -> bool {

                if (role == Qt::EditRole)
                {
                    element.name = value.toString();
                    return true;
                }
                else
                    return false;
            }),
        std::make_unique<TypeSelectorColumn<FieldTemplate>>(
            [](size_t, const FieldTemplate& element) -> OptType {
                return element.type;
            },
            [](size_t, FieldTemplate& element, OptType type) -> bool {
                element.type = std::move(type);
                return true;
            },
            TypeSelector::Config{
                .filter = [this](const core::typing::Simplex& simplex) -> bool {
                    if (simplex.kind != core::typing::Kind::Struct)
                        return true;

                    return simplex.user != user_;
                }
            }),
        std::make_unique<DeleteButtonColumn<FieldTemplate>>()
    };

    model_ = new TableModel(std::move(columns), *fields_table_, { .reorderable = true }, this);
    connect(model_, &TableModel::rowsInserted, this, &StructEditView::syncDirtyState);
    connect(model_, &TableModel::rowsRemoved, this, &StructEditView::syncDirtyState);
    connect(model_, &TableModel::rowsMoved, this, &StructEditView::syncDirtyState);
    connect(model_, &TableModel::dataChanged, this, &StructEditView::syncDirtyState);
    connect(model_, &TableModel::dataChanged, this, &StructEditView::syncFieldStatuses);
    connect(model_, &TableModel::modelReset, this, &StructEditView::syncDirtyState);

    return fields_table_;
}

QVBoxLayout* StructEditView::initOptions()
{
    auto* layout = new QVBoxLayout();

    auto* back_button = new QPushButton(loadIcon(Icon::BackArrow), en::Dialog.Back(), this);
    back_button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(back_button, &QPushButton::clicked, this, &StructEditView::backRequested);
    layout->addWidget(back_button);

    addSeparator(*layout);

    apply_button_ = new QPushButton(loadIcon(Icon::Apply), en::Dialog.Apply(), this);
    apply_button_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(apply_button_, &QPushButton::clicked, this, &StructEditView::applyChanges);
    layout->addWidget(apply_button_);

    cancel_button_ = new QPushButton(loadIcon(Icon::Cancel), en::Dialog.Cancel(), this);
    cancel_button_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(cancel_button_, &QPushButton::clicked, this, &StructEditView::cancelChanges);
    layout->addWidget(cancel_button_);

    addSeparator(*layout);

    auto* new_element_button = new QPushButton(loadIcon(Icon::Plus), en::Structs.NewField(), this);
    new_element_button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(new_element_button, &QPushButton::clicked, model_, [this]() {
        std::unordered_set<QString> existing_names;

        for (const auto& field : model_->getElements())
            existing_names.insert(field.name);

        const QString base_name = en::Structs.NewField();
        QString new_name = base_name;
        size_t index = 0;
        while (existing_names.contains(new_name))
            new_name = QStringLiteral("%1 (%2)").arg(base_name, QString::number(++index));

        model_->addElement({ .name = new_name });
    });
    layout->addWidget(new_element_button);

    auto* delete_all_button = new QPushButton(loadIcon(Icon::DeleteAll), en::Structs.DeleteAllFields(), this);
    delete_all_button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    connect(delete_all_button, &QPushButton::clicked, model_, &TableModel::clearElements);
    layout->addWidget(delete_all_button);

    layout->addStretch();
    return layout;
}

void StructEditView::syncDirtyState()
{
    const bool enabled = unsavedChanges();

    apply_button_->setEnabled(enabled);
    cancel_button_->setEnabled(enabled);
}

void StructEditView::syncTitleStatus()
{
    QString error = titleError(core::typing::gStructRegistry.read()());
    setOutline(*title_edit_, error.isEmpty() ? Color::None : Color::Error);
    title_edit_->setToolTip(error);
}

void StructEditView::syncFieldStatuses()
{
    std::unordered_multimap<QString, size_t> lut;

    for (size_t i = 0; i < model_->elementCount(); ++i)
        lut.insert(std::make_pair(model_->at(i).name, i));

    for (auto it = lut.begin(); it != lut.end(); )
    {
        auto [first, last] = lut.equal_range(it->first);
        size_t count = 0;

        for (auto jt = first; jt != last; ++jt)
        {
            ++count;

            auto& edit = fieldNameEdit(jt->second);

            if (count <= 1)
            {
                setOutline(edit, Color::None);
                edit.setToolTip({});
            }

            if (count > 1)
            {
                setOutline(edit, Color::Error);
                edit.setToolTip(en::Structs.DuplicateField());
            }

            if (count == 2)
            {
                auto& edit = fieldNameEdit(first->second);
                setOutline(edit, Color::Error);
                edit.setToolTip(en::Structs.DuplicateField());
            }
        }

        it = last;
    }

    for (auto field_idx : recursiveFields(core::typing::gStructRegistry.read()()))
    {
        auto& type = typeSelector(field_idx);
        type.setOutline(Color::Error);
        type.setToolTip(en::Structs.RecursiveField());
    }
}

QLineEdit& StructEditView::fieldNameEdit(size_t row)
{
    auto* edit = qobject_cast<QLineEdit*>(fields_table_->indexWidget(model_->index(row, kFieldNameColumn)));

    Q_ASSERT(edit);
    return *edit;
}

TypeSelector& StructEditView::typeSelector(size_t row)
{
    auto* edit = qobject_cast<TypeSelector*>(fields_table_->indexWidget(model_->index(row, kTypeSelectorColumn)));

    Q_ASSERT(edit);
    return *edit;
}

bool StructEditView::applyChanges()
{
    QString error;

    {
        auto lock = core::typing::gStructRegistry.write();

        if (error.isEmpty())
            error = titleError(lock.immut());

        if (error.isEmpty())
            error = fieldError(lock.immut());

        if (error.isEmpty())
        {
            auto struct_data = lock().set(user_);
            struct_data->title = title_edit_->text().toStdString();

            struct_data->fields.clear();
            for (const auto& field : model_->getElements())
                struct_data->fields.push_back(std::make_pair(field.name.toStdString(), field.type.toType().value()));
        }
    }

    if (!error.isEmpty())
    {
        alerts::cannotApplyChanges(*this, error);
        return false;
    }

    syncDirtyState();
    title_edit_->setFocus();
    return true;
}

void StructEditView::cancelChanges()
{
    loadStruct(user_);
}

QString StructEditView::titleError(StructsReadView view) const
{
    QString title = title_edit_->text();
    std::string std_title = title.toStdString();

    for (const auto& entry : view.range())
    {
        if (entry.handle != user_ && entry.element.title == std_title)
            return en::Structs.NameAlreadyExists().arg(title_edit_->text());
    }

    if (reservedTypeName(title_edit_->text()))
        return en::Structs.ReservedName().arg(title_edit_->text());

    if (!validCharactersInTypeName(title_edit_->text()))
        return en::Structs.InvalidName().arg(title_edit_->text());

    return {};
}

QString StructEditView::fieldError(StructsReadView view) const
{
    std::unordered_set<QString> field_names;
    for (size_t i = 0; i < model_->elementCount(); ++i)
    {
        if (!field_names.insert(model_->at(i).name).second)
            return en::Structs.DuplicateFieldsExist();
    }

    for (const auto& field : model_->getElements())
    {
        if (!field.type.toType())
            return en::Structs.IncompleteField().arg(field.name);
    }

    if (!recursiveFields(view).empty())
        return en::Structs.RecursiveFieldsExist();

    return {};
}

std::vector<size_t> StructEditView::recursiveFields(StructsReadView view) const
{
    std::vector<size_t> recursive_fields;

    for (size_t i = 0; i < model_->elementCount(); ++i)
    {
        if (auto type = model_->at(i).type.toType())
        {
            auto simplex = type->simplex();
            if (simplex.kind == core::typing::Kind::Struct)
            {
                if (simplex.user == user_
                    || view.get(simplex.user).recursive(view, user_))
                {
                    recursive_fields.push_back(i);
                }
            }
        }
    }

    return recursive_fields;
}

EditStructsDialog::EditStructsDialog(QWidget* parent)
    : ModalDialog(en::Structs.Edit(), QSize(720, 405), parent)
{
    initStack();

    connect(list_view_, &StructListView::editRequested, this, &EditStructsDialog::showEditView);
    connect(list_view_, &StructListView::deleteRequested, this, &EditStructsDialog::deleteStruct);
    connect(edit_view_, &StructEditView::backRequested, this, &EditStructsDialog::showListView);
}

void EditStructsDialog::closeEvent(QCloseEvent* event)
{
    if (checkForUnsavedChanges())
        ModalDialog::closeEvent(event);
    else
        event->ignore();
}

void EditStructsDialog::initStack()
{
    auto* layout = new QVBoxLayout(this);

    stack_ = new QStackedWidget(this);

    list_view_ = new StructListView(stack_);
    stack_->addWidget(list_view_);

    edit_view_ = new StructEditView(stack_);
    stack_->addWidget(edit_view_);

    layout->addWidget(stack_);

    showListView();
}

void EditStructsDialog::showListView()
{
    if (checkForUnsavedChanges())
    {
        list_view_->loadStructs();
        stack_->setCurrentWidget(list_view_);
    }
}

void EditStructsDialog::showEditView(core::typing::UserInstance user)
{
    edit_view_->loadStruct(user);
    stack_->setCurrentWidget(edit_view_);
}

void EditStructsDialog::deleteStruct(core::typing::UserInstance user)
{
    core::typing::gStructRegistry.write()().remove(user);
}

bool EditStructsDialog::checkForUnsavedChanges()
{
    if (stack_->currentWidget() == edit_view_)
        return edit_view_->alertUnsavedChanges();

    return true;
}

} // crucible::gui

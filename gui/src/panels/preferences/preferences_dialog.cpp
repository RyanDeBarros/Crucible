#include <crucible/gui/panels/preferences/preferences_dialog.hpp>

#include <crucible/gui/panels/preferences/preferences.hpp>

#include <crucible/gui/panels/preferences/tabs/general_preferences.hpp>
#include <crucible/gui/panels/preferences/tabs/logging_preferences.hpp>

#include <QDialogButtonBox>
#include <QEvent>
#include <QKeyEvent>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSettings>
#include <QTabWidget>
#include <QWidget>

#include <generated/strings.h>

namespace crucible::gui
{

PreferencesDialog::PreferencesDialog(QWidget* parent)
    : ModalDialog(en::Preferences.Title(), QSize(1440, 810), parent)
{
    setWindowModified(false);

    auto* layout = new QVBoxLayout(this);

    tabs_ = new QTabWidget(this);
    layout->addWidget(tabs_);

    buttons_ = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Reset,
        this);
    layout->addWidget(buttons_);

    connect(buttons_, &QDialogButtonBox::accepted, this, [this]() {
        saveSettings();
        accept();
    });

    connect(
        buttons_->button(QDialogButtonBox::Reset),
        &QPushButton::clicked,
        this,
        &PreferencesDialog::resetToDefaults);

    connect(buttons_, &QDialogButtonBox::rejected, this, &QDialog::reject);

    general_tab_ = new GeneralPreferences(tabs_);
    connect(general_tab_, &GeneralPreferences::modified, this, &PreferencesDialog::modified);
    tabs_->addTab(general_tab_, en::Preferences.General());

    logging_tab_ = new LoggingPreferences(tabs_);
    connect(logging_tab_, &LoggingPreferences::modified, this, &PreferencesDialog::modified);
    tabs_->addTab(logging_tab_, en::Preferences.Logging());
}

void PreferencesDialog::modified()
{
    setWindowModified(true);
}

void PreferencesDialog::saveSettings()
{
    auto settings = PREFS.getSettings();

    general_tab_->save(settings);
    logging_tab_->save(settings);

    settings.sync();
    setWindowModified(false);
}

void PreferencesDialog::resetToDefaults()
{
    general_tab_->resetToDefaults();
    logging_tab_->resetToDefaults();
}

} // crucible::gui

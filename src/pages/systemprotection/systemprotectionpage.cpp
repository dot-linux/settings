// SPDX-FileCopyrightText: 2026 Dot contributors
// SPDX-License-Identifier: BSD-3-Clause

#include <memory>
#include <string>

#include "base/i18n.h"
#include "base/process.h"
#include "ui/application.h"
#include "ui/switch.h"
#include "widgets/card.h"
#include "widgets/listrow.h"
#include "widgets/sections.h"
#include "window/page.h"
#include "window/pagelist.h"
#include "window/settingswindow.h"

using namespace dot;
using namespace dot::ui;
using dot::i18n::tr;

namespace settings {

namespace {

// The read-only system of ADR 0002: shows whether /usr and /boot are locked and opens or
// closes them through dot-readonly. Opening asks an administrator to authenticate (polkit).
class SystemProtectionPage : public Page
{
public:
    explicit SystemProtectionPage(SettingsWindow& window)
        : Page(window, tr("System Protection"))
    {
        Section* section = content()->addChild<Section>();
        Card* card = section->addChild<Card>(Card::Style::List);
        m_status = card->addChild<InfoRow>(tr("System"), tr("Checking…"));
        m_status->setName("protection:status");
        ListRow* row = card->addChild<ListRow>(tr("Allow changes to the system"));
        row->setName("protection:unlock");
        m_switch = row->addContent<Switch>();
        setTrailingSwitchPadding(m_switch);
        m_switch->onToggled = [this](bool allow) { change(allow); };
        section->addChild<Footnote>(
                tr("The system itself is read-only. Allow changes to install or modify it by hand, then lock it "
                   "again. Updates replace changes made to the system; your files, your applications and your "
                   "settings are kept."))
                ->setName("protection:footnote");
        refresh();
    }

private:
    // dot-readonly status exits 0 when the system is locked and 1 when it is open.
    void refresh()
    {
        m_checker = std::make_unique<base::Process>(&Application::instance()->loop());
        m_checker->onFinished = [this](int code, bool crashed) {
            const bool available = !crashed && (code == 0 || code == 1);
            m_status->setValue(!available ? tr("Not available") : code == 0 ? tr("Locked") : tr("Open to changes"));
            m_switch->setEnabled(available);
            m_switch->setChecked(available && code == 1);
        };
        if (!m_checker->start("dot-readonly", {"status"})) {
            m_status->setValue(tr("Not available"));
            m_switch->setEnabled(false);
        }
    }

    void change(bool allow)
    {
        m_changer = std::make_unique<base::Process>(&Application::instance()->loop());
        // Whatever happens, show what the system reports: the user may have dismissed the password dialog.
        m_changer->onFinished = [this](int, bool) { refresh(); };
        if (!m_changer->start("pkexec", {"/usr/bin/dot-readonly", allow ? "disable" : "enable"}))
            refresh();
    }

    InfoRow* m_status = nullptr;
    Switch* m_switch = nullptr;
    std::unique_ptr<base::Process> m_checker;
    std::unique_ptr<base::Process> m_changer;
};

} // namespace

static const PageRegistration registration("systemprotection", [](SettingsWindow& window) -> std::unique_ptr<Page> {
    return std::make_unique<SystemProtectionPage>(window);
});

} // namespace settings

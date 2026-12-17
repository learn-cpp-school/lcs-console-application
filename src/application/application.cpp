/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include "../../inc/application/application.h"
#include "../../inc/menu/menus.h"
#include "../../inc/utils/ui_control.h"

#include "event/event_factory.h"
#include "toolchain/toolchain_factory.h"
#include "settings/settings_factory.h"

namespace Lcs::ConsoleApplication::Application
{
    Application::Application()
    {
        auto settings = Core::Settings::SettingsFactory::GetInstance();

        m_renderer = ApplicationRenderer(settings->GetValue<uint16_t>(Core::Settings::SettingId::Width), HorMargin, SelectorMargin, CheckBoxMargin, settings->GetValue<uint16_t>(Core::Settings::SettingId::LinesPerPage), MenuItemMaxLines, Border, Header, Footer, TextError, Text, TextInfo, ActiveOption, InactiveOption, Code);
    }

    Application::~Application()
    {
    }

    void Application::Run()
    {
        m_menus.push_back(std::make_shared<Menu::MainMenu>(*this));

        // If no toolchain at first execution, redirect to toolchain menu
        if ((Core::Toolchain::ToolchainFactory::GetToolchains().size() == 0))
        {
            std::vector<std::string> ancestors{};
            m_menus.push_back(std::make_shared<Menu::ToolchainMenu>(*this, ancestors));
        }

        auto menu = GetCurrentMenu();
        m_renderer.RenderMenu(menu, menu->IsMainMenu(), menu->HasOptionsMenu(), menu->HasCopy());

        while (HasMenu())
        {
            auto event = Core::Event::EventFactory::PopEvent(200U);

            if (std::holds_alternative<Core::Event::EventInput>(event))
            {
                HandleEventInput(std::get<Core::Event::EventInput>(event));
            }
            else if (std::holds_alternative<Core::Event::EventJob>(event))
            {
                HandleEventJob(std::get<Core::Event::EventJob>(event));
            }
            else if (std::holds_alternative<Core::Event::EventGeneric>(event))
            {
                HandleEventGeneric(std::get<Core::Event::EventGeneric>(event));
            }
            else
            {
                // No event arrived before the timeout.
            }

            if (HasMenu())
            {
                menu = GetCurrentMenu();
                m_renderer.RenderMenu(menu, menu->IsMainMenu(), menu->HasOptionsMenu(), menu->HasCopy());
            }
        }
    }

    void Application::HandleNextMenus(std::vector<std::shared_ptr<Menu::IMenu>> nextMenus, Menu::ConfirmOptionStatus status)
    {
        if (status == Menu::ConfirmOptionStatus::ReplaceMenu)
        {
            for (auto i = 0U; i < nextMenus.size(); ++i)
            {
                m_menus.pop_back();
            }
        }
        else if (status == Menu::ConfirmOptionStatus::ReleaseMenu)
        {
            m_menus.pop_back();
        }
        else
        {
            // Do nothing
        }

        for (auto nextMenu : nextMenus)
        {
            if (nextMenu != nullptr)
            {
                m_menus.push_back(nextMenu);
            }
        }
    }

    void Application::HandleEventInput(Core::Event::EventInput event)
    {
        auto status = Menu::ConfirmOptionStatus::KeepMenu;
        auto menu = GetCurrentMenu();

        switch (event.key)
        {
        case Core::Abstraction::KeyInput::Up:
            if (menu->OnUp())
            {
                m_renderer.ResetInternalStates();
            }
            break;
        case Core::Abstraction::KeyInput::Down:
            if (menu->OnDown())
            {
                m_renderer.ResetInternalStates();
            }
            break;
        case Core::Abstraction::KeyInput::Left:
            if (menu->OnLeft())
            {
                m_renderer.ResetInternalStates();
                m_renderer.UpdateWidth(Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::Width));
                m_renderer.UpdateLinesPerPage(Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::LinesPerPage));
            }
            break;
        case Core::Abstraction::KeyInput::Right:
            if (menu->OnRight())
            {
                m_renderer.ResetInternalStates();
                m_renderer.UpdateWidth(Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::Width));
                m_renderer.UpdateLinesPerPage(Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::LinesPerPage));
            }
            break;
        case Core::Abstraction::KeyInput::Enter:
        {
            auto nextMenus = menu->ConfirmOption(&status);

            HandleNextMenus(nextMenus, status);

            auto currentMenu = GetCurrentMenu();

            if (currentMenu != nullptr)
            {
                GetCurrentMenu()->Focus();
            }
            m_renderer.ResetInternalStates();
            break;
        }
        case Core::Abstraction::KeyInput::Quit:
        case Core::Abstraction::KeyInput::Escape:
            if (menu->OnBack())
            {
                m_menus.pop_back();

                auto currentMenu = GetCurrentMenu();

                if (currentMenu != nullptr)
                {
                    GetCurrentMenu()->Focus();
                }
                m_renderer.ResetInternalStates();
            }
            break;
        case Core::Abstraction::KeyInput::Options:
            auto nextMenu = menu->OnOptions();
            if (nextMenu != nullptr)
            {
                m_menus.push_back(nextMenu);
                m_renderer.ResetInternalStates();
            }
            break;
        }
    }

    void Application::HandleEventJob(Core::Event::EventJob event)
    {
        auto jobMenu = reinterpret_cast<Menu::IMenu *>(event.user);

        for (auto menu : m_menus)
        {
            if (menu.get() == jobMenu)
            {
                jobMenu->ConfirmJob(event.status, event.identifier);
                break;
            }
        }
    }

    void Application::HandleEventGeneric(Core::Event::EventGeneric event)
    {
        const auto appEvent = static_cast<ApplicationEvent>(event.value);

        if (appEvent == ApplicationEvent::NextMenu)
        {
            auto menu = GetCurrentMenu();

            if (menu != nullptr)
            {
                auto status = Menu::ConfirmOptionStatus::KeepMenu;
                auto nextMenus = menu->OnNextMenu(&status);

                HandleNextMenus(nextMenus, status);
                m_renderer.ResetInternalStates();
            }
        }
    }
}

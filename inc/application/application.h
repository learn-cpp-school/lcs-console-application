/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef APPLICATION_H
#define APPLICATION_H

#include "application_renderer.h"
#include "../menu/i_menu.h"
#include "../utils/ui_control.h"

#include "event/event.h"
#include "utils/mixed_string.h"
#include "version.h"

#include <memory>
#include <string>
#include <vector>

#define APPLICATION_VERSION_MAJOR 1U
#define APPLICATION_VERSION_MINOR 0U
#define APPLICATION_VERSION_PATCH 1U

namespace Lcs::ConsoleApplication::Application
{
    /**
     * @brief List of application events.
     */
    enum class ApplicationEvent
    {
        NextMenu, ///< Trigger next menu.
    };

    /**
     * @brief Application module class, responsible for handling menus and user interactions.
     */
    class Application
    {
    public:
        Application();
        ~Application();
        void Run();

        static Core::Version GetVersion()
        {
            return Core::Version{APPLICATION_VERSION_MAJOR, APPLICATION_VERSION_MINOR, APPLICATION_VERSION_PATCH};
        }

        static std::size_t GetMinWidth()
        {
            return MinWidth;
        }

        static std::size_t GetMaxWidth()
        {
            return MaxWidth;
        }

        static std::size_t GetMinLinesPerPage()
        {
            return MinLinesPerPage;
        }

        static std::size_t GetMaxLinesPerPage()
        {
            return MaxLinesPerPage;
        }

        static const std::string_view GetTitle()
        {
            return Title;
        }

        const std::vector<std::shared_ptr<Menu::IMenu>> &GetMenus() const &
        {
            return m_menus;
        }

    private:
        void HandleNextMenus(std::vector<std::shared_ptr<Menu::IMenu>> nextMenus, Menu::ConfirmOptionStatus status);
        void HandleEventInput(Core::Event::EventInput event);
        void HandleEventJob(Core::Event::EventJob event);
        void HandleEventGeneric(Core::Event::EventGeneric event);

        std::shared_ptr<Menu::IMenu> GetCurrentMenu()
        {
            if (m_menus.size() > 0U)
            {
                return m_menus[m_menus.size() - 1U];
            }
            else
            {
                return nullptr;
            }
        }

        bool HasMenu()
        {
            return (m_menus.size() > 0U);
        }

        static inline constexpr std::size_t MinWidth = 80U;
        static inline constexpr std::size_t MaxWidth = 150U;
        static inline constexpr std::size_t MinLinesPerPage = 5U;
        static inline constexpr std::size_t MaxLinesPerPage = 20U;
        static inline constexpr std::size_t HorMargin = 3U;
        static inline constexpr std::size_t SelectorMargin = 2U;
        static inline constexpr std::size_t CheckBoxMargin = 4U;
        static inline constexpr std::size_t MenuItemMaxLines = 14U;
        static inline const std::string Title{"LEARN C++ SCHOOL"};

        static inline const Utils::UiControl Border{Utils::LightGrey};
        static inline const Utils::UiControl Header{Utils::Magenta};
        static inline const Utils::UiControl Footer{Utils::Magenta};
        static inline const Utils::UiControl TextError{Utils::Red};
        static inline const Utils::UiControl Text{Utils::LightGreen};
        static inline const Utils::UiControl TextInfo{Utils::LightBlue};
        static inline const Utils::UiControl ActiveOption{Utils::LightYellow};
        static inline const Utils::UiControl InactiveOption{Utils::LightGreen};
        static inline const Utils::UiControl Code{Utils::LightBlue};

        ApplicationRenderer m_renderer;                      ///< Application renderer.
        std::vector<std::shared_ptr<Menu::IMenu>> m_menus{}; ///< List of menus held by the application.
    };
}

#endif
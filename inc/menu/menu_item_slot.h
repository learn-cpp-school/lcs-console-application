/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef MENU_ITEM_SLOT_H
#define MENU_ITEM_SLOT_H

#include "menu_option.h"

#include "event/job.h"
#include "package/metadata_entry.h"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace Lcs::ConsoleApplication::Menu
{
    /**
     * @brief List of the menu item slots.
     */
    enum class MenuItemSlotId
    {
        LeftSlot = 0, ///< Left menu item slot.
        MiddleSlot,   ///< Middle menu item slot.
        RightSlot,    ///< Right menu item slot.
        Count         ///< Slots count.
    };

    class IMenu;

    /**
     * @brief Menu item slot holding a text.
     */
    struct MenuItemSlotText
    {
        std::string text{""};   ///< Text to be rendered.
        int page{};             ///< Current page to render.
        bool oneLineFit{false}; ///< Whether the text must hold on one line (if too long it is truncated), or can be rendered on multiple lines/pages.

        friend bool operator==(const MenuItemSlotText &lhs, const MenuItemSlotText &rhs)
        {
            return (lhs.text == rhs.text);
        }

        friend bool operator!=(const MenuItemSlotText &lhs, const MenuItemSlotText &rhs)
        {
            return !(lhs == rhs);
        }
    };

    /**
     * @brief Menu item slot holding an option.
     */
    struct MenuItemSlotOption
    {
        MenuOption option{};    ///< Option ID.
        std::string text{""};   ///< Text to be rendered.
        bool oneLineFit{false}; ///< Whether the text must hold on one line (if too long it is truncated), or can be rendered on multiple lines/pages.

        friend bool operator==(const MenuItemSlotOption &lhs, const MenuItemSlotOption &rhs)
        {
            return (lhs.option == rhs.option) && (lhs.text == rhs.text);
        }

        friend bool operator!=(const MenuItemSlotOption &lhs, const MenuItemSlotOption &rhs)
        {
            return !(lhs == rhs);
        }
    };

    /**
     * @brief Menu item slot holding a checkbox.
     */
    struct MenuItemSlotCheckBox
    {
        bool checked{false};  ///< Current checkbox state.
        std::string text{""}; ///< Text to be rendered.

        friend bool operator==(const MenuItemSlotCheckBox &lhs, const MenuItemSlotCheckBox &rhs)
        {
            return (lhs.text == rhs.text);
        }

        friend bool operator!=(const MenuItemSlotCheckBox &lhs, const MenuItemSlotCheckBox &rhs)
        {
            return !(lhs == rhs);
        }
    };

    /**
     * @brief Menu item slot holding an option checkbox.
     */
    struct MenuItemSlotOptionCheckBox
    {
        MenuOption option{};  ///< Option ID.
        bool checked{false};  ///< Current checkbox state.
        std::string text{""}; ///< Text to be rendered.

        friend bool operator==(const MenuItemSlotOptionCheckBox &lhs, const MenuItemSlotOptionCheckBox &rhs)
        {
            return (lhs.option == rhs.option) && (lhs.text == rhs.text);
        }

        friend bool operator!=(const MenuItemSlotOptionCheckBox &lhs, const MenuItemSlotOptionCheckBox &rhs)
        {
            return !(lhs == rhs);
        }
    };

    /**
     * @brief Menu item slot holding a completion.
     */
    struct MenuItemSlotCompletion
    {
        Core::Package::State completion{Core::Package::State::NotCompleted}; ///< Completion state.

        friend bool operator==(const MenuItemSlotCompletion &, const MenuItemSlotCompletion &)
        {
            return true;
        }

        friend bool operator!=(const MenuItemSlotCompletion &lhs, const MenuItemSlotCompletion &rhs)
        {
            return !(lhs == rhs);
        }
    };

    /**
     * @brief Menu item slot holding an input.
     */
    struct MenuItemSlotInput
    {
        std::string *input{};                    ///< Pointer to where to store the user input.
        std::shared_ptr<Core::Event::Job> job{}; ///< Job to trigger after getting the input.

        MenuItemSlotInput() = default;
        MenuItemSlotInput(std::string *inputValue, Core::Event::Job jobValue)
            : input(inputValue), job(std::make_shared<Core::Event::Job>(std::move(jobValue)))
        {
        }

        friend bool operator==(const MenuItemSlotInput &lhs, const MenuItemSlotInput &rhs)
        {
            return (lhs.input == rhs.input) && ((!lhs.job && !rhs.job) || (lhs.job && rhs.job && (*lhs.job == *rhs.job)));
        }

        friend bool operator!=(const MenuItemSlotInput &lhs, const MenuItemSlotInput &rhs)
        {
            return !(lhs == rhs);
        }
    };

    using MenuItemSlotContent = std::variant<std::monostate, MenuItemSlotText, MenuItemSlotOption, MenuItemSlotCheckBox, MenuItemSlotOptionCheckBox, MenuItemSlotInput, MenuItemSlotCompletion>;

    /**
     * @brief Represents a menu item slot.
     */
    class MenuItemSlot
    {
    public:
        static constexpr std::size_t MaxLength = static_cast<std::size_t>(-1);

        MenuItemSlot() : m_content(), m_maxLength(0)
        {
        }

        MenuItemSlot(MenuItemSlotContent &&content, std::size_t maxLength = MaxLength) : m_content(std::move(content)), m_maxLength(maxLength)
        {
        }

        std::size_t GetMaxLength() const
        {
            return m_maxLength;
        }

        MenuItemSlotContent &GetContent() &
        {
            return m_content;
        }

        const MenuItemSlotContent &GetContent() const &
        {
            return m_content;
        }

        friend bool operator==(const MenuItemSlot &lhs, const MenuItemSlot &rhs)
        {
            return (lhs.m_content == rhs.m_content);
        }

        friend bool operator!=(const MenuItemSlot &lhs, const MenuItemSlot &rhs)
        {
            return !(lhs == rhs);
        }

    private:
        MenuItemSlotContent m_content{};    ///< Content of the menu item slot.
        std::size_t m_maxLength{MaxLength}; ///< Max length on a line. If content exceeds, text will be rendered multi-line.
    };
}

#endif
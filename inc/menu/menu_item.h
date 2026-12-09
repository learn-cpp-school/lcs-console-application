/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef MENU_ITEM_H
#define MENU_ITEM_H

#include "menu_item_slot.h"
#include "menu_option.h"
#include "../utils/ui_control.h"

#include <array>
#include <string>

namespace Lcs::ConsoleApplication::Menu
{
    using MenuItemsSlots = std::array<MenuItemSlot, static_cast<std::size_t>(MenuItemSlotId::Count)>;

    /**
     * @brief List of types of menu item.
     */
    enum class MenuItemType
    {
        Header = 0, ///< Menu item is an header.
        Footer,     ///< Menu item is a footer.
        Text,       ///< Menu item is a text.
        TextError,  ///< Menu item is an error text.
        TextInfo,   ///< Menu item is an information text.
        Setting,    ///< Menu item is a setting.
        Blank,      ///< Menu item is a blank space.
        Border,     ///< Menu item is a border line.
    };

    /**
     * @brief Represents a menu item.
     */
    struct MenuItem
    {
        MenuItemType type{MenuItemType::Text}; ///< Type of the menu item.
        std::vector<MenuItemsSlots> slots{};   ///< List of slots of the menu item.

        inline bool HasOption() const
        {
            for (auto &slot : slots)
            {
                for (auto &subSlot : slot)
                {
                    auto &content = subSlot.GetContent();

                    if (std::holds_alternative<MenuItemSlotOption>(content) || std::holds_alternative<MenuItemSlotOptionCheckBox>(content))
                    {
                        return true;
                    }
                }
            }

            return false;
        }

        inline bool IsOption(std::size_t index) const
        {
            if (index >= slots.size())
            {
                return NoOption;
            }

            for (auto &slot : slots[index])
            {
                auto &content = slot.GetContent();

                if (std::holds_alternative<MenuItemSlotOption>(content) || std::holds_alternative<MenuItemSlotOptionCheckBox>(content))
                {
                    return true;
                }
            }

            return false;
        }

        MenuOption GetOption(std::size_t index) const
        {
            if (index >= slots.size())
            {
                return NoOption;
            }

            for (auto &subSlot : slots[index])
            {
                auto &content = subSlot.GetContent();

                if (std::holds_alternative<MenuItemSlotOption>(content))
                {
                    return std::get<MenuItemSlotOption>(content).option;
                }
                if (std::holds_alternative<MenuItemSlotOptionCheckBox>(content))
                {
                    return std::get<MenuItemSlotOptionCheckBox>(content).option;
                }
            }

            return NoOption;
        }

        inline bool HasInput() const
        {
            for (auto &slot : slots)
            {
                for (auto &subSlot : slot)
                {
                    if (std::holds_alternative<MenuItemSlotInput>(subSlot.GetContent()))
                    {
                        return true;
                    }
                }
            }

            return false;
        }

        inline bool IsInput(std::size_t index) const
        {
            if (index >= slots.size())
            {
                return false;
            }

            for (auto &subSlot : slots[index])
            {
                if (std::holds_alternative<MenuItemSlotInput>(subSlot.GetContent()))
                {
                    return true;
                }
            }

            return false;
        }

        Core::Event::Job GetInput(std::size_t index, std::string **input)
        {
            if (index >= slots.size())
            {
                return Core::Event::Job::Invalid();
            }

            for (auto &subSlot : slots[index])
            {
                auto &content = subSlot.GetContent();

                if (std::holds_alternative<MenuItemSlotInput>(content))
                {
                    auto &inputContent = std::get<MenuItemSlotInput>(content);

                    *input = inputContent.input;
                    if (!inputContent.job || !inputContent.job->IsValid())
                    {
                        return Core::Event::Job::Invalid();
                    }

                    auto job = std::move(*inputContent.job);
                    inputContent.job->valid = false;
                    return job;
                }
            }

            return Core::Event::Job::Invalid();
        }

        friend bool operator==(const MenuItem &lhs, const MenuItem &rhs)
        {
            return (lhs.type == rhs.type) && (lhs.slots.size() == rhs.slots.size());
        }

        friend bool operator!=(const MenuItem &lhs, const MenuItem &rhs)
        {
            return !(lhs == rhs);
        }
    };
}

#endif
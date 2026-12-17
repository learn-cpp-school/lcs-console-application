/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef I_MENU_H
#define I_MENU_H

#include "menu_item.h"

#include "event/event.h"

#include <memory>
#include <queue>
#include <string>
#include <vector>

namespace Lcs::ConsoleApplication::Menu
{
    /**
     * @brief List the status for the menus.
     */
    enum class MenuStatus
    {
        None,       ///< Menu status default.
        NextMenu,   ///< Status indicates next menu.
        UpdateMenu, ///< Status indicates menu update.
    };

    /**
     * @brief List the status for the menus.
     */
    enum class ConfirmOptionStatus
    {
        KeepMenu,    ///< Status indicates to keep current menu.
        ReplaceMenu, ///< Status indicates to replace menu.
        ReleaseMenu, ///< Status indicates to release current menu.
    };

    /**
     * @brief Interface for the different menus of the application interface.
     */
    class IMenu
    {
    public:
        virtual ~IMenu() = default;

        /**
         * @brief Get menu title.
         *
         * @return Menu title.
         */
        virtual std::string GetTitle() const = 0;

        /**
         * @brief Build menu.
         */
        virtual void Build() = 0;

        /**
         * @brief Confirm current option selected.
         *
         * @param status To store a confirm option status.
         *
         * @return An optional list of menus, to be interpreted in context with confirm option status.
         */
        virtual std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status = nullptr) = 0;

        virtual void ConfirmJob(Core::Event::JobStatus, Core::Event::JobIdentifier)
        {
        }

        virtual void Focus()
        {
        }

        virtual bool OnLeft()
        {
            OnPrevPage();
            return false; // No refresh
        }

        virtual bool OnRight()
        {
            OnNextPage();
            return false; // No refresh
        }

        virtual bool OnUp()
        {
            OnPrevOption();
            return false; // No refresh
        }

        virtual bool OnDown()
        {
            OnNextOption();
            return false; // No refresh
        }

        virtual bool OnBack()
        {
            return true; // Pop and refresh
        }

        virtual std::shared_ptr<IMenu> OnOptions()
        {
            return {}; // Stay on same menu
        }

        virtual bool IsMainMenu() const
        {
            return false;
        }

        virtual bool HasOptionsMenu() const
        {
            return false;
        }

        virtual bool HasCopy() const
        {
            return false;
        }

        virtual std::vector<std::shared_ptr<IMenu>> OnNextMenu(ConfirmOptionStatus *)
        {
            return {};
        }

        void OnNextOption()
        {
            if (m_option == NoOption)
            {
                return;
            }

            for (auto i = 0U; i < (m_items.size() + 1U); ++i)
            {
                if (m_items[m_option].HasOption())
                {
                    const auto subItemsCount = m_items[m_option].slots.size();

                    if (m_subOption == NoOption)
                    {
                        m_subOption = 0U;

                        if (m_items[m_option].IsOption(0U))
                        {
                            // If first sub-item is an option, quits directly, otherwise allow to find next option in sub-items
                            return;
                        }
                    }

                    for (auto j = m_subOption + 1U; j < subItemsCount; ++j)
                    {
                        if (m_items[m_option].IsOption(j))
                        {
                            m_subOption = j;
                            return;
                        }
                    }

                    // If no next option found in sub items, search for next option in next item
                    m_subOption = NoOption;
                }

                m_option = (m_option + 1) % m_items.size();
            }
        }

        void OnPrevOption()
        {
            if (m_option == NoOption)
            {
                return;
            }

            for (auto i = 0U; i < (m_items.size() + 1U); ++i)
            {
                if (m_items[m_option].HasOption())
                {
                    const auto subItemsCount = m_items[m_option].slots.size();

                    if (m_subOption == NoOption)
                    {
                        m_subOption = subItemsCount - 1U;

                        if (m_items[m_option].IsOption(subItemsCount - 1U))
                        {
                            // If last sub-item is an option, quits directly, otherwise allow to find prev option in sub-items
                            return;
                        }
                    }

                    for (auto j = m_subOption; j > 0U; --j)
                    {
                        if (m_items[m_option].IsOption(j - 1U))
                        {
                            m_subOption = j - 1U;
                            return;
                        }
                    }

                    // If no prev option found in sub items, search for prev option in prev item
                    m_subOption = NoOption;
                }

                m_option = (m_option + m_items.size() - 1) % m_items.size();
            }
        }

        void OnNextPage()
        {
            m_page++;
        }

        void OnPrevPage()
        {
            m_page--;
        }

        MenuOption GetOption() const
        {
            if ((m_items.size() == 0U) || (m_option == NoOption) || (m_subOption == NoOption))
            {
                return NoOption;
            }

            return m_items[m_option].GetOption(m_subOption);
        }

        std::vector<MenuItem> &GetItems() &
        {
            return m_items;
        }

        int GetPage() const
        {
            return m_page;
        }

    protected:
        void SetItems(std::vector<MenuItem> &items)
        {
            bool newOptions = false;

            if (m_items.size() != items.size())
            {
                newOptions = true;
            }
            else
            {
                for (auto i = 0U; i < items.size(); ++i)
                {
                    if (items[i].type != m_items[i].type)
                    {
                        newOptions = true;
                        break;
                    }
                    else if (m_items[i].slots.size() != items[i].slots.size())
                    {
                        newOptions = true;
                        break;
                    }
                    else
                    {
                        for (auto j = 0U; j < items[i].slots.size(); ++j)
                        {
                            if ((items[i].IsOption(j)) || ((m_items[i].IsOption(j))))
                            {
                                if (items[i].slots[j] != m_items[i].slots[j])
                                {
                                    newOptions = true;
                                    break;
                                }
                                else
                                {
                                    // Options are the same
                                }
                            }
                            else
                            {
                                // If both items are texts, ignore them
                            }
                        }
                    }
                }
            }

            m_items = std::move(items);

            if (newOptions)
            {
                bool noOption = true;

                for (auto i = 0U; i < m_items.size(); ++i)
                {
                    const auto &item = m_items[i];

                    if (item.HasOption())
                    {
                        m_option = i;
                        m_subOption = 0U;
                        noOption = false;
                        break;
                    }
                }

                if (noOption)
                {
                    ResetOptionIndexes();
                }
            }
        }

        void ResetOptionIndexes()
        {
            m_option = NoOption;
            m_subOption = NoOption;
        }

    private:
        MenuOption m_option{NoOption};    ///< Current option.
        MenuOption m_subOption{NoOption}; ///< Current sub-option.
        int m_page{0U};                   ///< Current page.
        std::vector<MenuItem> m_items{};  ///< List of items held.
    };
}

#endif
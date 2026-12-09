/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef APPLICATION_RENDERER_H
#define APPLICATION_RENDERER_H

#include "../menu/i_menu.h"
#include "../menu/menu_item.h"
#include "../utils/ui_control.h"

#include "utils/mixed_string.h"

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

namespace Lcs::ConsoleApplication::Application
{
    /**
     * @brief List of border types.
     */
    enum class BorderType
    {
        NoBorder = 0, ///< No border.
        HorBorder,    ///< Only border at left and right, not top and bottom.
        FullBorder,   ///< Borders all around.
        TopBorder,    ///< Borders at left, right and top, not bottom.
        BottomBorder, ///< Borders at left, right and bottom, not top.
    };

    /**
     * @brief Class responsible of rendering the application.
     */
    class ApplicationRenderer
    {
    public:
        ApplicationRenderer();
        ApplicationRenderer(std::size_t width, std::size_t horMargin, std::size_t selectorMargin, std::size_t checkBoxMargin, std::size_t maxLinesPerPage, std::size_t menuItemMaxLines, Utils::UiControl borderColor, Utils::UiControl headerColor, Utils::UiControl footerColor, Utils::UiControl textErrorColor, Utils::UiControl textColor, Utils::UiControl textInfoColor, Utils::UiControl activeOptionColor, Utils::UiControl inactiveOptionColor, Utils::UiControl codeColor);

        ApplicationRenderer &operator=(const ApplicationRenderer &other)
        {
            m_width = other.m_width;
            m_configuredWidth = other.m_configuredWidth;
            m_horMargin = other.m_horMargin;
            m_selectorMargin = other.m_selectorMargin;
            m_checkBoxMargin = other.m_checkBoxMargin;
            m_maxLinesPerPage = other.m_maxLinesPerPage;
            m_contentWidth = other.m_contentWidth;
            m_menuItemMaxLines = other.m_menuItemMaxLines;
            m_borderColor = other.m_borderColor;
            m_headerColor = other.m_headerColor;
            m_footerColor = other.m_footerColor;
            m_textErrorColor = other.m_textErrorColor;
            m_textColor = other.m_textColor;
            m_textInfoColor = other.m_textInfoColor;
            m_activeOptionColor = other.m_activeOptionColor;
            m_inactiveOptionColor = other.m_inactiveOptionColor;
            m_codeColor = other.m_codeColor;

            return *this;
        }

        void RenderMenu(std::shared_ptr<Menu::IMenu> menu, bool onMainMenu, bool hasOptionsMenu, bool hasCopy);
        void ResetInternalStates();

        void UpdateWidth(std::size_t width)
        {
            m_configuredWidth = width;
            m_width = width;
            m_contentWidth = (width > (2U * m_horMargin)) ? (width - (2U * m_horMargin)) : 0U;
        }

        void UpdateLinesPerPage(std::size_t linesPerPage)
        {
            m_maxLinesPerPage = linesPerPage;
        }

    private:
        /**
         * @brief List of angle borders.
         */
        enum class AngleBorder
        {
            TopLeft = 0, ///< Top left angle.
            TopRight,    ///< Top right angle.
            BottomLeft,  ///< Bottom left angle.
            BottomRight  ///<  Bottom right angle.
        };

        /**
         * @brief List of side borders.
         */
        enum class SideBorder
        {
            Left = 0, ///< Left border.
            Right,    ///< Right border.
        };

        Utils::UiControl BuildColor(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option);
        BorderType BuildBorder(Menu::MenuItem &menuItem);
        std::vector<Core::Utils::MixedString> BuildContent(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option);
        std::vector<Core::Utils::MixedString> BuildSlots(Menu::MenuItemsSlots &slots, Menu::MenuOption option);
        std::vector<Core::Utils::MixedString> BuildSlotContent(Menu::MenuItemSlot &itemSlot, Menu::MenuOption option);
        std::vector<Core::Utils::MixedString> BuildSlotTextContent(Menu::MenuItemSlotText &content);
        std::vector<Core::Utils::MixedString> BuildSlotOptionContent(Menu::MenuItemSlotOption &content, Menu::MenuOption option);
        std::vector<Core::Utils::MixedString> BuildSlotCheckBoxContent(Menu::MenuItemSlotCheckBox &content);
        std::vector<Core::Utils::MixedString> BuildSlotOptionCheckBoxContent(Menu::MenuItemSlotOptionCheckBox &content, Menu::MenuOption option);
        std::vector<Core::Utils::MixedString> BuildSlotInputContent(Menu::MenuItemSlotInput &content);
        std::vector<Core::Utils::MixedString> BuildSlotCompletionContent(Menu::MenuItemSlotCompletion &content);
        std::vector<Core::Utils::MixedString> MergeSlots(std::array<std::vector<Core::Utils::MixedString>, static_cast<std::size_t>(Menu::MenuItemSlotId::Count)> &slots);
        void RenderMenuItem(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option, bool isFirst, bool isLast);

        inline bool HasHorizontalTopBorder(BorderType type)
        {
            return (type != BorderType::NoBorder) && (type != BorderType::HorBorder) && (type != BorderType::BottomBorder);
        }

        inline bool HasHorizontalBottomBorder(BorderType type)
        {
            return (type != BorderType::NoBorder) && (type != BorderType::HorBorder) && (type != BorderType::TopBorder);
        }

        inline bool HasVerticalBorders(BorderType type)
        {
            return type != BorderType::NoBorder;
        }

        inline Core::Utils::MixedString GetAngleBorder(bool isFirst, bool isLast, AngleBorder angle)
        {
            if (angle == AngleBorder::TopLeft)
            {
                if (isFirst)
                {
                    return TopLeftConn;
                }
                else
                {
                    return LeftCrossConn;
                }
            }
            else if (angle == AngleBorder::TopRight)
            {
                if (isFirst)
                {
                    return TopRightConn;
                }
                else
                {
                    return RightCrossConn;
                }
            }
            else if (angle == AngleBorder::BottomLeft)
            {
                if (isLast)
                {
                    return BottomLeftConn;
                }
                else
                {
                    return LeftCrossConn;
                }
            }
            else if (angle == AngleBorder::BottomRight)
            {
                if (isLast)
                {
                    return BottomRightConn;
                }
                else
                {
                    return RightCrossConn;
                }
            }
            else
            {
                return Core::Utils::MixedString();
            }
        }

        inline Core::Utils::MixedString GetSideBorder(BorderType type, SideBorder side)
        {
            auto result = Core::Utils::MixedString(m_horMargin, Space);

            if (HasVerticalBorders(type))
            {
                if (side == SideBorder::Left)
                {
                    result.Replace(0U, VerConn);
                }
                else
                {
                    result.Replace(m_horMargin - VerConn.Length(), VerConn);
                }
            }

            return result;
        }

        inline Core::Utils::MixedString ApplyColor(Utils::UiControl color, Core::Utils::MixedString text)
        {
            return Core::Utils::MixedString(color) + text + Core::Utils::MixedString(Utils::HideCursor);
        }

        static inline const Core::Utils::MixedString LineFeed = Core::Utils::MixedString("\r\n");
        static inline const Core::Utils::MixedString CarriageReturn = Core::Utils::MixedString("\r");
        static inline const Core::Utils::MixedString NewLine = Core::Utils::MixedString("\n");
        static inline const Core::Utils::MixedString Space = Core::Utils::MixedString(" ");
        static inline const Core::Utils::MixedString HorEllip = Core::Utils::MixedString("...");
        static inline const Core::Utils::MixedString Selector = Core::Utils::MixedString(">");
        static inline const Core::Utils::MixedString CheckBoxEmpty = Core::Utils::MixedString("[ ]");
        static inline const Core::Utils::MixedString CheckBoxFilled = Core::Utils::MixedString("[x]");
        static inline const Core::Utils::MixedString CompletionCompleted = Core::Utils::MixedString("✓");
        static inline const Core::Utils::MixedString CompletionNotCompleted = Core::Utils::MixedString("○");
        static inline const Core::Utils::MixedString CompletionInProgress = Core::Utils::MixedString("●");
        static inline const Core::Utils::MixedString UpperTag = Core::Utils::MixedString("↑");
        static inline const Core::Utils::MixedString LowerTag = Core::Utils::MixedString("↓");

        static inline const Core::Utils::MixedString TopLeftConn = Core::Utils::MixedString("┌");
        static inline const Core::Utils::MixedString BottomLeftConn = Core::Utils::MixedString("└");
        static inline const Core::Utils::MixedString TopRightConn = Core::Utils::MixedString("┐");
        static inline const Core::Utils::MixedString BottomRightConn = Core::Utils::MixedString("┘");
        static inline const Core::Utils::MixedString HorConn = Core::Utils::MixedString("─");
        static inline const Core::Utils::MixedString VerConn = Core::Utils::MixedString("│");
        static inline const Core::Utils::MixedString LeftCrossConn = Core::Utils::MixedString("├");
        static inline const Core::Utils::MixedString RightCrossConn = Core::Utils::MixedString("┤");

        static inline const std::string Back{"Q/Esc BACK"};
        static inline const std::string Quit{"Q/Esc QUIT"};
        static inline const std::string Navigate{"↑↓ NAVIGATE"};
        static inline const std::string Page{"←→ PAGE"};
        static inline const std::string Setting{"←→ VALUE"};
        static inline const std::string Select{"Enter SELECT"};
        static inline const std::string Copy{"Enter COPY"};
        static inline const std::string Options{"O OPTIONS"};

        static inline const std::string JumpPage{"/newline"};
        static inline const std::string CodeSection{"|"};

        std::size_t m_width{};            ///< Application actual width.
        std::size_t m_configuredWidth{};  ///< Application configured width.
        std::size_t m_horMargin{};        ///< Application horizontal margins.
        std::size_t m_selectorMargin{};   ///< Application selector margins.
        std::size_t m_checkBoxMargin{};   ///< Application checkbox margins.
        std::size_t m_maxLinesPerPage{};  ///< Application maximum lines per page.
        std::size_t m_contentWidth{};     ///< Application content width.
        std::size_t m_menuItemMaxLines{}; ///< Application maximum number of menu items displayed.

        Utils::UiControl m_borderColor{};         ///< Color of the border.
        Utils::UiControl m_headerColor{};         ///< Color of the header.
        Utils::UiControl m_footerColor{};         ///< Color of the footer.
        Utils::UiControl m_textErrorColor{};      ///< Color of the error text.
        Utils::UiControl m_textColor{};           ///< Color of the text.
        Utils::UiControl m_textInfoColor{};       ///< Color of the information text.
        Utils::UiControl m_activeOptionColor{};   ///< Color of the active option.
        Utils::UiControl m_inactiveOptionColor{}; ///< Color of the inactive option.
        Utils::UiControl m_codeColor{};           ///< Color of the code.

        bool m_optionPresent{false};           ///< Indicates if options are present.
        bool m_pagePresent{false};             ///< Indicates if page is present.
        bool m_settingPresent{false};          ///< Indicate if setting is present.
        bool m_exceedMaxLinePresent{false};    ///< Indicates if maximum lines present.
        bool m_menuItemInit{false};            ///< Indicates menu item init.
        std::size_t m_menuItemWindowStart{};   ///< Indicates start of menu item window.
        std::size_t m_menuItemWindowEnd{};     ///< Indicates end of menu item window.
        Core::Utils::MixedString m_upperTag{}; ///< Represents upper tag.
        Core::Utils::MixedString m_lowerTag{}; ///< Represents lower tag.
    };
}

#endif
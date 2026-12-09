/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include "../../inc/application/application_renderer.h"
#include "../../inc/application/printer.h"

#include "abstraction/abstraction_factory.h"
#include "event/event_factory.h"

#include <cmath>
#include <iostream>

namespace Lcs::ConsoleApplication::Application
{
    ApplicationRenderer::ApplicationRenderer() : m_width(0U), m_configuredWidth(0U), m_horMargin(0U), m_selectorMargin(0U), m_checkBoxMargin(0U), m_maxLinesPerPage(0U), m_contentWidth(0U), m_menuItemMaxLines(0U), m_borderColor(Utils::Reset), m_headerColor(Utils::Reset), m_footerColor(Utils::Reset), m_textErrorColor(Utils::Reset), m_textColor(Utils::Reset), m_textInfoColor(Utils::Reset), m_activeOptionColor(Utils::Reset), m_inactiveOptionColor(Utils::Reset)
    {
    }

    ApplicationRenderer::ApplicationRenderer(std::size_t width, std::size_t horMargin, std::size_t selectorMargin, std::size_t checkBoxMargin, std::size_t maxLinesPerPage, std::size_t menuItemMaxLines, Utils::UiControl borderColor, Utils::UiControl headerColor, Utils::UiControl footerColor, Utils::UiControl textErrorColor, Utils::UiControl textColor, Utils::UiControl textInfoColor, Utils::UiControl activeOptionColor, Utils::UiControl inactiveOptionColor, Utils::UiControl codeColor) : m_width(width), m_configuredWidth(width), m_horMargin(horMargin), m_selectorMargin(selectorMargin), m_checkBoxMargin(checkBoxMargin), m_maxLinesPerPage(maxLinesPerPage), m_contentWidth(width - (2U * horMargin)), m_menuItemMaxLines(menuItemMaxLines), m_borderColor(borderColor), m_headerColor(headerColor), m_footerColor(footerColor), m_textErrorColor(textErrorColor), m_textColor(textColor), m_textInfoColor(textInfoColor), m_activeOptionColor(activeOptionColor), m_inactiveOptionColor(inactiveOptionColor), m_codeColor(codeColor)
    {
        ResetInternalStates();

        Printer::GetInstance().Init();
    }

    void ApplicationRenderer::RenderMenu(std::shared_ptr<Menu::IMenu> menu, bool onMainMenu, bool hasOptionsMenu, bool hasCopy)
    {
        const auto terminalWidth = Core::Abstraction::AbstractionFactory::GetInstance()->GetConsoleWidth();
        m_width = std::min(m_configuredWidth, terminalWidth.value_or(m_configuredWidth));

        const auto minimumWidth = (2U * m_horMargin) + (2U * (m_selectorMargin + m_checkBoxMargin)) + HorEllip.Length();
        if (m_width < minimumWidth)
        {
            auto &printer = Printer::GetInstance();
            printer.Reset();
            printer.Start();
            printer.Print(Core::Utils::MixedString("Terminal too narrow").Substring(0U, m_width));
            printer.End();
            return;
        }

        auto contentWidth = m_width - (2U * m_horMargin);

        if (contentWidth != m_contentWidth)
        {
            m_contentWidth = contentWidth;
            Printer::GetInstance().Reset();
        }

        Printer::GetInstance().Start();

        m_optionPresent = false;
        m_pagePresent = false;
        m_settingPresent = false;
        m_exceedMaxLinePresent = false;
        menu->Build();

        const auto option = menu->GetOption();
        auto &menuItems = menu->GetItems();

        for (auto i = 0U; i < menuItems.size(); ++i)
        {
            const auto subItemsCount = menuItems[i].slots.size();

            if (subItemsCount <= m_menuItemMaxLines)
            {
                const auto isFirst = i == 0U;

                if (subItemsCount == 0U)
                {
                    RenderMenuItem(menuItems[i], 0U, option, isFirst, false);
                }
                else
                {
                    for (auto j = 0U; j < subItemsCount; ++j)
                    {
                        RenderMenuItem(menuItems[i], j, option, isFirst, false);
                    }
                }
            }
            else
            {
                m_exceedMaxLinePresent = true;

                auto index = 0U;

                if (!m_menuItemInit)
                {
                    m_menuItemInit = true;
                    m_menuItemWindowStart = 0U;
                    m_menuItemWindowEnd = m_menuItemMaxLines - 1U;

                    if (m_menuItemWindowEnd < (subItemsCount - 1U))
                    {
                        m_menuItemWindowEnd--;
                        m_lowerTag = Core::Utils::MixedString(m_selectorMargin, Space) + LowerTag;
                    }
                }

                // Determine current option index
                for (auto j = 0U; j < menuItems[i].slots.size(); ++j)
                {
                    if (menuItems[i].GetOption(j) == option)
                    {
                        index = j;
                        break;
                    }
                }

                // Is current option after the window
                if (index > m_menuItemWindowEnd)
                {
                    m_menuItemWindowEnd = index;

                    auto endOffset = 0U;
                    if (m_menuItemWindowEnd < (subItemsCount - 1U))
                    {
                        endOffset = 1U;
                        m_lowerTag = Core::Utils::MixedString(m_selectorMargin, Space) + LowerTag;
                    }
                    else
                    {
                        m_lowerTag.Reset();
                    }

                    auto startOption = index - (m_menuItemMaxLines - 1U - endOffset);
                    auto startOffset = 0U;
                    if (startOption > 0U)
                    {
                        startOffset = 1U;
                        m_upperTag = Core::Utils::MixedString(m_selectorMargin, Space) + UpperTag;
                    }
                    else
                    {
                        m_upperTag.Reset();
                    }
                    m_menuItemWindowStart = startOption + startOffset;
                }
                // Is current option before the window
                else if (index < m_menuItemWindowStart)
                {
                    m_menuItemWindowStart = index;

                    auto startOffset = 0U;
                    if (m_menuItemWindowStart > 0U)
                    {
                        startOffset = 1U;
                        m_upperTag = Core::Utils::MixedString(m_selectorMargin, Space) + UpperTag;
                    }
                    else
                    {
                        m_upperTag.Reset();
                    }

                    auto endOption = index + (m_menuItemMaxLines - 1U - startOffset);
                    auto endOffset = 0U;
                    if (endOption < (subItemsCount - 1U))
                    {
                        endOffset = 1U;
                        m_lowerTag = Core::Utils::MixedString(m_selectorMargin, Space) + LowerTag;
                    }
                    else
                    {
                        m_lowerTag.Reset();
                    }
                    m_menuItemWindowEnd = endOption - endOffset;
                }
                else
                {
                    // Current option is in the window
                }

                if (!m_upperTag.Empty())
                {
                    Menu::MenuItem upperTag{Menu::MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_upperTag.ToString()}}}}};
                    RenderMenuItem(upperTag, 0U, option, true, false);
                }
                for (auto j = m_menuItemWindowStart; j <= m_menuItemWindowEnd; ++j)
                {
                    const auto isFirst = (i == 0U) && (j == m_menuItemWindowStart);

                    RenderMenuItem(menuItems[i], j, option, isFirst, false);
                }
                if (!m_lowerTag.Empty())
                {
                    Menu::MenuItem lowerTag{Menu::MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_lowerTag.ToString()}}}}};
                    RenderMenuItem(lowerTag, 0U, option, false, false);
                }
            }
        }

        std::string leftSlot{onMainMenu ? Quit : Back};
        std::string middleSlot{};
        std::string rightSlot{hasOptionsMenu ? Options : ""};

        if (m_optionPresent)
        {
            middleSlot = Navigate;
        }

        if (m_pagePresent)
        {
            if (m_optionPresent)
            {
                middleSlot += " / " + Page;
            }
            else
            {
                middleSlot = Page;
            }
        }
        else if (m_settingPresent)
        {
            if (m_optionPresent)
            {
                middleSlot += " / " + Setting;
            }
            else
            {
                middleSlot = Setting;
            }
        }
        else
        {
            // Do nothing
        }

        if (m_optionPresent)
        {
            const auto lastMiddleAction = hasCopy ? Copy : Select;

            if (middleSlot.empty())
            {
                middleSlot = lastMiddleAction;
            }
            else
            {
                middleSlot += " / " + lastMiddleAction;
            }
        }

        Menu::MenuItem footer{Menu::MenuItemType::Footer, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{leftSlot}}, Menu::MenuItemSlot{Menu::MenuItemSlotText{middleSlot}}, Menu::MenuItemSlot{Menu::MenuItemSlotText{rightSlot}}}}};
        RenderMenuItem(footer, 0U, option, false, true);
        Printer::GetInstance().End();
    }

    void ApplicationRenderer::ResetInternalStates()
    {
        m_menuItemInit = false;
        m_menuItemWindowStart = 0U;
        m_menuItemWindowEnd = 0U;
        m_upperTag.Reset();
        m_lowerTag.Reset();
        Printer::GetInstance().Reset();
    }

    Utils::UiControl ApplicationRenderer::BuildColor(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option)
    {
        switch (menuItem.type)
        {
        case Menu::MenuItemType::Header:
            return m_headerColor;
        case Menu::MenuItemType::Footer:
            return m_footerColor;
        case Menu::MenuItemType::Setting:
        case Menu::MenuItemType::Text:
            if (menuItem.IsOption(index))
            {
                if (menuItem.GetOption(index) == option)
                {
                    return m_activeOptionColor;
                }
                else
                {
                    return m_inactiveOptionColor;
                }
            }
            else
            {
                return m_textColor;
            }
        case Menu::MenuItemType::TextError:
            return m_textErrorColor;
        case Menu::MenuItemType::TextInfo:
            return m_textInfoColor;
        case Menu::MenuItemType::Blank:
            return m_textColor;
        case Menu::MenuItemType::Border:
        default:
            return m_borderColor;
        }
    }

    BorderType ApplicationRenderer::BuildBorder(Menu::MenuItem &menuItem)
    {
        switch (menuItem.type)
        {
        case Menu::MenuItemType::Header:
        case Menu::MenuItemType::Footer:
            return BorderType::FullBorder;
        case Menu::MenuItemType::Setting:
        case Menu::MenuItemType::Text:
        case Menu::MenuItemType::TextError:
        case Menu::MenuItemType::TextInfo:
        case Menu::MenuItemType::Blank:
            return BorderType::HorBorder;
        case Menu::MenuItemType::Border:
            return BorderType::TopBorder;
        default:
            return BorderType::NoBorder;
        }
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildContent(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option)
    {
        if (menuItem.type == Menu::MenuItemType::Blank)
        {
            return {Core::Utils::MixedString(m_contentWidth, Space)};
        }
        else if (index < menuItem.slots.size())
        {
            return BuildSlots(menuItem.slots[index], option);
        }
        else
        {
            return {};
        }
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlots(Menu::MenuItemsSlots &slots, Menu::MenuOption option)
    {
        std::array<std::vector<Core::Utils::MixedString>, static_cast<std::size_t>(Menu::MenuItemSlotId::Count)> result{};

        for (auto i = 0U; i < static_cast<std::size_t>(Menu::MenuItemSlotId::Count); ++i)
        {
            auto &slot = result[i];
            auto slotContent = BuildSlotContent(slots[i], option);

            slot.reserve(slot.size() + distance(slotContent.begin(), slotContent.end()));
            slot.insert(slot.end(), slotContent.begin(), slotContent.end());
        }

        return MergeSlots(result);
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotContent(Menu::MenuItemSlot &itemSlot, Menu::MenuOption option)
    {
        auto &slotContent = itemSlot.GetContent();

        if (std::holds_alternative<Menu::MenuItemSlotText>(slotContent))
        {
            return BuildSlotTextContent(std::get<Menu::MenuItemSlotText>(slotContent));
        }
        else if (std::holds_alternative<Menu::MenuItemSlotOption>(slotContent))
        {
            m_optionPresent = true;

            return BuildSlotOptionContent(std::get<Menu::MenuItemSlotOption>(slotContent), option);
        }
        else if (std::holds_alternative<Menu::MenuItemSlotCheckBox>(slotContent))
        {
            return BuildSlotCheckBoxContent(std::get<Menu::MenuItemSlotCheckBox>(slotContent));
        }
        else if (std::holds_alternative<Menu::MenuItemSlotOptionCheckBox>(slotContent))
        {
            m_optionPresent = true;

            return BuildSlotOptionCheckBoxContent(std::get<Menu::MenuItemSlotOptionCheckBox>(slotContent), option);
        }
        else if (std::holds_alternative<Menu::MenuItemSlotInput>(slotContent))
        {
            return BuildSlotInputContent(std::get<Menu::MenuItemSlotInput>(slotContent));
        }
        else if (std::holds_alternative<Menu::MenuItemSlotCompletion>(slotContent))
        {
            return BuildSlotCompletionContent(std::get<Menu::MenuItemSlotCompletion>(slotContent));
        }
        else
        {
            return {};
        }
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotTextContent(Menu::MenuItemSlotText &content)
    {
        std::vector<Core::Utils::MixedString> lines{};
        const auto conteWidthNoMargin = m_contentWidth - (2U * m_selectorMargin);
        std::vector<Core::Utils::MixedString> finalLines{};
        auto lineCount = 0U;

        if (!content.oneLineFit)
        {
            lines = Core::Utils::MixedString(content.text).Split(m_contentWidth - (2U * m_selectorMargin));
        }
        else
        {
            lines = Core::Utils::MixedString(content.text).SplitByNewLine();
            for (auto &line : lines)
            {
                if (line.Length() > conteWidthNoMargin)
                {
                    line = line.Substring(0U, conteWidthNoMargin - 3U);
                    line += HorEllip;
                }
            }
        }

        for (const auto &line : lines)
        {
            // Remove blank line(s) starting a page
            if (line.Empty() && ((lineCount % m_maxLinesPerPage) == 0U))
            {
                // The blank line is skipped
            }
            else if (line.ToString() == Core::Utils::MixedString(JumpPage).ToString())
            {
                // Line is replaced by empty lines to fill the page
                auto emptyLineCount = m_maxLinesPerPage - (lineCount % m_maxLinesPerPage);

                if (emptyLineCount == m_maxLinesPerPage)
                {
                    emptyLineCount = 0U;
                }

                for (auto i = 0U; i < emptyLineCount; ++i)
                {
                    finalLines.push_back(Core::Utils::MixedString(""));
                    lineCount++;
                }
            }
            else
            {
                finalLines.push_back(line);
                lineCount++;
            }
        }

        std::vector<Core::Utils::MixedString> result{};
        const int pageCount = (finalLines.size() + m_maxLinesPerPage - 1) / m_maxLinesPerPage;

        if (pageCount == 0)
        {
            return {};
        }

        const auto page = std::abs(content.page % pageCount);
        const auto startIndex = page * m_maxLinesPerPage;
        const auto endIndex = (((page + 1U) * m_maxLinesPerPage) >= finalLines.size()) ? (finalLines.size() - 1U) : (((page + 1U) * m_maxLinesPerPage) - 1U);

        for (auto i = startIndex; i <= endIndex; ++i)
        {
            result.push_back(finalLines[i]);
        }

        if (pageCount > 1)
        {
            m_pagePresent = true;

            // Fill with blank lines to ensure same line count on multi-page
            for (auto i = 0U; i < (m_maxLinesPerPage - (endIndex - startIndex + 1U)); ++i)
            {
                result.push_back(Core::Utils::MixedString{});
            }

            result.push_back(Core::Utils::MixedString{});
            result.push_back(Core::Utils::MixedString{});
            result.push_back(Core::Utils::MixedString(std::string("PAGE ")) + Core::Utils::MixedString(std::to_string(page + 1U)) + Core::Utils::MixedString(std::string("/")) + Core::Utils::MixedString(std::to_string(pageCount)));
        }

        return result;
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotOptionContent(Menu::MenuItemSlotOption &content, Menu::MenuOption option)
    {
        const auto empty = Core::Utils::MixedString(m_selectorMargin, Space);
        const auto selector = Core::Utils::MixedString(m_selectorMargin, Space).Replace(0U, Selector);
        std::vector<Core::Utils::MixedString> lines{};
        std::vector<Core::Utils::MixedString> result{};
        const auto conteWidthNoMargin = m_contentWidth - (2U * m_selectorMargin);

        if (!content.oneLineFit)
        {
            lines = Core::Utils::MixedString(content.text).Split(m_contentWidth - (2U * m_selectorMargin));
        }
        else
        {
            lines = Core::Utils::MixedString(content.text).SplitByNewLine();
            for (auto &line : lines)
            {
                if (line.Length() > conteWidthNoMargin)
                {
                    line = line.Substring(0U, conteWidthNoMargin - 3U);
                    line += HorEllip;
                }
            }
        }

        for (auto i = 0U; i < lines.size(); ++i)
        {
            if ((content.option == option) && (i == 0U))
            {
                result.push_back(selector + lines[i] + empty);
            }
            else
            {
                result.push_back(empty + lines[i] + empty);
            }
        }

        return result;
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotCheckBoxContent(Menu::MenuItemSlotCheckBox &content)
    {
        const auto empty = Core::Utils::MixedString(m_checkBoxMargin, Space);
        const auto checkBoxFilled = Core::Utils::MixedString(m_checkBoxMargin, Space).Replace(0U, CheckBoxFilled);
        const auto checkBoxEmpty = Core::Utils::MixedString(m_checkBoxMargin, Space).Replace(0U, CheckBoxEmpty);
        const auto lines = Core::Utils::MixedString(content.text).Split(m_contentWidth - (2U * m_checkBoxMargin));
        std::vector<Core::Utils::MixedString> result{};

        for (auto i = 0U; i < lines.size(); ++i)
        {
            if (i == 0U)
            {
                if (content.checked)
                {
                    result.push_back(checkBoxFilled + lines[i] + empty);
                }
                else
                {
                    result.push_back(checkBoxEmpty + lines[i] + empty);
                }
            }
            else
            {
                result.push_back(empty + lines[i] + empty);
            }
        }

        return result;
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotOptionCheckBoxContent(Menu::MenuItemSlotOptionCheckBox &content, Menu::MenuOption option)
    {
        const auto emptySelector = Core::Utils::MixedString(m_selectorMargin, Space);
        const auto selector = Core::Utils::MixedString(m_selectorMargin, Space).Replace(0U, Selector);
        const auto emptyCheckBox = Core::Utils::MixedString(m_checkBoxMargin, Space);
        const auto checkBoxFilled = Core::Utils::MixedString(m_checkBoxMargin, Space).Replace(0U, CheckBoxFilled);
        const auto checkBoxEmpty = Core::Utils::MixedString(m_checkBoxMargin, Space).Replace(0U, CheckBoxEmpty);
        const auto lines = Core::Utils::MixedString(content.text).Split(m_contentWidth - (2U * (m_selectorMargin + m_checkBoxMargin)));
        std::vector<Core::Utils::MixedString> result{};

        for (auto i = 0U; i < lines.size(); ++i)
        {
            if (i == 0U)
            {
                Core::Utils::MixedString prefix{};

                if (content.option == option)
                {
                    prefix += selector;
                }
                else
                {
                    prefix += emptySelector;
                }

                if (content.checked)
                {
                    prefix += checkBoxFilled;
                }
                else
                {
                    prefix += checkBoxEmpty;
                }

                result.push_back(prefix + lines[i] + emptySelector + emptyCheckBox);
            }
            else
            {
                result.push_back(emptySelector + emptyCheckBox + lines[i] + emptySelector + emptyCheckBox);
            }
        }

        return result;
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotInputContent(Menu::MenuItemSlotInput &)
    {
        return {};
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::BuildSlotCompletionContent(Menu::MenuItemSlotCompletion &content)
    {
        switch (content.completion)
        {
        case Core::Package::State::Completed:
            return {Core::Utils::MixedString(CompletionCompleted)};
        case Core::Package::State::InProgress:
            return {Core::Utils::MixedString(CompletionInProgress)};
        case Core::Package::State::NotCompleted:
        default:
            return {Core::Utils::MixedString(CompletionNotCompleted)};
        }
    }

    std::vector<Core::Utils::MixedString> ApplicationRenderer::MergeSlots(std::array<std::vector<Core::Utils::MixedString>, static_cast<std::size_t>(Menu::MenuItemSlotId::Count)> &slots)
    {
        std::vector<Core::Utils::MixedString> mergedSlots{};
        auto maxLineCount = 0U;
        const auto truncate = [](const Core::Utils::MixedString &content, std::size_t width)
        {
            if (content.Length() <= width)
            {
                return content;
            }

            if (width > HorEllip.Length())
            {
                return content.Substring(0U, width - HorEllip.Length()) + HorEllip;
            }

            return content.Substring(0U, width);
        };

        // Determine maximum number of lines
        for (auto i = 0U; i < slots.size(); ++i)
        {
            if (slots[i].size() > maxLineCount)
            {
                maxLineCount = slots[i].size();
            }
        }

        const auto slotOffsetContent = m_contentWidth / (slots.size() - 1U);

        for (auto j = 0U; j < maxLineCount; ++j)
        {
            Core::Utils::MixedString line(m_contentWidth, Space);

            for (auto i = 0U; i < slots.size(); ++i)
            {
                if (j >= slots[i].size())
                {
                    continue;
                }

                auto slotContent = truncate(slots[i][j], m_contentWidth);
                auto position = 0U;

                // Left most slot
                if (i == 0U)
                {
                    position = 0U;
                }
                // Right most slot
                else if (i == (slots.size() - 1U))
                {
                    position = m_contentWidth - slotContent.Length();
                }
                // Middle slot(s)
                else
                {
                    position = (i * slotOffsetContent > (slotContent.Length() / 2U))
                                   ? (i * slotOffsetContent) - (slotContent.Length() / 2U)
                                   : 0U;
                    const auto availableWidth = m_contentWidth - position;
                    slotContent = truncate(slotContent, availableWidth);
                }

                line.Replace(position, slotContent);
            }

            mergedSlots.push_back(line);
        }

        return mergedSlots;
    }

    void ApplicationRenderer::RenderMenuItem(Menu::MenuItem &menuItem, std::size_t index, Menu::MenuOption option, bool isFirst, bool isLast)
    {
        // Core::Utils::MixedString result{};
        auto color = BuildColor(menuItem, index, option);
        auto border = BuildBorder(menuItem);
        auto content = BuildContent(menuItem, index, option);
        auto leftBorder = GetSideBorder(border, SideBorder::Left);
        auto rightBorder = GetSideBorder(border, SideBorder::Right);
        static auto prevBorder = BorderType::NoBorder;

        if (menuItem.type == Menu::MenuItemType::Setting)
        {
            m_settingPresent = true;
        }

        if (isFirst)
        {
            prevBorder = BorderType::NoBorder;
        }

        // Top line
        if (HasHorizontalTopBorder(border) && (isFirst || !HasHorizontalBottomBorder(prevBorder)))
        {
            auto topLeftAngle = GetAngleBorder(isFirst, isLast, AngleBorder::TopLeft);
            auto topRightAngle = GetAngleBorder(isFirst, isLast, AngleBorder::TopRight);
            auto topLine = Core::Utils::MixedString(m_width - topLeftAngle.Length() - topRightAngle.Length(), HorConn);

            Printer::GetInstance().Print(ApplyColor(m_borderColor, topLeftAngle + topLine + topRightAngle));
        }

        // Middle lines
        for (const auto &line : content)
        {
            Core::Utils::MixedString lineStr{};
            lineStr += ApplyColor(m_borderColor, leftBorder);
            if (line.Contains(CodeSection))
            {
                lineStr += ApplyColor(m_codeColor, line);
            }
            else
            {
                lineStr += ApplyColor(color, line);
            }
            lineStr += ApplyColor(m_borderColor, rightBorder);
            Printer::GetInstance().Print(lineStr.ToString());
        }

        // Bottom line
        if (HasHorizontalBottomBorder(border))
        {
            auto bottomLeftAngle = GetAngleBorder(isFirst, isLast, AngleBorder::BottomLeft);
            auto bottomRightAngle = GetAngleBorder(isFirst, isLast, AngleBorder::BottomRight);
            auto bottomLine = Core::Utils::MixedString(m_width - bottomLeftAngle.Length() - bottomRightAngle.Length(), HorConn);

            Printer::GetInstance().Print(ApplyColor(m_borderColor, bottomLeftAngle + bottomLine + bottomRightAngle));
        }

        if (menuItem.IsInput(index))
        {
            std::string *input{};

            auto job = menuItem.GetInput(index, &input);

            if (job.IsValid())
            {
                Printer::GetInstance().Print(m_textColor + Core::Utils::MixedString(m_horMargin, Space).ToString());
                Printer::GetInstance().Input(input);
                Printer::GetInstance().Print(Utils::Reset + std::string(""));

                Core::Event::EventFactory::PushJob(std::move(job));
            }
        }

        prevBorder = border;
    }
}

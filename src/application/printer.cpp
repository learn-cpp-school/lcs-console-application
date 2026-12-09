/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include "../../inc/application/printer.h"

namespace Lcs::ConsoleApplication::Application
{
    Printer Printer::m_instance{};

    void Printer::Init()
    {
        if (!m_enable)
        {
            return;
        }

        // Hide cursor
        std::cout << Utils::HideCursor;

        Reset();
    }

    void Printer::Start()
    {
        if (!m_enable)
        {
            return;
        }

        m_index = 0U;
    }

    void Printer::Print(Core::Utils::MixedString content)
    {
        if (!m_enable)
        {
            return;
        }

        Core::Abstraction::AbstractionFactory::GetInstance()->SetConsoleCursorPosition(m_index++, 0U);
        std::cout << content.ToString();
    }

    void Printer::End()
    {
        Core::Abstraction::AbstractionFactory::GetInstance()->SetConsoleCursorPosition(static_cast<int>(m_index), 0);
    }

    void Printer::Reset()
    {
        if (!m_enable)
        {
            return;
        }

        // Clear console
        Core::Abstraction::AbstractionFactory::GetInstance()->ClearConsole();

        m_index = 0U;
    }

    void Printer::DebugPrint(Core::Utils::MixedString content)
    {
        if (m_enable)
        {
            Reset();
            Disable();
        }

        std::cout << content.ToString() << std::endl;
    }
}

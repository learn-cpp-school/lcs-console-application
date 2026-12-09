/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef PRINTER_H
#define PRINTER_H

#include "../utils/ui_control.h"

#include "utils/mixed_string.h"
#include "abstraction/abstraction_factory.h"

#include <iostream>
#include <vector>

namespace Lcs::ConsoleApplication::Application
{
    /**
     * @brief Handle printing to console.
     */
    class Printer
    {
    public:
        static Printer &GetInstance() { return m_instance; }

        void Init();
        void Start();
        void Print(Core::Utils::MixedString content);
        void End();
        void Reset();

        template <typename T>
        void Input(T *input)
        {
            if (!m_enable)
            {
                return;
            }

            std::cout << Utils::ShowCursor << Utils::ClearAfterCursor;
            std::getline(std::cin, *input);
            std::cout << Utils::HideCursor;
        }

        void Enable() { m_enable = true; }
        void Disable() { m_enable = false; }
        void DebugPrint(Core::Utils::MixedString content);

    private:
        static Printer m_instance;

        std::size_t m_index{0U}; ///< Current index.
        bool m_enable{true};     ///< Whtether printer is enabled or not.
    };
}

#endif
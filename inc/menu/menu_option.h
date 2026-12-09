/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef MENU_OPTION_H
#define MENU_OPTION_H

#include <cstddef>

namespace Lcs::ConsoleApplication::Menu
{
    // A menu option is an entry that can be selected by the user
    using MenuOption = std::size_t;
    constexpr MenuOption NoOption = static_cast<MenuOption>(-1);

}

#endif
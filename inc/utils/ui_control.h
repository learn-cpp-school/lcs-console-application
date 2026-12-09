/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef UI_CONTROL_H
#define UI_CONTROL_H

namespace Lcs::ConsoleApplication::Utils
{
    using UiControl = const char *;

    // Colors
    constexpr UiControl Reset = "\033[0m";
    constexpr UiControl Red = "\033[31m";
    constexpr UiControl Green = "\033[32m";
    constexpr UiControl Yellow = "\033[33m";
    constexpr UiControl Blue = "\033[34m";
    constexpr UiControl Magenta = "\033[35m";
    constexpr UiControl Cyan = "\033[36m";
    constexpr UiControl White = "\033[37m";
    constexpr UiControl LightGrey = "\033[90m";
    constexpr UiControl LightRed = "\033[91m";
    constexpr UiControl LightGreen = "\033[92m";
    constexpr UiControl LightYellow = "\033[93m";
    constexpr UiControl LightBlue = "\033[94m";
    constexpr UiControl LightMagenta = "\033[95m";
    constexpr UiControl LightCyan = "\033[96m";
    constexpr UiControl LightWhite = "\033[97m";

    // Control
    constexpr UiControl ClearAfterCursor = "\033[J";
    #define MoveCursorRow(row) "\033[" #row ";1H"

    // Cursor visibility
    constexpr UiControl HideCursor = "\033[?25l";
    constexpr UiControl ShowCursor = "\033[?25h";
}

#endif
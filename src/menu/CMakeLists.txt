# Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
#
# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0

add_library(menu STATIC
    menus.cpp
)
target_include_directories(menu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_link_libraries(menu PRIVATE lcs-core)
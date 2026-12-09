/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include "../inc/application/application.h"

#include "abstraction/abstraction_factory.h"
#include "data/data_factory.h"
#include "event/event_factory.h"
#include "plugin/plugin_factory.h"
#include "settings/settings_factory.h"
#include "toolchain/toolchain_factory.h"

#include <fstream>
#include <iostream>

bool init(void)
{
    if (!Lcs::Core::Abstraction::AbstractionFactory::CreateAbstraction())
    {
        std::cerr << "Failed to create abstraction." << std::endl;

        return false;
    }

    if (!Lcs::Core::Data::DataFactory::Init())
    {
        std::cerr << "Failed to init data folder." << std::endl;

        return false;
    }

    Lcs::Core::Settings::SettingsFactory::Load();
    Lcs::Core::Toolchain::ToolchainFactory::Load();

    return true;
}

int main(void)
{
    std::ofstream errorFile("logs.txt");
    auto *previousBuffer = std::cerr.rdbuf(errorFile.rdbuf());

    // Redirect std::cerr to a file
    std::cerr.rdbuf(errorFile.rdbuf());

    if (!init())
    {
        std::cerr << "Failed to init." << std::endl;

        return 1;
    }

    if (!Lcs::Core::Event::EventFactory::Start())
    {
        std::cerr << "Failed to start event threads." << std::endl;

        return 1;
    }

    if (!Lcs::Core::Plugin::PluginFactory::StartObserver())
    {
        std::cerr << "Failed to start observer thread." << std::endl;

        return 1;
    }

    Lcs::ConsoleApplication::Application::Application application;

    application.Run();

    Lcs::Core::Plugin::PluginFactory::StopObserver();
    Lcs::Core::Event::EventFactory::Stop();

    // Restore cerr to original buffer to avoid dangling pointer when errorFile is destroyed
    std::cerr.rdbuf(previousBuffer);

    return 0;
}

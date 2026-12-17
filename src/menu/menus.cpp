/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include "../../inc/menu/menus.h"
#include "../../inc/application/application.h"
#include "../../inc/menu/menu_item.h"

#include "abstraction/abstraction_factory.h"
#include "core.h"
#include "event/event_factory.h"
#include "package/package.h"
#include "package/package_factory.h"
#include "plugin/plugin_factory.h"
#include "settings/settings_factory.h"
#include "toolchain/toolchain_factory.h"
#include "utils/utils.h"

#include <cctype>
#include <random>
#include <string>

namespace Lcs::ConsoleApplication::Menu
{
    /**
     * Main menu.
     */
    const std::string MainMenu::VersionUrl{"https://api.github.com/repos/learn-cpp-school/lcs-console-application/releases/latest"};

    MainMenu::MainMenu(Application::Application &application) : m_application(application)
    {
        Core::Event::EventFactory::PushJob(Core::Event::Job{
            [](std::stop_token stopToken)
            {
                Core::Package::Package::GetInstance().Init(stopToken);
            },
            JobPackageInit,
            this});

        Core::Event::EventFactory::PushJob(Core::Event::Job{
            [this](std::stop_token)
            {
                CheckApplicationVersion();
            },
            JobApplicationVersion,
            this});
    }

    void MainMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};
        const auto result = Core::Package::Package::GetInstance().GetResult();
        const auto saveLoadState = Core::Package::PackageFactory::GetLoadState();
        const auto settingsLoadState = Core::Settings::SettingsFactory::GetLoadState();
        const auto toolchainsLoadState = Core::Toolchain::ToolchainFactory::GetLoadState();

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{std::string(Application::Application::Application::GetTitle())}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{std::string("AN INTERACTIVE C++ COURSE")}}}}});

        // Body
        if (m_newVersion)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"New application version available."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        if (result == Core::Package::Result::NotInitialized)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"Checking for package..."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        else if (result == Core::Package::Result::NewVersion)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"New package version available."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        else if (result == Core::Package::Result::Success)
        {
            if (!m_ignoreResult)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"No new package version available."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            }
        }
        else if (result == Core::Package::Result::GettingNewVersion)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"Fetching package..."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        else if (result == Core::Package::Result::GotNewVersion)
        {
            if (!m_ignoreResult)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{MenuItemSlotText{"New package successfully fetched."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            }
        }
        else
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{MenuItemSlotText{"Failed to get package."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }

        if (!m_ignoreResult && (saveLoadState == Core::LoadState::LoadingFailed))
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{MenuItemSlotText{"Failed to load save file."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        if (!m_ignoreResult && (settingsLoadState == Core::LoadState::LoadingFailed))
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{MenuItemSlotText{"Failed to load settings configuration."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }
        if (!m_ignoreResult && (toolchainsLoadState == Core::LoadState::LoadingFailed))
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{MenuItemSlotText{"Failed to load toolchains configuration."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
        }

        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        // Body
        if ((result == Core::Package::Result::Success) || (result == Core::Package::Result::NewVersion) || (result == Core::Package::Result::GotNewVersion))
        {
            if (Core::Package::Package::GetInstance().GetMetadata().GetEntry().GetState() != Core::Package::State::Completed)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionLearn, "Learn"}}}}});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionLearn, "Learn"}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{MenuItemSlotCompletion{Core::Package::State::Completed}}}}});
            }
        }

        if (m_showTrainOption)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionTrain, "Train"}}}}});
        }
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionToolchains, "Toolchains"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionSettings, "Settings"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionAbout, "About"}}}}});

        if (result == Core::Package::Result::NewVersion)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionPackagePickRemote, "Get new package version"}}}}});
        }

        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> MainMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        std::vector<std::string> ancestors{};

        switch (GetOption())
        {
        case OptionLearn:
            m_ignoreResult = true;
            return {std::make_shared<EntryMenu>(m_application, ancestors, Core::Package::Package::GetInstance().GetMutableMetadata().GetMutableEntry())};
        case OptionTrain:
            m_ignoreResult = true;
            return {std::make_shared<TrainMenu>(m_application, ancestors)};
        case OptionToolchains:
            m_ignoreResult = true;
            return {std::make_shared<ToolchainMenu>(m_application, ancestors)};
        case OptionSettings:
            m_ignoreResult = true;
            return {std::make_shared<SettingsMenu>(m_application, ancestors)};
        case OptionAbout:
            m_ignoreResult = true;
            return {std::make_shared<AboutMenu>(m_application, ancestors)};
        case OptionPackagePickRemote:
            Core::Event::EventFactory::PushJob(Core::Event::Job{
                [](std::stop_token stopToken)
                {
                    Core::Package::Package::GetInstance().PickRemotePackage(stopToken);
                },
                JobPackagePickRemote,
                this});
            return {};
        default:
            return {};
        }
    }

    void MainMenu::ConfirmJob(Core::Event::JobStatus status, Core::Event::JobIdentifier identifier)
    {
        if ((status == Core::Event::JobStatus::JobCompleted) && (identifier == JobPackageInit))
        {
            CheckTrainOption();
        }
    }

    void MainMenu::Focus()
    {
        const auto result = Core::Package::Package::GetInstance().GetResult();

        if (result != Core::Package::Result::NotInitialized)
        {
            CheckTrainOption();
        }
    }

    void MainMenu::CheckApplicationVersion()
    {
        auto rawContent = Core::Abstraction::AbstractionFactory::GetInstance()->GetRest(VersionUrl);
        auto appVersionRemote = Core::Utils::VersionExtractor::ExtractVersion(rawContent);
        auto appVersionLocal = m_application.GetVersion();

        m_newVersion = appVersionRemote > appVersionLocal;
    }

    void MainMenu::CheckTrainOption()
    {
        const auto globalState = Core::Package::Package::GetInstance().GetMetadata().DetermineStateFromChidlren();

        if (globalState != Core::Package::State::NotCompleted)
        {
            const auto listQuizzes = Core::Package::Package::GetInstance().GetMutableMetadata().GetAllQuizzes(Core::Package::State::Completed);
            const auto listExercises = Core::Package::Package::GetInstance().GetMutableMetadata().GetAllExercises(Core::Package::State::Completed);

            m_showTrainOption = (listQuizzes.size() > 0U) || (listExercises.size() > 0U);
        }
    }

    /**
     * Toolchain menu.
     */

    ToolchainMenu::ToolchainMenu(Application::Application &application, const std::vector<std::string> &ancestors) : m_application(application)
    {
        for (const auto &ancestor : ancestors)
        {
            m_title += ancestor + " > ";
        }

        m_title += "TOOLCHAINS";
    }
    void ToolchainMenu::Build()
    {
        auto noToolchain = Core::Toolchain::ToolchainFactory::GetToolchains().size() == 0U;
        std::vector<Menu::MenuItem> menuItems{};
        auto result = Core::Toolchain::ToolchainFactory::GetResult();

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        if (!m_requestAddToolchain)
        {
            if (!noToolchain)
            {
                auto index = OptionSelectToolchain;
                auto activeToolchain = Core::Toolchain::ToolchainFactory::GetToolchain();
                auto &toolchains = Core::Toolchain::ToolchainFactory::GetToolchains();

                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"AVAILABLE TOOLCHAINS"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

                std::vector<MenuItemsSlots> options{};
                for (auto i = 0U; i < toolchains.size(); ++i)
                {
                    options.push_back(MenuItemsSlots{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{index++, (toolchains[i] == activeToolchain), std::string(toolchains[i]->GetName())}}});
                }
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});

                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }

            if (!m_requestRemoveToolchain)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"OPTIONS"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionDetectToolchains, "Detect toolchains"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionAddToolchain, "Add toolchain"}}}}});

                if (!noToolchain)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionRemoveToolchain, "Remove toolchain"}}}}});
                }

                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }

            if (m_detectingToolchains)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Detecting toolchains ..."}}}}});
            }
            else if (result == Core::Toolchain::Result::Failed)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Failed to add the toolchain."}}}}});
            }
            else if (result == Core::Toolchain::Result::AlreadyExists)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Toolchain already added."}}}}});
            }
            else if (noToolchain)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No toolchain available. Please install a toolchain, then start detection or add it manually."}}}}});
            }
            else
            {
                // Do nothing
            }
        }
        else
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Enter the path to the binary of the toolchain (e.g. g++.exe for GCC):"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotInput{&m_toolchain, Core::Event::Job{[](std::stop_token) {}, JobToolchainAdd, this}}}}}});
        }

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> ToolchainMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        auto &toolchains = Core::Toolchain::ToolchainFactory::GetToolchains();
        const auto option = GetOption();

        if (option == OptionDetectToolchains)
        {
            Core::Event::EventFactory::PushJob(Core::Event::Job{
                [](std::stop_token stopToken)
                {
                    Core::Toolchain::ToolchainFactory::DetectToolchains(stopToken);
                },
                JobToolchainDetect,
                this});
            m_detectingToolchains = true;
            return {};
        }
        else if (option == OptionAddToolchain)
        {
            m_requestAddToolchain = true;
            return {};
        }
        else if ((option - OptionSelectToolchain) < toolchains.size())
        {
            auto toolchain = static_cast<int>(option - OptionSelectToolchain);

            if (m_requestRemoveToolchain)
            {
                m_requestRemoveToolchain = false;
                ResetOptionIndexes();
                Core::Toolchain::ToolchainFactory::RemoveToolchain(toolchains[toolchain]->GetPath());
            }
            else
            {
                auto currentToolchain = Core::Toolchain::ToolchainFactory::GetToolchain();

                if ((currentToolchain == nullptr) || (currentToolchain->GetName() != toolchains[toolchain]->GetName()))
                {
                    Core::Toolchain::ToolchainFactory::SetToolchain(toolchains[toolchain]->GetPath());
                }
            }

            return {};
        }
        else if (option == OptionRemoveToolchain)
        {
            m_requestRemoveToolchain = true;
            ResetOptionIndexes();
            return {};
        }
        else
        {
            return {};
        }
    }

    void ToolchainMenu::ConfirmJob(Core::Event::JobStatus, Core::Event::JobIdentifier identifier)
    {
        if (identifier == JobToolchainDetect)
        {
            m_detectingToolchains = false;
        }

        if (identifier == JobToolchainAdd)
        {
            m_requestAddToolchain = false;
            Core::Toolchain::ToolchainFactory::AddToolchain(m_toolchain);
        }
    }

    bool ToolchainMenu::OnBack()
    {
        if (m_requestRemoveToolchain)
        {
            m_requestRemoveToolchain = false;
            return false;
        }
        else
        {
            return true;
        }
    }

    /**
     * Settings menu.
     */
    SettingsMenu::SettingsMenu(Application::Application &application, const std::vector<std::string> &ancestors) : m_application(application)
    {
        const auto title = "SETTINGS";

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;
    }

    void SettingsMenu::Build()
    {
        auto settings = Core::Settings::SettingsFactory::GetInstance();
        std::vector<Menu::MenuItem> menuItems{};
        auto option = GetOption();

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        if (!m_requestEditEditorPath)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSON SETTINGS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{OptionShowExercises, settings->GetValue<bool>(Core::Settings::SettingId::ShowExercises), "Show exercises"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{OptionShowQuizzes, settings->GetValue<bool>(Core::Settings::SettingId::ShowQuizzes), "Show quizzes"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{OptionShowLinks, settings->GetValue<bool>(Core::Settings::SettingId::ShowLinks), "Show links"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EXERCISE SETTINGS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{OptionShowNotice, settings->GetValue<bool>(Core::Settings::SettingId::ShowNotice), "Show notice"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOptionCheckBox{OptionKeepExerciseFolder, settings->GetValue<bool>(Core::Settings::SettingId::KeepExerciseFolder), "Keep exercise files"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"DISPLAY SETTINGS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionWidth, "[" + std::to_string(settings->GetValue<uint16_t>(Core::Settings::SettingId::Width)) + "] Width"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionLinesPerPage, "[" + std::to_string(settings->GetValue<uint16_t>(Core::Settings::SettingId::LinesPerPage)) + "] Lines per page"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EDITOR SETTINGS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionEditorPath, "Editor path [" + settings->GetValue<std::string>(Core::Settings::SettingId::EditorPath) + "]"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});

            switch (option)
            {
            case OptionShowExercises:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Show exercises in a lesson."}}}}});
                break;
            case OptionShowQuizzes:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Show quizzes in a lesson."}}}}});
                break;
            case OptionShowLinks:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Show links in a lesson."}}}}});
                break;
            case OptionKeepExerciseFolder:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Keep/clean files when leaving the exercise menu."}}}}});
                break;
            case OptionWidth:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Width of the application."}}}}});
                break;
            case OptionLinesPerPage:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Number of lines to display per page."}}}}});
                break;
            case OptionEditorPath:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Path to the editor to be used to edit exercise files. If none, OS default is used."}}}}});
                break;
            case OptionShowNotice:
            default:
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Show/hide notice about files on exercise menu."}}}}});
                break;
            }
        }
        else
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Enter the path to the binary of the editor:"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotInput{&m_editorPath, Core::Event::Job{[](std::stop_token) {}, JobEditorPathEdit, this}}}}}});
        }

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> SettingsMenu::ConfirmOption(ConfirmOptionStatus *status)
    {
        auto settings = Core::Settings::SettingsFactory::GetInstance();

        switch (GetOption())
        {
        case OptionShowExercises:
        {
            auto newVal = !settings->GetValue<bool>(Core::Settings::SettingId::ShowExercises);

            settings->SetValue(Core::Settings::SettingId::ShowExercises, newVal);
            Core::Settings::SettingsFactory::Save();

            return {};
        }
        case OptionShowQuizzes:
        {
            auto newVal = !settings->GetValue<bool>(Core::Settings::SettingId::ShowQuizzes);

            settings->SetValue(Core::Settings::SettingId::ShowQuizzes, newVal);
            Core::Settings::SettingsFactory::Save();

            return {};
        }
        case OptionShowLinks:
        {
            auto newVal = !settings->GetValue<bool>(Core::Settings::SettingId::ShowLinks);

            settings->SetValue(Core::Settings::SettingId::ShowLinks, newVal);
            Core::Settings::SettingsFactory::Save();

            return {};
        }
        case OptionShowNotice:
        {
            auto newVal = !settings->GetValue<bool>(Core::Settings::SettingId::ShowNotice);

            settings->SetValue(Core::Settings::SettingId::ShowNotice, newVal);
            Core::Settings::SettingsFactory::Save();

            return {};
        }
        case OptionKeepExerciseFolder:
        {
            auto newVal = !settings->GetValue<bool>(Core::Settings::SettingId::KeepExerciseFolder);

            settings->SetValue(Core::Settings::SettingId::KeepExerciseFolder, newVal);
            Core::Settings::SettingsFactory::Save();

            return {};
        }
        case OptionWidth:
        {
            *status = ConfirmOptionStatus::KeepMenu;

            return {std::make_shared<SubSettingsMenu>(m_application, m_ancestors, "Width", Core::Settings::SettingId::Width, Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::Width), Application::Application::GetMinWidth(), Application::Application::GetMaxWidth(), 1U)};
        }
        case OptionLinesPerPage:
        {
            *status = ConfirmOptionStatus::KeepMenu;

            return {std::make_shared<SubSettingsMenu>(m_application, m_ancestors, "Lines per page", Core::Settings::SettingId::LinesPerPage, Core::Settings::SettingsFactory::GetInstance()->GetValue<uint16_t>(Core::Settings::SettingId::LinesPerPage), Application::Application::GetMinLinesPerPage(), Application::Application::GetMaxLinesPerPage(), 1U)};
        }
        case OptionEditorPath:
        {
            m_requestEditEditorPath = true;
            m_editorPath = settings->GetValue<std::string>(Core::Settings::SettingId::EditorPath);

            return {};
        }
        default:
            return {};
        }
    }

    void SettingsMenu::ConfirmJob(Core::Event::JobStatus, Core::Event::JobIdentifier identifier)
    {
        if (identifier == JobEditorPathEdit)
        {
            m_requestEditEditorPath = false;
            Core::Settings::SettingsFactory::GetInstance()->SetValue(Core::Settings::SettingId::EditorPath, m_editorPath);
            Core::Settings::SettingsFactory::Save();
        }
    }

    /**
     * Sub settings menu.
     */
    SubSettingsMenu::SubSettingsMenu(
        Application::Application &application,
        const std::vector<std::string> &ancestors,
        const std::string &settingName,
        Core::Settings::SettingId setting,
        std::size_t settingValue,
        std::size_t settingMinValue,
        std::size_t settingMaxValue,
        std::size_t settingStepValue)
        : m_application(application),
          m_settingName(settingName),
          m_setting(setting),
          m_settingValue(settingValue),
          m_settingValueBackup(settingValue),
          m_settingMinValue(settingMinValue),
          m_settingMaxValue(settingMaxValue),
          m_settingStepValue(settingStepValue)
    {
        for (const auto &ancestor : ancestors)
        {
            m_title += ancestor + " > ";
        }

        m_title += settingName;
    }

    void SubSettingsMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Setting, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionValidate, "Set new value: " + std::to_string(m_settingValue)}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> SubSettingsMenu::ConfirmOption(ConfirmOptionStatus *status)
    {
        Core::Settings::SettingsFactory::Save();

        if (status)
        {
            *status = ConfirmOptionStatus::ReleaseMenu;
        }

        return {};
    }

    bool SubSettingsMenu::OnLeft()
    {
        // Decrement the value
        if ((m_settingValue - m_settingStepValue) >= m_settingMinValue)
        {
            m_settingValue -= m_settingStepValue;
            Core::Settings::SettingsFactory::GetInstance()->SetValue(m_setting, m_settingValue);
        }

        return true;
    }

    bool SubSettingsMenu::OnRight()
    {
        // Increment the value
        if ((m_settingValue + m_settingStepValue) <= m_settingMaxValue)
        {
            m_settingValue += m_settingStepValue;
            Core::Settings::SettingsFactory::GetInstance()->SetValue(m_setting, m_settingValue);
        }

        return true;
    }

    bool SubSettingsMenu::OnBack()
    {
        // Restore the original value
        Core::Settings::SettingsFactory::GetInstance()->SetValue(m_setting, m_settingValueBackup);

        return true;
    }

    /**
     * About menu.
     */
    AboutMenu::AboutMenu(Application::Application &application, const std::vector<std::string> &ancestors) : m_application(application)
    {
        for (const auto &ancestor : ancestors)
        {
            m_title += ancestor + " > ";
        }

        m_title += "ABOUT";
    }

    void AboutMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};
        auto result = Core::Package::Package::GetInstance().GetResult();

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        // Body
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Learn C++ School is an interactive project designed to make learning modern C++ practical, engaging, and fun."}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Console application         " + Application::Application::GetVersion().ToString()}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Core                        " + Core::Core::GetCoreVersion().ToString()}}}}});
        if ((result == Core::Package::Result::Success) || (result == Core::Package::Result::NewVersion) || (result == Core::Package::Result::GotNewVersion))
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Package                     " + Core::Package::Package::GetInstance().GetVersion().ToString()}}}}});
        }
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"© 2026 Sébastien Schutz (DevTigerart)"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> AboutMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        return {};
    }

    /**
     * Revise menu.
     */
    TrainMenu::TrainMenu(Application::Application &application, const std::vector<std::string> &ancestors) : m_application(application)
    {
        std::string title{"TRAIN"};

        m_randomQuiz = Core::Package::Package::GetInstance().GetMutableMetadata().GetAllQuizzes(Core::Package::State::Completed);
        m_randomExercise = Core::Package::Package::GetInstance().GetMutableMetadata().GetAllExercises(Core::Package::State::Completed);

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;
    }

    void TrainMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        if (m_randomQuiz.size() > 0U)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionSelectQuiz, "Train over random completed quiz (" + std::to_string(m_randomQuiz.size()) + " available)"}}}}});
        }
        if (m_randomExercise.size() > 0U)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionSelectExercise, "Train over random completed exercise (" + std::to_string(m_randomExercise.size()) + " available)"}}}}});
        }
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> TrainMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        const auto option = GetOption();

        if (option == OptionSelectQuiz)
        {
            return {std::make_shared<QuizMenu>(m_application, m_ancestors, *m_randomQuiz[GenerateRandomNumber(0U, m_randomQuiz.size() - 1U)], false)};
        }
        else if (option == OptionSelectExercise)
        {
            return {std::make_shared<ExerciseMenu>(m_application, m_ancestors, *m_randomExercise[GenerateRandomNumber(0U, m_randomExercise.size() - 1U)])};
        }

        return {};
    }

    std::size_t TrainMenu::GenerateRandomNumber(std::size_t min, std::size_t max)
    {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(min, max);

        return distr(gen);
    }

    /**
     * Entry menu.
     */
    EntryMenu::EntryMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry) : m_application(application), m_object(entry.RetrieveObject()), m_entry(entry)
    {
        const auto title = Core::Utils::MixedString(entry.RetrieveName()).Capitalize().ToString();

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;
    }

    void EntryMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};
        const auto totalChildrenCount = m_entry.GetChildren().size();
        const auto &childrenNoQuizNoExercise = m_entry.GetChildrenNoQuizNoExercise();
        const auto &childrenWithQuiz = m_entry.GetChildrenWithQuiz();
        const auto &childrenWithExercise = m_entry.GetChildrenWithExercise();
        const auto hasChildrenNoQuizNoExercise = childrenNoQuizNoExercise.size() > 0U;
        const auto hasChildrenWithQuiz = childrenWithQuiz.size() > 0U;
        const auto hasChildrenWithExercise = childrenWithExercise.size() > 0U;
        const auto hasLinks = m_object->HasLinks();
        const auto hasOther = m_object->HasOther();
        const auto includeQuizzes = Core::Settings::SettingsFactory::GetInstance()->GetValue<bool>(Core::Settings::SettingId::ShowQuizzes);
        const auto includeExercises = Core::Settings::SettingsFactory::GetInstance()->GetValue<bool>(Core::Settings::SettingId::ShowExercises);
        const auto showLinks = Core::Settings::SettingsFactory::GetInstance()->GetValue<bool>(Core::Settings::SettingId::ShowLinks);
        const auto hasToolchain = Core::Toolchain::ToolchainFactory::GetToolchain() != nullptr;

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_object->GetContentDescription()->text, GetPage()}}}}});

        m_childrenNoQuizNoExercise.clear();
        if (hasChildrenNoQuizNoExercise)
        {
            auto completedCount = 0U;
            auto index = OptionSelectEntryStart;
            std::vector<MenuItemsSlots> options{};

            for (const auto &child : childrenNoQuizNoExercise)
            {
                const auto state = child->GetState();
                const auto same = ((state == Core::Package::State::Completed) && (m_filter == LessonFilter::Completed)) || ((state == Core::Package::State::InProgress) && (m_filter == LessonFilter::InProgress)) || ((state == Core::Package::State::NotCompleted) && (m_filter == LessonFilter::NotCompleted));

                if ((m_filter == LessonFilter::None) || same)
                {
                    if (state == Core::Package::State::Completed)
                    {
                        completedCount++;
                    }

                    auto name = child->RetrievePrefix() + child->RetrieveName();

                    m_childrenNoQuizNoExercise.push_back(child);
                    options.push_back(MenuItemsSlots{Menu::MenuItemSlot{MenuItemSlotOption{index++, Core::Utils::MixedString(name).Capitalize(1U).ToString()}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{MenuItemSlotCompletion{child->GetState()}}});
                }
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            if (m_childrenNoQuizNoExercise.size() > 0U)
            {
                if (m_filter == LessonFilter::None)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSONS"}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{Menu::MenuItemSlotText{std::to_string(completedCount) + " / " + std::to_string(m_childrenNoQuizNoExercise.size())}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSONS"}}}}});
                }

                // Body
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSONS"}}}}});

                // Body
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No lesson found matching current filter."}}}}});
            }
        }

        m_childrenWithQuiz.clear();
        if (includeQuizzes && hasChildrenWithQuiz)
        {
            auto completedCount = 0U;
            auto index = OptionSelectQuizStart;
            std::vector<MenuItemsSlots> options{};

            for (const auto &child : childrenWithQuiz)
            {
                const auto state = child->GetState();
                const auto same = ((state == Core::Package::State::Completed) && (m_filter == LessonFilter::Completed)) || ((state == Core::Package::State::InProgress) && (m_filter == LessonFilter::InProgress)) || ((state == Core::Package::State::NotCompleted) && (m_filter == LessonFilter::NotCompleted));

                if ((m_filter == LessonFilter::None) || same)
                {
                    if (state == Core::Package::State::Completed)
                    {
                        completedCount++;
                    }

                    auto name = child->RetrievePrefix() + child->RetrieveName();

                    m_childrenWithQuiz.push_back(child);
                    options.push_back(MenuItemsSlots{Menu::MenuItemSlot{MenuItemSlotOption{index++, Core::Utils::MixedString(name).Capitalize(1U).ToString()}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{MenuItemSlotCompletion{child->GetState()}}});
                }
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            if (m_childrenWithQuiz.size() > 0U)
            {
                if (m_filter == LessonFilter::None)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"QUIZZES"}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{Menu::MenuItemSlotText{std::to_string(completedCount) + " / " + std::to_string(m_childrenWithQuiz.size())}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"QUIZZES"}}}}});
                }

                // Body
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"QUIZZES"}}}}});

                // Body
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No quiz found matching current filter."}}}}});
            }
        }

        m_childrenWithExercise.clear();
        if (includeExercises && hasChildrenWithExercise)
        {
            if (hasToolchain)
            {
                auto completedCount = 0U;
                auto index = OptionSelectExerciseStart;
                std::vector<MenuItemsSlots> options{};

                for (const auto &child : childrenWithExercise)
                {
                    const auto state = child->GetState();
                    const auto same = ((state == Core::Package::State::Completed) && (m_filter == LessonFilter::Completed)) || ((state == Core::Package::State::InProgress) && (m_filter == LessonFilter::InProgress)) || ((state == Core::Package::State::NotCompleted) && (m_filter == LessonFilter::NotCompleted));

                    if ((m_filter == LessonFilter::None) || same)
                    {
                        if (state == Core::Package::State::Completed)
                        {
                            completedCount++;
                        }

                        auto name = child->RetrievePrefix() + child->RetrieveName();

                        m_childrenWithExercise.push_back(child);
                        options.push_back(MenuItemsSlots{Menu::MenuItemSlot{MenuItemSlotOption{index++, Core::Utils::MixedString(name).Capitalize(1U).ToString()}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{MenuItemSlotCompletion{child->GetState()}}});
                    }
                }

                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                if (m_childrenWithExercise.size() > 0U)
                {
                    if (m_filter == LessonFilter::None)
                    {
                        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EXERCISES"}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{Menu::MenuItemSlotText{std::to_string(completedCount) + " / " + std::to_string(m_childrenWithExercise.size())}}}}});
                    }
                    else
                    {
                        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EXERCISES"}}}}});
                    }

                    // Body
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EXERCISES"}}}}});

                    // Body
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                    menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No exercise found matching current filter."}}}}});
                }
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"EXERCISES"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No toolchain configured, exercises are not available."}}}}});
            }
        }

        if (hasLinks && showLinks)
        {
            const auto links = m_object->GetContentLinks();
            std::vector<MenuItemsSlots> options{};
            auto index = OptionSelectLinkStart;

            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LINKS"}}}}});

            for (const auto &link : links->links)
            {
                options.push_back(MenuItemsSlots{Menu::MenuItemSlot{MenuItemSlotOption{index++, link, true}}});
            }

            // Body
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});
        }

        if (hasOther)
        {
            auto others = m_object->GetContentOthers();

            // Body
            for (const auto &other : others)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{Core::Utils::MixedString(other.name).Capitalize().ToString()}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{other.content}}}}});
            }
        }

        if (!hasChildrenNoQuizNoExercise && !hasChildrenWithQuiz && !hasChildrenWithExercise && !hasLinks && !hasOther)
        {
            // Body
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"No content found."}}}}});
        }

        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);

        if (totalChildrenCount == 0U)
        {
            m_entry.UpdateState(Core::Package::State::Completed);
            Core::Package::PackageFactory::Save();
        }
    }

    std::vector<std::shared_ptr<IMenu>> EntryMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        const auto option = GetOption();

        if ((option >= OptionSelectEntryStart) && (option <= OptionSelectEntryEnd))
        {
            const auto exerciseIndex = option - OptionSelectEntryStart;

            if (exerciseIndex < m_childrenNoQuizNoExercise.size())
            {
                return {std::make_shared<EntryMenu>(m_application, m_ancestors, *m_childrenNoQuizNoExercise[exerciseIndex])};
            }

            return {};
        }
        else if ((option >= OptionSelectQuizStart) && (option <= OptionSelectQuizEnd))
        {
            const auto exerciseIndex = option - OptionSelectQuizStart;

            if (exerciseIndex < m_childrenWithQuiz.size())
            {
                return {std::make_shared<QuizMenu>(m_application, m_ancestors, *m_childrenWithQuiz[exerciseIndex], true)};
            }

            return {};
        }
        else if ((option >= OptionSelectExerciseStart) && (option <= OptionSelectExerciseEnd))
        {
            const auto exerciseIndex = option - OptionSelectExerciseStart;

            if (exerciseIndex < m_childrenWithExercise.size())
            {
                return {std::make_shared<ExerciseMenu>(m_application, m_ancestors, *m_childrenWithExercise[exerciseIndex])};
            }

            return {};
        }
        else if ((option >= OptionSelectLinkStart) && (option <= OptionSelectLinkEnd))
        {
            const auto links = m_object->GetContentLinks();
            auto indexLink = option - OptionSelectLinkStart;

            if (indexLink < links->links.size())
            {
                auto link = links->links[indexLink];

                Core::Abstraction::AbstractionFactory::GetInstance()->ClipboardAccess(link, true);
            }

            return {};
        }

        return {};
    }

    std::shared_ptr<IMenu> EntryMenu::OnOptions()
    {
        return std::make_shared<OptionsMenu>(m_application, m_ancestors, true, &m_filter, m_entry);
    }

    bool EntryMenu::HasCopy() const
    {
        const auto hasLinks = m_object->HasLinks();
        const auto showLinks = Core::Settings::SettingsFactory::GetInstance()->GetValue<bool>(Core::Settings::SettingId::ShowLinks);
        const auto option = GetOption();

        return hasLinks && showLinks && ((option >= OptionSelectLinkStart) && (option <= OptionSelectLinkEnd));
    }

    /**
     * Quiz menu.
     */
    QuizMenu::QuizMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry, bool ancestorIsLesson) : m_application(application), m_object(entry.RetrieveObject()), m_entry(entry), m_ancestorIsLesson(ancestorIsLesson)
    {
        const auto title = Core::Utils::MixedString(entry.RetrieveName()).Capitalize().ToString();

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;
    }

    void QuizMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};
        const auto quiz = m_object->GetContentQuiz();

        if (m_showAnswers)
        {
            const auto &userAnswer = m_wrongAnswers[m_progressCount];
            const auto &entry = quiz->entries[userAnswer.questionIndex];

            // Header
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            // Body
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{entry.question, GetPage()}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{std::string("Wrong: ") + entry.options[userAnswer.userAnswer]}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{std::string("Correct: ") + entry.options[userAnswer.actualAnswer]}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionContinue, "Next"}}}}});
        }
        else if (m_progressCount < quiz->entries.size())
        {
            const auto &entry = quiz->entries[m_progressCount];
            auto index = OptionSelectOption;

            // Header
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}, Menu::MenuItemSlot{}, Menu::MenuItemSlot{Menu::MenuItemSlotText{std::to_string(m_progressCount + 1U) + " / " + std::to_string(quiz->entries.size())}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            // Body
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{entry.question, GetPage()}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            std::vector<MenuItemsSlots> options{};

            for (const auto &option : entry.options)
            {
                options.push_back(Menu::MenuItemsSlots{{Menu::MenuItemSlot{MenuItemSlotOption{index++, option}}}});
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, options});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        }
        else
        {
            // Header
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            // Body
            if (m_successCount == m_progressCount)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"You passed the quiz !"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

                bool isQuiz = false;
                bool isExercise = false;
                std::ignore = DetermineNextEntry(isQuiz, isExercise);

                if (isQuiz)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionNextEntry, "Next quiz"}}}}});
                }
                else if (isExercise)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionNextEntry, "Next exercise"}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionNextEntry, "Next lesson"}}}}});
                }
                if (m_ancestorIsLesson)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToLesson, "Back to lesson"}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToLesson, "Go to lesson"}}}}});
                }
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"You got " + std::to_string(m_progressCount - m_successCount) + " errors."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Border});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionRetry, "Retry"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionShowAnswers, "Show answers"}}}}});
                if (m_ancestorIsLesson)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToLesson, "Back to lesson"}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToLesson, "Go to lesson"}}}}});
                }
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
        }

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> QuizMenu::ConfirmOption(ConfirmOptionStatus *status)
    {
        const auto quiz = m_object->GetContentQuiz();
        const auto option = GetOption();

        if (option == OptionRetry)
        {
            m_progressCount = 0U;
            m_successCount = 0U;
        }
        else if (option == OptionNextEntry)
        {
            bool isQuiz = false;
            bool isExercise = false;
            std::vector<std::shared_ptr<IMenu>> menus{};
            auto entries = DetermineNextEntry(isQuiz, isExercise);

            if (status)
            {
                *status = ConfirmOptionStatus::ReplaceMenu;
            }

            for (auto i = 0U; i < entries.size(); ++i)
            {
                m_ancestors.pop_back();
            }

            for (auto &entry : entries)
            {
                if (entry != nullptr)
                {
                    if (isQuiz)
                    {
                        menus.insert(menus.begin(), std::make_shared<QuizMenu>(m_application, m_ancestors, *entry, false));
                    }
                    else if (isExercise)
                    {
                        menus.insert(menus.begin(), std::make_shared<ExerciseMenu>(m_application, m_ancestors, *entry));
                    }

                    else
                    {
                        menus.insert(menus.begin(), std::make_shared<EntryMenu>(m_application, m_ancestors, *entry));
                    }
                }
                else
                {
                    menus.push_back(nullptr);
                }
            }

            return menus;
        }
        else if (option == OptionShowAnswers)
        {
            m_showAnswers = true;
            m_progressCount = 0U;
        }
        else if (option == OptionContinue)
        {
            if ((m_progressCount + 1U) < m_wrongAnswers.size())
            {
                m_progressCount++;
            }
            else
            {
                m_progressCount = m_object->GetContentQuiz()->entries.size();
                m_showAnswers = false;
            }
        }
        else if (option == OptionGoToLesson)
        {
            if (m_ancestorIsLesson)
            {
                if (status)
                {
                    *status = ConfirmOptionStatus::ReleaseMenu;
                }

                return {};
            }
            else
            {
                if (status)
                {
                    *status = ConfirmOptionStatus::ReplaceMenu;
                }

                // Remove itself
                m_ancestors.pop_back();

                return {std::make_shared<EntryMenu>(m_application, m_ancestors, *m_entry.GetParent())};
            }
        }
        else
        {
            const auto &entry = quiz->entries[m_progressCount];

            if ((option - OptionSelectOption) < entry.options.size())
            {
                if (m_progressCount == 0U)
                {
                    m_wrongAnswers.clear();
                }

                const auto &entry = quiz->entries[m_progressCount];
                auto answer = option - OptionSelectOption;

                if (answer == entry.answer)
                {
                    m_successCount++;
                }
                else
                {
                    m_wrongAnswers.push_back({m_progressCount, answer, entry.answer});
                }

                m_progressCount++;

                if (m_progressCount == quiz->entries.size())
                {
                    if (m_successCount == m_progressCount)
                    {
                        m_entry.UpdateState(Core::Package::State::Completed);
                        Core::Package::PackageFactory::Save();
                    }

                    ResetOptionIndexes();
                }
            }
        }

        return {};
    }

    std::shared_ptr<IMenu> QuizMenu::OnOptions()
    {
        return std::make_shared<OptionsMenu>(m_application, m_ancestors, false, nullptr, m_entry);
    }

    std::vector<Core::Package::MetadataEntry *> QuizMenu::DetermineNextEntry(bool &isQuiz, bool &isExercise)
    {
        std::vector<Core::Package::MetadataEntry *> entries{};
        auto current = &m_entry;
        auto parent = m_entry.GetParent();

        while (true)
        {
            if (parent != nullptr)
            {
                Core::Package::MetadataEntry *next = current->GetNext();

                if (next != nullptr)
                {
                    auto object = next->RetrieveObject();
                    isQuiz = object->HasQuiz();
                    isExercise = object->HasExercise();
                    entries.insert(entries.begin(), next);

                    return entries;
                }

                entries.push_back(nullptr);
                current = parent;
                parent = parent->GetParent();
                continue;
            }
            else
            {
                entries.push_back(nullptr);
                return entries;
            }
        }
    }

    /**
     * Exercise menu.
     */
    ExerciseMenu::ExerciseMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry) : m_application(application), m_object(entry.RetrieveObject()), m_entry(entry), m_exercise(entry)
    {
        const auto title = Core::Utils::MixedString(entry.RetrieveName()).Capitalize().ToString();

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;

        if (m_exercise.GetResult() != Core::Package::ExerciseResult::InitializationFailed)
        {
            auto openFiles = true;
            const auto editorPath = Core::Settings::SettingsFactory::GetInstance()->GetValue<std::string>(Core::Settings::SettingId::EditorPath);

            for (const auto &code : m_exercise.GetComplementaryCode())
            {
                auto openFile = true;

                if (editorPath.empty())
                {
                    openFile = Core::Abstraction::AbstractionFactory::GetInstance()->OpenFile(code.path);
                }
                else
                {
                    auto status = Core::Abstraction::AbstractionFactory::GetInstance()->StartProgramAsync(editorPath + " " + code.path, 10000U);
                    if (status != Core::Abstraction::ProgramStatus::Success)
                    {
                        openFile = false;
                    }
                }

                openFiles &= openFile;
            }

            m_openHeaderFile = openFiles;

            if (editorPath.empty())
            {
                m_openUserFile = Core::Abstraction::AbstractionFactory::GetInstance()->OpenFile(m_exercise.GetUserCode().path);
            }
            else
            {
                auto status = Core::Abstraction::AbstractionFactory::GetInstance()->StartProgramAsync(editorPath + " " + m_exercise.GetUserCode().path, 10000U);
                m_openUserFile = status == Core::Abstraction::ProgramStatus::Success;
            }

            Core::Plugin::PluginFactory::Subscribe(Core::Plugin::Subscription{Core::Plugin::SubscriptionEvent::StartExerciseCheck, this});
            Core::Plugin::PluginFactory::Subscribe(Core::Plugin::Subscription{Core::Plugin::SubscriptionEvent::NextLesson, this});
        }
    }

    ExerciseMenu::~ExerciseMenu()
    {
        Core::Plugin::PluginFactory::Unsubscribe(Core::Plugin::Subscription{Core::Plugin::SubscriptionEvent::StartExerciseCheck, this});
        Core::Plugin::PluginFactory::Unsubscribe(Core::Plugin::Subscription{Core::Plugin::SubscriptionEvent::NextLesson, this});
    }

    void ExerciseMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};
        auto result = m_exercise.GetResult();
        auto option = GetOption();

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        // Body
        if (result == Core::Package::ExerciseResult::InitializationFailed)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Failed to initialize the exercise."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        }
        else if (!m_openUserFile)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Failed to open the exercise file."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        }
        else if (!m_openHeaderFile)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Failed to open the complementary file(s)."}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        }
        else
        {
            auto settings = Core::Settings::SettingsFactory::GetInstance();

            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_object->GetContentDescription()->text, GetPage()}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            if (settings->GetValue<bool>(Core::Settings::SettingId::ShowNotice))
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"NOTICE"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"All files implicated into the build of this exercise can be found in the folder \"" + std::string(m_exercise.GetWorkingFolderName()) + "\" right next to the executable."}}}}});

                if (settings->GetValue<bool>(Core::Settings::SettingId::KeepExerciseFolder))
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Currently the folder is kept when leaving the exercise. This behavior can be changed in the settings."}}}}});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Currently the folder is cleaned up when leaving the exercise. This behavior can be changed in the settings."}}}}});
                }

                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"STATUS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            if (m_waitTest)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"User code test in progress..."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (m_codeResetted)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Files have been reset to their original state."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (m_showSolution)
            {
                if (m_failShowSolution)
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Solution code is now opened in your prefered editor."}}}}});
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                }
                else
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Failed to open solution code."}}}}});
                    menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
                }
            }
            else if (result == Core::Package::ExerciseResult::Correct)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Your code resolved the exercise, congratulations !"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (result == Core::Package::ExerciseResult::CompilationError)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Compilation failed:\n\n" + std::string(m_exercise.GetBuildOutput()), GetPage()}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (result == Core::Package::ExerciseResult::TimeoutError)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"The compiled program does not respond."}}}}});
                auto output = m_exercise.GetRuntimeOutput();
                if (!output.empty())
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Reason: " + std::string(m_exercise.GetRuntimeOutput()), GetPage()}}}}});
                }
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (result == Core::Package::ExerciseResult::RuntimeError)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Your code does not resolve the exercise."}}}}});
                auto output = m_exercise.GetRuntimeOutput();
                if (!output.empty())
                {
                    menuItems.push_back(Menu::MenuItem{MenuItemType::TextError, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Reason: " + std::string(m_exercise.GetRuntimeOutput()), GetPage()}}}}});
                }
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else if (m_entry.GetState() == Core::Package::State::Completed)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"You already completed this exercise."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Waiting for user..."}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"OPTIONS"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionTestCode, "Test user code"}}}}});

            if (m_trials >= 3U)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionResetCode, "Reset user code"}}}}});
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionSolutionCode, "Show solution code"}}}}});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionResetCode, "Reset files"}}}}});
            }

            bool isExercise = false;
            std::ignore = DetermineNextEntry(isExercise);

            if (isExercise)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionNextEntry, "Next exercise"}}}}});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionNextEntry, "Next lesson"}}}}});
            }

            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Border});

            if (option == OptionResetCode)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Reset the user code to its initial state."}}}}});
            }
            else if (option == OptionSolutionCode)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Display the solution code for the exercise."}}}}});
            }
            else if (option == OptionNextEntry)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Move to the next quiz/exercise/lesson."}}}}});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::TextInfo, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Compile and run the user code to verify its correctness."}}}}});
            }
        }

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> ExerciseMenu::ConfirmOption(ConfirmOptionStatus *status)
    {
        const auto option = GetOption();

        m_codeResetted = false;
        m_showSolution = false;
        m_failShowSolution = false;

        switch (option)
        {
        case OptionTestCode:
            Core::Event::EventFactory::PushJob(Core::Event::Job{
                [this](std::stop_token stopToken)
                {
                    m_exercise.CheckUserSolution(stopToken);
                },
                JobCheckCode,
                this});
            m_waitTest = true;
            return {};
        case OptionResetCode:
            m_exercise.ResetUserCode();
            m_codeResetted = true;
            return {};
        case OptionSolutionCode:
            m_failShowSolution = Core::Abstraction::AbstractionFactory::GetInstance()->OpenFile(m_exercise.GetSolutionCode().path);
            m_showSolution = true;
            return {};
        case OptionNextEntry:
        {
            bool isExercise = false;
            std::vector<std::shared_ptr<IMenu>> menus{};
            auto entries = DetermineNextEntry(isExercise);

            if (status)
            {
                *status = ConfirmOptionStatus::ReplaceMenu;
            }

            for (auto i = 0U; i < entries.size(); ++i)
            {
                m_ancestors.pop_back();
            }

            for (auto &entry : entries)
            {
                if (entry != nullptr)
                {
                    if (isExercise)
                    {
                        menus.insert(menus.begin(), std::make_shared<ExerciseMenu>(m_application, m_ancestors, *entry));
                    }

                    else
                    {
                        menus.insert(menus.begin(), std::make_shared<EntryMenu>(m_application, m_ancestors, *entry));
                    }
                }
                else
                {
                    menus.push_back(nullptr);
                }
            }

            return menus;
        }
        default:
            return {};
        }
    }

    void ExerciseMenu::ConfirmJob(Core::Event::JobStatus, Core::Event::JobIdentifier identifier)
    {
        if (identifier == JobCheckCode)
        {
            auto result = m_exercise.GetResult();
            m_waitTest = false;

            if ((result != Core::Package::ExerciseResult::Correct) && (m_trials < 3U))
            {
                m_trials++;
            }

            if (result == Core::Package::ExerciseResult::Correct)
            {
                m_entry.UpdateState(Core::Package::State::Completed);
                Core::Package::PackageFactory::Save();
            }
        }
    }

    void ExerciseMenu::Execute(std::stop_token stopToken, int arg)
    {
        const auto event = static_cast<Core::Plugin::SubscriptionEvent>(arg);

        if (event == Core::Plugin::SubscriptionEvent::StartExerciseCheck)
        {
            m_exercise.CheckUserSolution(stopToken);
        }
        else if (event == Core::Plugin::SubscriptionEvent::NextLesson)
        {
            Core::Event::EventFactory::PushEvent(Core::Event::EventGeneric{static_cast<int32_t>(Application::ApplicationEvent::NextMenu)});
        }
    }

    std::shared_ptr<IMenu> ExerciseMenu::OnOptions()
    {
        return std::make_shared<OptionsMenu>(m_application, m_ancestors, false, nullptr, m_entry);
    }

    std::vector<std::shared_ptr<IMenu>> ExerciseMenu::OnNextMenu(ConfirmOptionStatus *status)
    {
        bool isExercise = false;
        std::vector<std::shared_ptr<IMenu>> menus{};
        auto entries = DetermineNextEntry(isExercise);

        if (status)
        {
            *status = ConfirmOptionStatus::ReplaceMenu;
        }

        for (auto i = 0U; i < entries.size(); ++i)
        {
            m_ancestors.pop_back();
        }

        for (auto &entry : entries)
        {
            if (entry != nullptr)
            {
                if (isExercise)
                {
                    menus.insert(menus.begin(), std::make_shared<ExerciseMenu>(m_application, m_ancestors, *entry));
                }

                else
                {
                    menus.insert(menus.begin(), std::make_shared<EntryMenu>(m_application, m_ancestors, *entry));
                }
            }
            else
            {
                menus.push_back(nullptr);
            }
        }

        return menus;
    }

    std::vector<Core::Package::MetadataEntry *> ExerciseMenu::DetermineNextEntry(bool &isExercise)
    {
        std::vector<Core::Package::MetadataEntry *> entries{};
        auto current = &m_entry;
        auto parent = m_entry.GetParent();

        while (true)
        {
            if (parent != nullptr)
            {
                Core::Package::MetadataEntry *next = current->GetNext();

                if (next != nullptr)
                {
                    auto object = next->RetrieveObject();
                    isExercise = object->HasExercise();
                    entries.insert(entries.begin(), next);

                    return entries;
                }

                entries.push_back(nullptr);
                current = parent;
                parent = parent->GetParent();
                continue;
            }
            else
            {
                entries.push_back(nullptr);
                return entries;
            }
        }
    }

    /**
     * Options menu.
     */
    OptionsMenu::OptionsMenu(Application::Application &application, const std::vector<std::string> &ancestors, bool isLesson, LessonFilter *filter, Core::Package::MetadataEntry &entry) : m_application(application), m_isLesson(isLesson), m_filter(filter), m_entry(entry)
    {
        const auto title = "OPTIONS";

        for (const auto &ancestor : ancestors)
        {
            m_ancestors.push_back(ancestor);
            m_title += ancestor + " > ";
        }

        m_ancestors.push_back(title);
        m_title += title;
    }

    void OptionsMenu::Build()
    {
        std::vector<Menu::MenuItem> menuItems{};

        // Header
        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{m_title}}}}});

        // Body
        if (m_isLesson)
        {
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSONS FILTER"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotOptionCheckBox{OptionLessonFilterNone, *m_filter == LessonFilter::None, "None"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotOptionCheckBox{OptionLessonFilterUncompleted, *m_filter == LessonFilter::NotCompleted, "NotCompleted"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotOptionCheckBox{OptionLessonFilterInProgress, *m_filter == LessonFilter::InProgress, "In Progress"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotOptionCheckBox{OptionLessonFilterCompleted, *m_filter == LessonFilter::Completed, "Completed"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

            const auto state = m_entry.GetState();
            menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"LESSONS STATE"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            if (state == Core::Package::State::Completed)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Current state: Completed"}}}}});
            }
            else if (state == Core::Package::State::NotCompleted)
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Current state: Not completed"}}}}});
            }
            else
            {
                menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"Current state: In progress"}}}}});
            }
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionForceCompleted, "Force to completed"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionResetNotCompleted, "Reset to not completed"}}}}});
            menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        }

        menuItems.push_back(Menu::MenuItem{MenuItemType::Header, {{Menu::MenuItemSlot{Menu::MenuItemSlotText{"GOTO"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToToolchainMenu, "Toolchains menu"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Text, {{Menu::MenuItemSlot{MenuItemSlotOption{OptionGoToSettingsMenu, "Settings menu"}}}}});
        menuItems.push_back(Menu::MenuItem{MenuItemType::Blank});

        SetItems(menuItems);
    }

    std::vector<std::shared_ptr<IMenu>> OptionsMenu::ConfirmOption(ConfirmOptionStatus *)
    {
        const auto option = GetOption();

        if (option == OptionLessonFilterNone)
        {
            *m_filter = LessonFilter::None;
        }
        else if (option == OptionLessonFilterUncompleted)
        {
            *m_filter = LessonFilter::NotCompleted;
        }
        else if (option == OptionLessonFilterInProgress)
        {
            *m_filter = LessonFilter::InProgress;
        }
        else if (option == OptionLessonFilterCompleted)
        {
            *m_filter = LessonFilter::Completed;
        }
        else if (option == OptionGoToToolchainMenu)
        {
            return {std::make_shared<ToolchainMenu>(m_application, m_ancestors)};
        }
        else if (option == OptionGoToSettingsMenu)
        {
            return {std::make_shared<SettingsMenu>(m_application, m_ancestors)};
        }
        else if (option == OptionForceCompleted)
        {
            m_entry.UpdateStateRecursive(Core::Package::State::Completed);
        }
        else if (option == OptionResetNotCompleted)
        {
            m_entry.UpdateStateRecursive(Core::Package::State::NotCompleted);
        }

        return {};
    }
}

/**
 * Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#ifndef MENUS_H
#define MENUS_H

#include "i_menu.h"
#include "menu_option.h"

#include "package/exercise.h"
#include "package/metadata_entry.h"
#include "package/object.h"
#include "plugin/i_observer.h"
#include "settings/settings.h"
#include "toolchain/toolchain.h"
#include "toolchain/toolchain_factory.h"

#include <memory>
#include <string>
#include <vector>

namespace Lcs::Core::Content
{
    class Module;
    class Submodule;
}

namespace Lcs::ConsoleApplication::Application
{
    class Application;
}

namespace Lcs::ConsoleApplication::Menu
{
    /**
     * @brief List of lesson filters.
     */
    enum class LessonFilter : uint8_t
    {
        None,         ///< All lessons.
        NotCompleted, ///< Only lessons not completed.
        InProgress,   ///< Only lessons in progress.
        Completed     ///< Only lessons completed.
    };

    /**
     * @brief Implements the main menu.
     */
    class MainMenu : public IMenu
    {
    public:
        explicit MainMenu(Application::Application &application);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        void ConfirmJob(Core::Event::JobStatus status, Core::Event::JobIdentifier identifier) override;
        std::string GetTitle() const override { return "Main menu"; }
        bool IsMainMenu() const override { return true; }
        void Focus() override;

    private:
        void CheckApplicationVersion();
        void CheckTrainOption();

        static const std::string VersionUrl;

        static constexpr MenuOption OptionLearn = 1U;
        static constexpr MenuOption OptionToolchains = 2U;
        static constexpr MenuOption OptionSettings = 3U;
        static constexpr MenuOption OptionAbout = 4U;
        static constexpr MenuOption OptionPackagePickRemote = 5U;
        static constexpr MenuOption OptionContinue = 6U;
        static constexpr MenuOption OptionTrain = 7U;

        static constexpr Core::Event::JobIdentifier JobPackageInit = 1U;
        static constexpr Core::Event::JobIdentifier JobPackagePickRemote = 2U;
        static constexpr Core::Event::JobIdentifier JobApplicationVersion = 3U;

        Application::Application &m_application; ///< Reference to application. ///< Reference to application.
        bool m_ignoreResult{false};              ///< Ignore result (enabled when coming back on the menu).
        bool m_newVersion{false};                ///< New version flag.
        bool m_showTrainOption{false};           ///< Whether to show the train option or not.
    };

    /**
     * @brief Implements the toolchain menu.
     */
    class ToolchainMenu : public IMenu
    {
    public:
        explicit ToolchainMenu(Application::Application &application, const std::vector<std::string> &ancestors);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        void ConfirmJob(Core::Event::JobStatus status, Core::Event::JobIdentifier identifier) override;
        bool OnBack() override;
        std::string GetTitle() const override { return "Toolchain menu"; }

    private:
        static constexpr MenuOption OptionDetectToolchains = 1U;
        static constexpr MenuOption OptionAddToolchain = 2U;
        static constexpr MenuOption OptionRemoveToolchain = 3U;
        static constexpr MenuOption OptionSelectToolchain = 4U;

        static constexpr Core::Event::JobIdentifier JobToolchainDetect = 1U;
        static constexpr Core::Event::JobIdentifier JobToolchainAdd = 2U;

        Application::Application &m_application; ///< Reference to application.
        bool m_detectingToolchains{false};       ///< Whether currently detecting for toolchains.
        bool m_requestRemoveToolchain{false};    ///< Request to remove a toolchain.
        bool m_requestAddToolchain{false};       ///< Request to add a toolchain.
        std::string m_toolchain{};               ///< Toolchain selected.
        std::string m_title{};                   ///< Title.
    };

    /**
     * @brief Implements the settings menu.
     */
    class SettingsMenu : public IMenu
    {
    public:
        explicit SettingsMenu(Application::Application &application, const std::vector<std::string> &ancestors);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        void ConfirmJob(Core::Event::JobStatus status, Core::Event::JobIdentifier identifier) override;
        std::string GetTitle() const override { return "Settings menu"; }

    private:
        static constexpr MenuOption OptionShowExercises = 1U;
        static constexpr MenuOption OptionShowQuizzes = 2U;
        static constexpr MenuOption OptionShowLinks = 3U;
        static constexpr MenuOption OptionShowNotice = 4U;
        static constexpr MenuOption OptionKeepExerciseFolder = 5U;
        static constexpr MenuOption OptionWidth = 6U;
        static constexpr MenuOption OptionLinesPerPage = 7U;
        static constexpr MenuOption OptionEditorPath = 8U;

        static constexpr Core::Event::JobIdentifier JobEditorPathEdit = 1U;

        Application::Application &m_application; ///< Reference to application.
        bool m_requestEditEditorPath{false};     ///< Request a change of the editor path.
        std::string m_editorPath{};              ///< Editor path.
        std::vector<std::string> m_ancestors{};  ///< List of ancestors.
        std::string m_title{};                   ///< Title.
    };

    /**
     * @brief Implements the sub-settings menu.
     */
    class SubSettingsMenu : public IMenu
    {
    public:
        SubSettingsMenu(Application::Application &application, const std::vector<std::string> &ancestors, const std::string &settingName, Core::Settings::SettingId setting, std::size_t settingValue, std::size_t settingMinValue, std::size_t settingMaxValue, std::size_t settingStepValue);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return "Sub-settings menu"; }

        bool OnLeft() override;
        bool OnRight() override;
        bool OnBack() override;

    private:
        static constexpr MenuOption OptionValidate = 1U;

        Application::Application &m_application; ///< Reference to application.
        std::string m_settingName{};             ///< Setting name.
        Core::Settings::SettingId m_setting{};   ///< Setting identifier.
        uint16_t m_settingValue{0U};             ///< Setting value.
        uint16_t m_settingValueBackup{0U};       ///< Setting value backup.
        uint16_t m_settingMinValue{0U};          ///< Setting minimum value.
        uint16_t m_settingMaxValue{0U};          ///< Setting maximum value.
        uint16_t m_settingStepValue{0U};         ///< Setting step value.
        std::string m_title{};                   ///< Title.
    };

    /**
     * @brief Implements the about menu.
     */
    class AboutMenu : public IMenu
    {
    public:
        explicit AboutMenu(Application::Application &application, const std::vector<std::string> &ancestors);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return "About menu"; }

    private:
        Application::Application &m_application; ///< Reference to application.
        std::string m_title{};                   ///< Title.
    };

    /**
     * @brief Implements the train menu.
     */
    class TrainMenu : public IMenu
    {
    public:
        TrainMenu(Application::Application &application, const std::vector<std::string> &ancestors);
        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return m_title; }
        std::size_t GenerateRandomNumber(std::size_t min, std::size_t max);

    private:
        static constexpr MenuOption OptionSelectQuiz = 1U;
        static constexpr MenuOption OptionSelectExercise = 2U;

        static constexpr int NoIndex = 1;

        Application::Application &m_application;                             ///< Reference to application.
        std::vector<std::string> m_ancestors{};                              ///< List of menu ancestors.
        std::string m_title{};                                               ///< Title.
        std::vector<Lcs::Core::Package::MetadataEntry *> m_randomQuiz{};     ///< Random quiz list.
        std::vector<Lcs::Core::Package::MetadataEntry *> m_randomExercise{}; ///< Random exercise list.
    };

    /**
     * @brief Implements the entry menu.
     */
    class EntryMenu : public IMenu
    {
    public:
        EntryMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry);
        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return m_title; }
        bool HasOptionsMenu() const override { return true; }
        bool HasCopy() const override;
        std::shared_ptr<IMenu> OnOptions() override;

    private:
        static constexpr MenuOption OptionSelectEntryStart = 1000U;
        static constexpr MenuOption OptionSelectEntryEnd = 1999U;
        static constexpr MenuOption OptionSelectQuizStart = 2000U;
        static constexpr MenuOption OptionSelectQuizEnd = 2999U;
        static constexpr MenuOption OptionSelectExerciseStart = 3000U;
        static constexpr MenuOption OptionSelectExerciseEnd = 3999U;
        static constexpr MenuOption OptionSelectLinkStart = 4000U;
        static constexpr MenuOption OptionSelectLinkEnd = 4999U;

        Application::Application &m_application;                                       ///< Reference to application.
        std::unique_ptr<Core::Package::Object> m_object{nullptr};                      ///< Current object.
        Core::Package::MetadataEntry &m_entry;                                         ///< Current metadata entry.
        std::vector<std::string> m_ancestors{};                                        ///< List of menu ancestors.
        std::string m_title{};                                                         ///< Title.
        std::vector<Lcs::Core::Package::MetadataEntry *> m_childrenNoQuizNoExercise{}; ///< List of children that has no quiz and no exercise.
        std::vector<Lcs::Core::Package::MetadataEntry *> m_childrenWithQuiz{};         ///< List of children with quiz.
        std::vector<Lcs::Core::Package::MetadataEntry *> m_childrenWithExercise{};     ///< List of children with exercise.
        LessonFilter m_filter{LessonFilter::None};                                     ///< Lesson filter.
    };

    /**
     * @brief Implements the quiz menu.
     */
    class QuizMenu : public IMenu
    {
    public:
        QuizMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry, bool ancestorIsLesson);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return m_title; }
        bool HasOptionsMenu() const override { return true; }
        std::shared_ptr<IMenu> OnOptions() override;

    private:
        /**
         * @brief Represents an user answer.
         */
        struct UserAnswer
        {
            std::size_t questionIndex; ///< Index of the question.
            std::size_t userAnswer;    ///< Index of the answer selected by the user.
            std::size_t actualAnswer;  ///< Index of the correct answer.
        };

        std::vector<Core::Package::MetadataEntry *> DetermineNextEntry(bool &isQuiz, bool &isExercise);

        static constexpr MenuOption OptionRetry = 1U;
        static constexpr MenuOption OptionNextEntry = 2U;
        static constexpr MenuOption OptionShowAnswers = 3U;
        static constexpr MenuOption OptionContinue = 4U;
        static constexpr MenuOption OptionGoToLesson = 5U;
        static constexpr MenuOption OptionSelectOption = 6U;

        Application::Application &m_application;                  ///< Reference to application.
        std::size_t m_progressCount{0U};                          ///< Current progress count.
        std::size_t m_successCount{0U};                           ///< Current success count.
        std::unique_ptr<Core::Package::Object> m_object{nullptr}; ///< Current object.
        Core::Package::MetadataEntry &m_entry;                    ///< Current metadata entry.
        std::vector<std::string> m_ancestors{};                   ///< List of menu ancestors.
        std::string m_title{};                                    ///< Title.
        bool m_showAnswers{false};                                ///< Whether to show answers.
        std::vector<UserAnswer> m_wrongAnswers{};                 ///< List of wrong user answers.
        bool m_ancestorIsLesson;                                  ///< Whether the ancestor is a lesson or not.
    };

    /**
     * @brief Implements the exercise menu.
     */
    class ExerciseMenu : public IMenu, public Core::Plugin::IObserver
    {
    public:
        ExerciseMenu(Application::Application &application, const std::vector<std::string> &ancestors, Core::Package::MetadataEntry &entry);
        ~ExerciseMenu();

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        void ConfirmJob(Core::Event::JobStatus status, Core::Event::JobIdentifier identifier) override;

        void Execute(std::stop_token stopToken, int arg) override;
        Core::Event::JobIdentifier GetJobIdentifier() override { return JobCheckCode; };
        void *GetUser() override { return this; };
        std::string GetTitle() const override { return m_title; }
        bool HasOptionsMenu() const override { return true; }
        std::shared_ptr<IMenu> OnOptions() override;
        std::vector<std::shared_ptr<IMenu>> OnNextMenu(ConfirmOptionStatus *status) override;

    private:
        std::vector<Core::Package::MetadataEntry *> DetermineNextEntry(bool &isExercise);

        static constexpr MenuOption OptionTestCode = 1U;
        static constexpr MenuOption OptionResetCode = 2U;
        static constexpr MenuOption OptionSolutionCode = 3U;
        static constexpr MenuOption OptionNextEntry = 4U;

        static constexpr Core::Event::JobIdentifier JobCheckCode = 1U;

        Application::Application &m_application;                  ///< Reference to application.
        std::unique_ptr<Core::Package::Object> m_object{nullptr}; ///< Current object.
        Core::Package::MetadataEntry &m_entry;                    ///< Current metadata entry.
        Core::Package::Exercise m_exercise;                       ///< Current exercise.
        std::vector<std::string> m_ancestors{};                   ///< List of menu ancestors.
        std::string m_title{};                                    ///< Title.
        bool m_openUserFile{false};                               ///< Whether user file has been successfully opened.
        bool m_openHeaderFile{false};                             ///< Whether header file has been successfully opened.
        bool m_codeResetted{false};                               ///< Code reset flag.
        bool m_showSolution{false};                               ///< Show solution flag.
        bool m_failShowSolution{false};                           ///< Indicates if solution option should be enabled.
        bool m_waitTest{false};                                   ///< Waiting end of user code check.
        std::size_t m_trials = 0U;                                ///< Number of trials.
    };

    /**
     * @brief Implements the options menu.
     */
    class OptionsMenu : public IMenu
    {
    public:
        explicit OptionsMenu(Application::Application &application, const std::vector<std::string> &ancestors, bool isLesson, LessonFilter *filter, Core::Package::MetadataEntry &entry);

        void Build() override;
        std::vector<std::shared_ptr<IMenu>> ConfirmOption(ConfirmOptionStatus *status) override;
        std::string GetTitle() const override { return "Options menu"; }

    private:
        static constexpr MenuOption OptionLessonFilterNone = 1U;
        static constexpr MenuOption OptionLessonFilterUncompleted = 2U;
        static constexpr MenuOption OptionLessonFilterInProgress = 3U;
        static constexpr MenuOption OptionLessonFilterCompleted = 4U;
        static constexpr MenuOption OptionGoToToolchainMenu = 5U;
        static constexpr MenuOption OptionGoToSettingsMenu = 6U;
        static constexpr MenuOption OptionForceCompleted = 7U;
        static constexpr MenuOption OptionResetNotCompleted = 8U;

        Application::Application &m_application; ///< Reference to application.
        std::string m_feedback{};                ///< Feedback text.
        bool m_isLesson{false};                  ///< Is a lesson flag.
        LessonFilter *m_filter{nullptr};         ///< Lesson filter.
        Core::Package::MetadataEntry &m_entry;   ///< Current metadata entry.
        std::vector<std::string> m_ancestors{};  ///< List of menu ancestors.
        std::string m_title{};                   ///< Title.
    };
}

#endif
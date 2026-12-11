# Guide

This guide aims to provide information to help users start using LCS console application.

## Introduction

This application has been developed with the mindset of a developer. I wanted to have the least discontinuity as possible while going through the different features offered by the application.

While it should work with other setups, I have developed and tested the LCS suite using VSCode, allowing me to have both consoles, code editor and tasks all at the same place.

The next steps will provide information with that in mind.

## Setup

Here is the following setup I currently use when running the application:

- IDE: [VSCode](https://code.visualstudio.com/)
  - [C/C++ Extension Pack](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools-extension-pack)
- Console: powershell (opened directly into vscode)
- Compiler: [MinGW-w64 via MSYS2](https://code.visualstudio.com/docs/cpp/config-mingw)

You will have to ensure that the console you are using can support ANSI escape codes since they are used to render colors.

<details>
  <img src=".assets/setup.png" alt="Setup" width="800">
</details>

## Menus

Every menu is composed of:

- One or more header(s) at the top, indicating useful information (e.g. current navigation location)
- One body composed of at least one section
- One footer at the bottom indicating which action can be performed.

<details>
  <img src=".assets/header-footer.png" alt="Header/Body/footer" width="800">
</details>

### Toolchains menu

When running the application for the first time, the toolchains menu will be displayed first.

This menu allows to:

- **Run the toolchains detection**, which will try to detect toolchains already installed on your computer by running their C++ compiler commands (e.g. g++ for GCC/MinGW).
- **Add** manually a toolchain by providing the path up to the C++ compiler executable (e.g. g++ for GCC/MinGW).

<details>
  <img src=".assets/first-menu.png" alt="First menu" width="800">
</details>

After adding at least one toolchain you will have the possibility to:

- **Select** a toolchain, that will be used to compile the exercise codes.
- **Remove** a toolchain from the list.

<details>
  <img src=".assets/toolchain-menu.png" alt="Toolchains menu" width="800">
</details>

### Main menu

The main menu allows to access the different major menus of the application:

- **Learn**: access the [lesson menu](#lesson-menu)
- **Toolchains**: access the [toolchains menu](#toolchains-menu)
- **Settings**: access the [settings menu](#settings-menu)
- **About**: access the [about menu](#about-menu)
- **Get new package version**: get the latest package (only shown when a new version is available)

<details>
  <img src=".assets/main-menu.png" alt="Main menu" width="800">
</details>

### Settings menu

<details>
  <img src=".assets/settings-menu.png" alt="Settings menu" width="800">
</details>

The settings menu allows to:

#### Lesson settings

- Show/hide exercises in the navigation
- Show/hide quizzes in the navigation
- Show/hide the links section in the navigation

#### Exercise settings

- Show/hide the notice section on the exercise menu
- Keep/erase the exercise files when leaving the corresponding exercise menu

#### Display settings

- Configure the maximum rendering width
- Configure the maximum number of lines per page

#### Editor settings

- Configure the path to the editor that must used when editing exercise code files

If none set, the default editor will be used. If none is currently set, it is possible that only the first exercise code file will be open because a prompt will ask you to choose which program to use.

### Lesson menu

The lesson menu is composed of:

- A lesson section that provides the information about the current topic studies. If the lesson exceed the maximum number of lines configured in the settings, it will be rendered on multiple pages (use left/right arrows to navigate among the pages)
- An optional quizzes section which list all the quizzes related to the current lesson
- An optional exercises section which list all the exercises related to the current lesson
- A configurable (show/hide) section which list useful links about the current lesson (when the cursor is on a link, press Enter to copy the link)

<details>
  <img src=".assets/lesson-menu.png" alt="Lesson menu" width="800">
</details>

*Note: Pressing from this menu *o* allows to access the [options menu](#options-menu).*

### Quiz menu

The quiz menu allows the user to test its knowledge about the studied lesson. On each screen of the quiz menu a question is asked and the user has to select the correct answer.

<details>
  <img src=".assets/quiz-menu.png" alt="Quiz menu" width="800">
</details>

At the end of the quiz, if at least one answer was incorrect, the user has the possibility to retry the quiz or to see the correct answer for the questions he failed.

<details>
  <img src=".assets/quiz-failed.png" alt="Quiz failed" width="800">
</details>

*Note: Pressing from this menu *o* allows to access the [options menu](#options-menu).*

### Exercise menu

The exercise menu allows the user to test its knowledge about the studied lesson with an actual code exercise. 

The menu is composed of:

- The exercise instructions. Those are usually duplicated into the actual code files of the exercise
- A configurable (show/hide) notice section, indicating where to find the exercise code files
- A status section, indicating the current status of the exercise
- A list of options to select:
  - **Test user code**: compile the exercise code and run it to check if it solves it
  - **Reset user code**: reset the opened code files to their original content 
  - **Show solution code**: after three failures, this options is shown, allowing the user to see the solution code of the exercise
  - **Next exercise/lesson**: navigate to the next exercise/lesson

<details>
  <img src=".assets/exercise-menu.png" alt="Exercise menu" width="800">
</details>

*Note: Pressing from this menu *o* allows to access the [options menu](#options-menu).*

### Options menu

The options menu provides a quick access to different features:

- **Lesson filtering**: on the current lesson menu, will filter depending on the progression state. By default it is set to None, .i.e no filtering.
- **Lessons state**: allows to force the current state of a lesson/quiz/exercise to Completed or Not completed. Can be useful if a topic is already known to avoid to have to do the quizzes and exercises (e.g. in case of a lost save).
- **Go to**: access the [Toolchains menu](#toolchains-menu) or the [Settings menu](#settings-menu).

## Plugin 

In order to ease the process of editing an exercise code file and then running the testing of the code, a plugin program called lcs-plugin has been developed.

```text
Usage: lcs-plugin <programPath> <event>
       programPath     Path to LCS application program
       event           Event to send LCS application program:
                        - 0: None
                        - 1: StartExerciseCheck
                        - 2: NextLesson
```

If you use VSCode, you can use the provided tasks.json to trigger the different events:

- **StartExerciseCheck**: has the same effect as selecting **Test user code** on an exercise menu. Avoid to have to click back into the console to start the check after every code modification.
- **NextLesson**: has the same effect as selecting **Next exercise/lesson** on an exercise menu. Avoid to have to click back into the console in case of consecutive exercises.
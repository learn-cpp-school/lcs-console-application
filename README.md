# LCS Console application

The console application for **Learn C++ School** (LCS) which intends to teach about C++ in an interactive way through lessons, quizzes and exercises.

![](.assets/readme.png)

It provides a lightweight, cross-platform interface for interacting with the LCS learning environment and serves as the reference application built on top of the [LCS Core](https://github.com/learn-cpp-school/lcs-core).

## Guide

A [guide](./GUIDE.md) is available to help getting started with the application.

## Features

* Interactive C++ learning environment
* Exercise, quiz and lesson navigation
* Progress tracking
* Settings and toolchains configuration
* Cross-platform console interface

## Architecture

The console application uses the **LCS Core** as its underlying engine.

```text
┌─────────────────────────┐
│ LCS Console application │
└────────────┬────────────┘
             │
             ▼
┌─────────────────────────┐
│         LCS Core        │
└────────────┬────────────┘
             │
             ▼
┌─────────────────────────┐
│       LCS Package       │
└─────────────────────────┘
```

The learning package itself is maintained separately from the application source code.

## Safety and transparency

This application compiles and executes C++ code locally on your computer.

* The project is open source, so you can inspect how code is prepared, compiled, and executed (look at Exercise::CheckUserSolution).
* During an exercise, compilation files are stored in a temporary directory next to the application executable and can be inspected. Automatic cleanup can be disabled in the settings.
* Official packages are cryptographically signed and verified by the application before being processed. The signing key is kept private to prevent unauthorized package from being distributed as official package.

Because compiled C++ code can execute arbitrary native operations, package from untrusted sources should be treated as untrusted code and inspected before execution.

## Submodules

This repository uses Git submodules for shared components.

After cloning the repository, initialize and fetch the submodules with:

```bash
git submodule update --init --recursive
```

## Building

The project uses CMake (3.20 minimum) and requires a C++23 comoiler. For example if using GCC and Ninja:

```bash
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build
```

VSCode tasks are provided to configure, build and run the project but require using GCC and Ninja.

## Supported platforms and toolchains

Currently only Windows and Linux binaries are built through the Github pipeline. It should be possible though to build locally under macOS.
Windows has been mostly used during the development and the tests, so you might have more issues with Linux and macOS.

It is currently possible to use GCC-like, Clang and MSVC toolchains for the exercises.
MinGW (GCC-like) has been mostly used during the development and the tests, so you might have more issues with Linux and macOS.

## Windows defender

When running this application on Windows, you may see a "Windows protected your PC" prompt from Microsoft Defender SmartScreen.

This occurs because the executable is currently unsigned (it does not carry a code-signing certificate from a trusted certificate authority). By default, Windows flags unsigned or newly distributed binaries as "unrecognized" until they establish reputation.

How to run it:

1. Click More info on the SmartScreen prompt.
2. Select Run anyway.

<details>
  <img src=".assets/windows-defender-alert.png" alt="Windows defender alert" width="500">
</details>

## Acknowledgments

- [modern-cpp-features from Anthony Calandra](https://github.com/AnthonyCalandra/modern-cpp-features) - github providing information about the features provided by each C++ version; has been used as a base material to construct many of the LCS lessons
- Christian Marx - whom has provided useful feedbacks during the pre-publish phase

## License

The **LCS Console application** is licensed under the PolyForm Noncommercial License 1.0.0.

Required Notice: Copyright (c) 2026 Sébastien Schutz (DevTigerart)

SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0

See [LICENSE](LICENSE) for the complete license text.

Copyright © 2026 Sébastien Schutz (DevTigerart).

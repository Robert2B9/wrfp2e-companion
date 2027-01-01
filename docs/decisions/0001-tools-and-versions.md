# 1. Tools and versions

Status: proposed in pull request 1. Approved when it is merged.

| Choice | Picked | Why | Instead of |
|---|---|---|---|
| Qt version | 6.8.3 | A version with long-term support; its browser build is tied to one known compiler version (Emscripten 3.1.56) | The newest Qt: more features we don't need, and it moves faster |
| Build system | CMake with presets | What Qt and most C++ projects use. A preset is one short name for a set of options | Visual Studio projects: Windows only |
| Tests | Catch2 3.16.1 | Tests read as sentences, so a rule and its page number can be the test's name | GoogleTest: as good, more ceremony |
| Libraries | CMake downloads them, pinned to an exact commit | The same code on every computer | vcpkg or Conan: worth it when we have more than a few |
| Style | clang-format and clang-tidy decide | No discussions about spaces in reviews | |

To change the Qt version: the `QT_VERSION` line in .github/workflows/ci.yml and the readme.

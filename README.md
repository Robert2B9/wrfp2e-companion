# WFRP 2e Companion

A private companion app for Warhammer Fantasy Roleplay, 2nd edition: character sheets with a history, a wiki where each character sees only what he knows, and a host on the GM's PC.

- **Design and decisions:** [docs/design.md](docs/design.md)
- **Status:** milestone 0, the foundation

Unofficial and for private use. This repo holds no text or tables from the rulebooks; the app gets those from a separate, private source.

## Try it

**Without building:** open the newest run under *Actions*, download `wfrp2e-companion-windows` at the bottom, unpack it and start `wfrp2e-companion.exe`. Windows may warn that the program is unknown, because it isn't signed. If it says that `VCRUNTIME140.dll` is missing, run `vc_redist.x64.exe` from the same folder first.

**Build it on Windows:**
1. Install Visual Studio with "Desktop development with C++", and Qt 6.8.3 for MSVC 2022 64-bit with Qt's own installer.
2. In "x64 Native Tools Command Prompt", in this folder (change the path if Qt is somewhere else):

```
set CMAKE_PREFIX_PATH=C:\Qt\6.8.3\msvc2022_64
set PATH=%CMAKE_PREFIX_PATH%\bin;%PATH%
cmake --preset windows
cmake --build --preset windows
ctest --preset windows
build\windows\src\ui\Release\wfrp2e-companion.exe
```

**Only the rules, without Qt:** `cmake --preset core`, then `cmake --build --preset core` and `ctest --preset core`. Needs Ninja.

## Where things are

| Folder | What |
|---|---|
| `src/domain` | The rules of the game. Knows nothing about screens, files or network |
| `src/application` | What the app can do, and what it needs from outside |
| `src/ui` | Screens (QML) and their controllers |
| `tests` | One folder for each layer |
| `docs` | Design and decisions |

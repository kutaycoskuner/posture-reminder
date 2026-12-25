# Building and running Posture Reminder

| System | Status |
|---|---|
| Windows 10 (MSYS2 CLANG64) | tested |
| Linux | not tested yet |
| macOS | not tested yet |

`scripts/tasks.py` does the work on every system. Without a task it only prints its help.

| Command | What it does |
|---|---|
| `python scripts/tasks.py --build` | compiles the debug version; finds Qt and the compiler first if needed |
| `python scripts/tasks.py --test` | builds, then runs the tests |
| `python scripts/tasks.py --run` | builds, then starts the app; the terminal waits until you quit it from the tray |
| `python scripts/tasks.py --deploy` | makes a release version in `dist/` that runs without the build tools |
| `python scripts/tasks.py --installer` | the same, plus the setup `.exe`, `.dmg` or `.AppImage` |

On Linux and macOS, type `python3` instead of `python`.

## Windows

### 1. Install the tools

1. Install [MSYS2](https://www.msys2.org/) to the default folder, `C:\msys64`.
2. From the Start menu, open **MSYS2 CLANG64** and install the compiler, the build tools and Qt. `pacman` is MSYS2's package manager; `-S` installs, `--needed` skips what you already have:
   ```bash
   pacman -S --needed mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-cmake mingw-w64-clang-x86_64-ninja mingw-w64-clang-x86_64-qt6-base mingw-w64-clang-x86_64-qt6-tools
   ```
   `qt6-tools` is only needed for `--deploy` and `--installer`.
3. Install [Python](https://www.python.org/downloads/) 3.9 or newer.
4. Only for `--installer`: install Inno Setup, which turns a folder into a setup program. In PowerShell:
   ```powershell
   winget install JRSoftware.InnoSetup
   ```

The remaining commands run in PowerShell, in the project folder. They need `cmake` on the PATH: `cmake --version` should print 3.21 or newer. If it doesn't, install it with `winget install Kitware.CMake` and open a new PowerShell.

### 2. Create your build settings (once)

Git ignores this copy. If MSYS2 isn't in `C:\msys64`, change `MSYS2_ENV` in it.

```powershell
Copy-Item CMakeUserPresets.json.example CMakeUserPresets.json
```

### 3. Build and test

It should end with `100% tests passed`:

```powershell
python scripts/tasks.py --test
```

### 4. Make the packages

```powershell
python scripts/tasks.py --installer
```

It ends with an `=== INSTALLER ===` block and leaves in `dist/`:

- `posture-reminder-<version>-win-x64-portable/` and the same as `.zip`: runs from any folder
- `posture-reminder-<version>-win-x64-setup.exe`: installs to `%LOCALAPPDATA%\Programs\Posture Reminder` without admin rights, adds a Start menu entry and an uninstaller

Use one of these for daily use, not the `.exe` in `build/`: that one only finds Qt when started through `--run`, so **Start at login** doesn't work with it. Every `--deploy` replaces the folder in `dist/`, so copy the portable version somewhere else first.

Uninstalling removes the start at login too, but keeps your settings in `%LOCALAPPDATA%\posture-reminder`.

## Linux (not tested yet)

Needs Qt 6.5 or newer (Ubuntu 25.04+, current Fedora). CMake finds Qt by itself, so skip `CMakeUserPresets.json`.

```bash
# Ubuntu / Debian
sudo apt install g++ cmake ninja-build qt6-base-dev python3
# Fedora
sudo dnf install gcc-c++ cmake ninja-build qt6-qtbase-devel python3
```

```bash
python3 scripts/tasks.py --test
python3 scripts/tasks.py --run
```

### Linux AppImage

An AppImage is one file that holds the app and its Qt. `--installer` makes it with [linuxdeploy](https://github.com/linuxdeploy/linuxdeploy) and its [Qt plugin](https://github.com/linuxdeploy/linuxdeploy-plugin-qt); both must be executable and on your PATH. The release workflow below shows the exact steps.

## macOS (not tested yet)

Install the Xcode command line tools with `xcode-select --install`, then with [Homebrew](https://brew.sh/):

```bash
brew install qt cmake ninja python
```

The `--test`, `--run` and `--installer` commands are the same as on Linux; `--installer` makes a `.dmg`. The app is signed without an Apple account, so on the first start macOS blocks it until you click **Open Anyway** in **System Settings > Privacy & Security**.

## On GitHub

- `.github/workflows/build.yml`: every push and pull request is built and tested on Windows.
- `.github/workflows/release.yml`: builds the packages for all three systems.
    - **to try it:** on GitHub, **Actions > release > Run workflow**; the finished run lists the files under **Artifacts**
    - **to publish a version:** push a tag that matches `VERSION` in `CMakeLists.txt`. The files then appear as a GitHub release; a tag that doesn't match stops the run:
      ```bash
      git tag v0.11.1
      git push origin v0.11.1
      ```
- **Website:** the `gh-pages` branch, checked out in `.pages/`. Its download buttons find the newest release by themselves; see the README on that branch.

### Changing the version

1. `CMakeLists.txt`: `VERSION` (the app, its packages and the `.exe` details read it from there)
2. `README.md`: the version badge
3. the git tag, when you publish

## Troubleshooting

- `Could not find a package configuration file provided by "Qt6"`
    - Windows: check `MSYS2_ENV` in `CMakeUserPresets.json` and that `qt6-base` is installed
    - macOS: run `export CMAKE_PREFIX_PATH="$(brew --prefix qt)"` first
    - then delete the preset's folder in `build/` and build again
- On Windows Qt isn't found and the output shows `cmake --preset debug` instead of `dev-debug`: `CMakeUserPresets.json` is missing (Windows step 2)
- `can't replace ...`: the app is running from `dist/`; quit it from the tray

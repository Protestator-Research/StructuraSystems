# StructuraSystems

## Motivation

This system is a test platform for the SysMLv2 Library we are currently developing. Also the digital twin development shoould be supported to have a seperation between the individual software.

This Software part will be further extended with additional features. Stay tuned!

## Features

The desktop app is a Qt Quick / Material Design application (light, dark or system theme).

- **Start page**: shown while no project is open; quick actions (open folder or files, new project), the recent projects (folders, files and online projects) and a Quickstart document that is also reachable with Help in the navigation rail.
- **Explorer**: projects of the working folder (`.md`, `.sysml`, `.kerml`, ...) with a live filter; double-click or Enter opens a project.
- **Online**: connect to a SysML v2 server, browse, open, commit and create online projects; upload local projects.
- **Digital twins**: wizard that creates a digital twin from selected elements of an online project.
- **Card editor**: documents are lists of element cards (Markdown, YAML, SysMLv2, KerML) with syntax highlighting, inline editing, reordering, insertion and deletion.
- **Mermaid**: Mermaid cards (```` ```mermaid ```` in Markdown files) show sequence, class, state and entity relationship diagrams and flowcharts and mark their errors; other Mermaid diagram types are shown as text for now.
- **Problems**: F5 parses the current document; findings are listed in a resizable sheet, click one to jump to its card. Long messages are shown in a tooltip and can be copied via the context menu.
- **Quit protection**: unsaved documents are listed before the application closes.
- Window size, position, side panel and last destination are remembered between sessions.

| Shortcut | Action |
| --- | --- |
| Ctrl+O | Open folder |
| Ctrl+Shift+O | Open files |
| Ctrl+N | New project |
| Ctrl+S | Save current document (local files) |
| F5 | Parse and check current document |
| Ctrl+W | Close current document |
| Ctrl+, | Settings |
| Alt+F4 (Windows), Ctrl+Q (Linux, macOS) | Quit |
| Ctrl+Enter / Esc | Apply / cancel editing of a card |

## Licensing

This software is licensed under the GPL v3, allowing a free and open source editing of the code. We want to offer you the option to use this libary also for commercial project. This will be done in a later step, since we are currelty developing this from the ground up.

## Build

Dependencies are managed with [Conan 2](https://conan.io/); a C++20 compiler and CMake are required.

```
git clone <repository-url> && cd StructuraSystems
conan install . --build missing -s build_type=Debug
source build/Debug/generators/conanrun.sh   # Qt tools (qmlimportscanner, ...) need the Conan libraries
cmake --preset conan-debug
cmake --build --preset conan-debug
```

Notes:

- On Linux the recipe builds Qt (6.11) from source with `qtdeclarative` and `qtshadertools`, which the Qt Quick UI needs. **The first build takes a long time**; later builds use the Conan cache.
- The generated environment (`source build/Debug/generators/conanrun.sh`) is required for configuring, building and running: the Qt host tools and the app are linked against shared Conan libraries (e.g. ICU).
- The password is stored in the OS keychain via [QtKeychain](https://github.com/frankosterfeld/qtkeychain) (fetched by CMake at configure time, so the first configure needs network access). It uses the Credential Manager on Windows and the Keychain on macOS. **On Linux `libsecret-1-dev` (e.g. `sudo apt install libsecret-1-dev`) and D-Bus are required** (the Conan recipe builds Qt with `with_dbus`, which pulls in the D-Bus library), and a running Secret Service (GNOME Keyring, KWallet) at runtime.
- Servers with a certificate that is not officially valid (e.g. self-signed): the application checks the certificate of an `https://` server with a TLS handshake before any credentials are sent, and shows it in a dialog. The SHA-256 fingerprint of the certificate the user trusts is stored with the remote (`REMOTES/<id>/CERTIFICATE_SHA256`) and discarded when the address changes to another server or the remote is removed; only this exact certificate is accepted afterwards (no automatic login if it changes). A server whose certificate is valid needs none. The checks are made by the sysmllib (`checkServerCertificate`, `performHttpRequest`, since 2612.1), which needs OpenSSL. `http://` addresses are unchanged.
- File and folder dialogs are the system's own: always on Windows and macOS, on Linux through xdg-desktop-portal (needs `xdg-desktop-portal` and a backend for the desktop, which GNOME and KDE install by default). The application selects Qt's `xdgdesktopportal` platform theme itself and ignores `QT_QPA_PLATFORMTHEME`; start it with `-platformtheme <name>` to choose another theme. If no portal is running when the application starts, the built-in Qt Quick dialog is used.
- The sources are compiled with `-Wall -Wextra -Wpedantic -Werror`.

## Run

```
source build/Debug/generators/conanrun.sh
./build/Debug/out/StructuraSystems
```

On first start the working directory defaults to your documents folder; change it, the server address and the theme in the settings. Settings are stored with `QSettings` (organisation "Protestator-Research", application "Structura Systems"), the working directory below `[WORKSPACE]`, window state below `[Window]`. Settings of the former organisation "Working Group Cyber Physical Systems" are copied automatically on the first start (existing values are kept) and then removed from the old location; a stored plaintext password is moved to the OS keychain when it is first needed.

## Packaging / Release

The installed tree is self-contained: the program, the Qt plugins and QML modules, the shared libraries of all Conan packages (everything that comes from the Conan cache, never system libraries), `qt.conf` and the licenses. It is assembled by `packaging/Packaging.cmake` and `packaging/DeployRuntime.cmake.in` (an own deploy step instead of `windeployqt` / `macdeployqt`, because the Qt CMake config generated by Conan is incomplete). The version comes from `STRUCTURA_VERSION` in `CMakeLists.txt` (default `2612.1.0`); `conan build . --version=<major>.<minor>.<patch>` overrides it, other values such as `--version=wip` keep the default. The application icons are generated at configure time from `packaging/icons/app-icon-dark.png` by `packaging/make_icons.py` (needs Python with [Pillow](https://pypi.org/project/pillow/)); without Python or Pillow the build still works, with a warning; then only the icon of the executable / installer, the `.icns` and the Linux icons are missing, the window icon is embedded and always present. The installers and the executable use the dark variant of the icon, the window icon at runtime (both variants are embedded via `packaging/icons/appicon.qrc`) follows the theme of the application (not on macOS, where the Dock icon stays the bundle icon). The Python interpreter is searched in `PATH` on every configure; select another one with `-DSTRUCTURA_PYTHON=<python with Pillow>`.

Local packaging (Release build, Conan environment as above):

```
conan build . -s build_type=Release --build=missing [--version=2612.1.0]

# Windows (needs NSIS, the build folder is "build")
cd build && cpack -G NSIS -C Release

# macOS (DMG, ad-hoc signed app bundle, the build folder is "build/Release")
cd build/Release && cpack -G DragNDrop

# Linux (the build folder is "build/Release")
cd build/Release && cpack -G DEB                       # installs to /opt/StructuraSystems, needs dpkg-dev
cmake --install . --prefix /tmp/structura-tree          # AppImage: needs appimagetool in PATH
sh ../../packaging/linux/build-appimage.sh /tmp/structura-tree 2612.1.0 .
```

Release flow (`.github/workflows/release.yml`): push a branch named `v<major>.<minor>.<patch>` (e.g. `v2612.1.0`). The workflow builds the NSIS installer (Windows), the DMG (macOS, Apple Silicon) and the DEB and AppImage (Linux) and attaches them to a **draft release** with the tag name `2612.1.0` (without the `v`, so the tag does not clash with the branch name). Each further push to the branch replaces the installers of the draft. Publish the draft on GitHub when the version is final; GitHub creates the tag then. Other branches starting with `v` fail the first job with a message. The workflow can also be started by hand (`workflow_dispatch`): it builds the installers without creating a release and can optionally upload the Conan packages it built to the Artifactory.

Notes:

- The first run builds Qt and other packages from source if the Artifactory has no binaries for the runner, which can take hours; uploading the packages once (option of the manual run) avoids that.
- The installers are **not signed**: Windows shows a SmartScreen warning, macOS Gatekeeper blocks the downloaded app (open it with a right click once).
- The Linux packages are built on Ubuntu 24.04 (glibc 2.39) and run on Ubuntu 24.04 / Debian 13 and newer, not on Debian 12.
- The installers contain the Material Symbols icons (Apache License 2.0) and the Roboto and Roboto Mono fonts (SIL Open Font License 1.1); the licence texts are installed with the third-party licences.

## Project structure

```
stucturasystems/
  src/main.cpp                     application entry, loads the QML module
  src/ViewModels/                  C++ view models exposed to QML
    AppController                  singleton: projects, open documents, server connection, background jobs
    DocumentModel                  elements of one document (cards)
    OpenDocumentsModel             open documents (tabs)
    ProblemListModel               parser findings
    ProjectFilterModel             filter proxy for the project lists
    SettingsController             settings as QML properties
    SysMLHighlighter               syntax highlighting for the editors
  src/Models/                      data models, settings storage, parsers (Markdown, SysML)
  src/Services/                    backend communication, digital twin entities
  qml/Main.qml                     window, shortcuts, layout
  qml/Theme.qml                    colours, metrics and icon locations (singleton)
  qml/components/                  reusable controls (navigation rail, lists, dialog footer, ...)
  qml/views/                       explorer, online and twin panes, editor, element cards, problems sheet
  qml/dialogs/                     settings, new project, commit, wizard, quit, about, ...
  fonts/                           Roboto and Roboto Mono (bundled font files)
  icons/                           Material Symbols (SVG sources, rendered PNGs, Symbols.qrc)
```

## Icons

The icons are [Material Symbols](https://fonts.google.com/icons) by Google (Outlined, Apache License 2.0, licence text in `stucturasystems/icons/symbols/LICENSE`). The SVG sources are in `stucturasystems/icons/symbols/svg`; `packaging/make_symbols.py` renders them to white 192 px PNGs in `stucturasystems/icons/symbols/png` and writes `stucturasystems/icons/Symbols.qrc` (needs `rsvg-convert`). The PNGs and the `.qrc` are part of the repository, so a normal build needs neither the script nor `rsvg-convert`. The icons are tinted at run time by `qml/components/Icon.qml` and Qt Quick Controls. The fonts are Roboto and, for code, Roboto Mono (both SIL Open Font License 1.1), bundled from `stucturasystems/fonts`.
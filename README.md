# Applet Package Layout
```bash
org.kpaul037.splashconfig/
├── CMakeLists.txt
├── metadata.json                  # KPackageStructure: "Plasma/Applet", X-Plasma-API-Minimum-Version: "6.0"
└── package/
    └── contents/
        ├── config/
        │   └── main.xml           # Persistent config schema (read via Plasmoid.configuration)
        └── ui/
            ├── main.qml           # Root PlasmoidItem (compact panel icon + full popup view)
            └── configGeneral.qml  # Settings UI using KCM.SimpleKCM
```

# Project Layout
```bash
splash-config-applet/
├── CMakeLists.txt
├── package/
│   ├── metadata.json
│   └── contents/
│       └── ui/
│           └── main.qml
└── src/
    ├── CMakeLists.txt
    ├── splashgenerator.h
    └── splashgenerator.cpp
```

src/CMakeLists.txt handles creating the "C++ QML plugin" that's dynamically loaded at runtime. The plugin is actually a "shared library" file (.so) that contains several Qt-related libraries.

Packages requried to be installed to ensure CMake can run:
```bash
sudo dnf install cmake extra-cmake-modules qt6-qtbase-devel qt6-qtdeclarative-devel libplasma-devel kf6-kpackage-devel kf6-ki18n-devel kf6-kcoreaddons-devel kf6-kconfig-devel kf6-kirigami-devel
```


## Running it in Plasmoid Viewer

1. Configure and build the QML module and applet:
```bash
cmake -B build -S splash-config-applet
cmake --build build -j
```

2. Install the QML module and applet into the system Plasma directories:
```bash
sudo cmake --install build
```

3. Finally, to launch the plasmoid viewer:
```bash
plasmoidviewer -a org.kpaul037.customsplash
```
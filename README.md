# SpartanHero

## Migration Note

This repository is being transferred from GitLab to GitHub in a single push for easier access and visibility.

SpartanHero is a C++ rhythm-style game built with wxWidgets. The project is organized into a reusable game library (`GameLib`), a desktop app executable (`Project1`), and GoogleTest-based unit tests (`Tests_run`).

- wxWidgets desktop application entry point in `main.cpp`
- Core gameplay systems in `GameLib/` (game state, tracks, notes, sound, scoring, level loading)
- XML-based level files in `levels/`
- Automated tests in `Tests/` using GoogleTest
- CMake-based build with external dependencies fetched automatically

## What's Used

- C++17
- CMake 3.20+
- wxWidgets (`core`, `base`, `xrc`, `html`, `xml`)
- GoogleTest (fetched by CMake)
- miniaudio (fetched by CMake)


## Project Layout

```text
.
|- CMakeLists.txt          # Root build configuration
|- main.cpp                # Application entry point
|- GameApp.*               # wxWidgets app bootstrap
|- GameLib/                # Core game library
|- levels/                 # XML level definitions
|- Tests/                  # Unit tests
`- Doxyfile.doxy           # Doxygen configuration
```

## Credits

### Development Team

- Aashish Harishchandre
- Elijah Gleckler
- Noah Austad
- Eli Asmar
- Shahaab Ali

### Resource Repositories

- `charles-owen/spartanhero-resources`
- `sink1848/Spartan-hero-lvl3`

# Spark Build: rules for every contributor, human or AI

Spark Build is a standalone program for buildings (BIM) and architecture, on the desktop and on tablets. It is made from the modules of Spark Designer, whose repository is SPARK3D, and belongs to the same family as Spark Designer, Spark Vault and Spark Assembler (repository Instructor).

## Where things belong

| Path | Purpose |
| --- | --- |
| `external/SPARK3D` | Git submodule with everything that the programs share: geometry, buildings, drawings, view, windows, tablet. Its own `CLAUDE.md` holds there |
| `app` | The program: start (`src/main.cpp`), identity (`src/identity.cpp`), texts with the right name (`src/wording.cpp`), icons, and the manual |
| `android` | Manifest and icon of the Android app. The rest comes from `external/SPARK3D/android` |
| `cmake/Install.cmake`, `packaging`, `scripts` | Installers, icons, and the picture of the startup screen (`scripts/startup_pictures`) |
| `tests` | Tests of what is in this repository |

1. **Never copy code from SPARK3D.** A change of the Building tab, of the tablet interface or of a calculation goes into the SPARK3D repository, and both programs have it. Then move the submodule to a commit that is on GitHub.
2. **What differs between the programs** goes through a few places in SPARK3D: `shell::ProgramSetup`, `help::ProgramFacts` and `icons::UseProgramPictures`. Add a field there instead of asking for the name of the program.
3. **Files stay the same.** Buildings are kept in ordinary `.SPARK` documents, so that every program of the family opens them.

## Rules

- C++20 without extensions. Warnings are errors. Files up to 500 lines, functions up to 60. Format with `clang-format` 18.
- Every feature and correction has a GoogleTest test.
- **The manual** (`app/manual/manual.md`) has its own chapters, and takes the others from SPARK3D's manual: `{chapter id}` a chapter, `{chapter id -other}` without one of its sections, `{include id}` a single section. Every button needs a section, which a test checks. A change of a screen changes the manual in the same commit.
- **Names:** texts of the shared windows say "Spark Designer", and `InOwnWords` puts the name of this program there. Kinds of files, such as "Spark Designer Documents", and lists that name several programs keep theirs.
- **Version:** Year.Month.Build, the same in all Spark programs, such as 2027.1.1 for the first build of January 2027 and 2027.2.1 for the first of February, without a zero in front of the month. Raise it in `CMakeLists.txt` before each build that people get, and use it for `SPARK_BUILD_RELEASE` and `--tag`, with a `v` in front.
- **Icons:** change `scripts/make_icons.py`, not the files, and run it with `--all`.
- **License:** GPL-3.0-only, because SPARK3D and some of its libraries are. Instructor must stay usable as a closed-source product, so nothing from here goes into it. It is only started as a program.
- **No vendoring:** libraries come from SPARK3D's `vcpkg.json`, tools from its `tools-manifest.json`.
- **No personal details** in source, commits, pictures or packages. `python3 external/SPARK3D/scripts/check_personal_info.py` checks packages.
- **Never start GitHub Actions runs.** Builds, tests and releases run on the project's own computers. Publishing a release needs the owner's approval each time.

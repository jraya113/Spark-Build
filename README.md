# Spark Build

Spark Build is a program for buildings (BIM) and architecture. You plan walls, floors, roofs, stairs, structure and services in 3D, check the building, draw it on paper, make pictures of it, and exchange it with other programs as IFC.

It is a program of its own for Windows and Linux, with a layout for tablets, and an app for Android tablets. It also works together with its sister programs:

| Program | How it works with Spark Build |
| --- | --- |
| [Spark Designer](https://github.com/jraya113/SPARK3D) | Opens the same `.SPARK` files and has the Building tab too. Each program opens the document in the other one |
| Spark Vault | Opens `.SPARK` and `.ifc` files in Spark Build. The Spark Vault tab and **Work Together** use the same vaults |
| [Spark Assembler](https://github.com/jraya113/Instructor), for assembly instructions | Gets the building as a STEP file with one click |

None of them has to be installed.

## How it is made

Spark Build is written in C++20 and uses Open CASCADE, VTK, Qt 6, Gmsh, CalculiX, SolveSpace and the other open source software that its About window lists.

The Building environment, the 3D view, the windows, the tablet interface and the calculations are modules of Spark Designer. This repository has its repository, SPARK3D, as a Git submodule in `external/SPARK3D` and copies nothing from it, so a correction there arrives here with a new version of the submodule. Here is only what makes the program Spark Build: its start, name, logo, manual, installers and tests.

## Build it

You need CMake 3.28, Ninja, a C++20 compiler and [vcpkg](https://vcpkg.io) with `VCPKG_ROOT` set. Its [README](https://github.com/jraya113/SPARK3D#readme) lists the packages that Linux needs. The first build takes some hours, because vcpkg builds the libraries.

```
git clone --recurse-submodules https://github.com/jraya113/Spark-Build
cd Spark-Build
cmake --preset linux-gcc-release        # or windows-msvc-release, in a prompt for x64 of Visual Studio
cmake --build --preset linux-gcc-release --target spark3d_ext_libslvs
cmake --preset linux-gcc-release        # again, because it now finds the solver for sketches
cmake --build --preset linux-gcc-release
ctest --preset linux-gcc-release
```

`external/SPARK3D/scripts/setup_tools.sh` (or `.ps1`) gets CalculiX and the other tools that are not libraries. The program is `SparkBuild` in `build/<preset>/external/SPARK3D/ui/shell`, beside the programs that it starts. Try `SparkBuild --tablet` for the layout of the tablet.

**Installers:** `cmake --install build/<preset> --component SparkBuild --prefix package/SparkBuild`, then `scripts/package.py`, which says how to use it. `scripts/test_linux_package.sh` tries the package for Linux in a clean container.

**Android:** the preset `android-arm64-release` needs the same things as the Android app of Spark Designer. In a new build folder, build the target `spark3d_ext_libslvs` first and configure again, or sketches are left out. Then `spark_build_app_make_apk` makes the app.

## License

GPL-3.0-only, like Spark Designer. See [LICENSE](LICENSE).

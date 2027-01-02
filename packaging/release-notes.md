**Early review version, and the first one of Spark Build. It is for trying out and can have bugs, so keep copies of your work.**

Spark Build is a program for buildings: plan them in 3D, check them, draw them on paper, and exchange them with other programs as IFC. It works alone, or together with Spark Designer, Spark Vault and Spark Assembler.

## Download

| For | Processor | Kind of file | File |
| --- | --- | --- | --- |
| Windows 10 or 11 | Intel or AMD, 64-bit (x64) | Setup (.exe) | `Spark-Build-v2027.1.1-windows-x64-setup.exe` |
| Linux Mint 22, Ubuntu 24.04, Debian 13, or newer | Intel or AMD, 64-bit (x64) | Package (.deb) | `Spark-Build-v2027.1.1-linux-x64.deb` |

There is no download for other Linux systems, Android, Windows on ARM or Mac yet.

## Install

**Windows:**

1. Start `Spark-Build-v2027.1.1-windows-x64-setup.exe` and follow its steps. It needs no administrator rights.
   - The setup is not signed, so Windows may show "Windows protected your PC". Choose **More info**, then **Run anyway**.
   - If Microsoft's Visual C++ runtime is missing, the setup offers to download it from Microsoft.
2. Start Spark Build from the Start menu. **File > New Building** has examples to look around in, and **F1** opens the manual.

To remove it, use **Installed apps** in the Windows settings. Your files stay.

**Linux Mint, Ubuntu, Debian:** double-click the `.deb` file and choose **Install Package**, or run this in the folder of the file:

```
sudo apt install ./Spark-Build-v2027.1.1-linux-x64.deb
```

The package is not signed, so your system may warn you. Then start Spark Build from the menu. To remove it: `sudo apt remove spark-build`.

**Checking a download:** GitHub shows the SHA-256 checksum of each file in the list below.

## What is in it

- **The Building tab of Spark Designer**, with walls, floors, roofs, stairs, structure and services, and with checks, collisions, schedules and drawings.
- **IFC files** open with a double-click or **File > Open**, unless another program already opens them.
- **Tablet mode** for the building site, with large buttons for fingers and a pen. The button at the top right or **Ctrl+Shift+T** switches to it.
- **Open in another program** hands a building to Spark Designer, and **Open in Spark Assembler** hands it over for work instructions.
- **The same files as Spark Designer:** buildings are kept in `.SPARK` documents, and both programs open them.
- **A manual of its own**, and an About window that lists all open source software in it.

## Good to know

- The program was tested on Windows and Linux with an example building. The setup for Windows itself was not tested yet, and Tablet mode was not tried on a real tablet.
- All checks and calculations are first estimates and no proof for a building permit.
- It does not look for new versions by itself. They appear on this page.

## License

Spark Build is free software under the GNU General Public License, version 3. The license texts of Spark Build and of the open source software it uses are in the download. The source code of this version is [here](https://github.com/jraya113/Spark-Build/tree/c1cf6c7ea0c5278ed8c1f10a7e3ec1234d70f885), with the modules of Spark Designer [here](https://github.com/jraya113/SPARK3D/tree/3f131520824d4e47f67b14ebbee04c61f2230a09). CalculiX, which calculates the stress in buildings, is in the download as a program of its own. Its source code is [here for Windows](https://github.com/jraya113/SPARK3D/releases/tag/calculix-2.24.0-spark3d.1) and [here for Linux](https://github.com/jraya113/SPARK3D/releases/tag/calculix-2.24.0-spark3d.1-linux).

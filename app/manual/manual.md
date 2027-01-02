# Spark Build user manual {#start}

Spark Build is a program for buildings. You plan walls, floors, roofs, stairs, structure and services in 3D, check the building, draw it on paper, and exchange it with other programs as IFC. This is called building information modeling, or BIM: each part knows what it is, what it is made of and which level it belongs to.

New here? Start with [your first building](#first-building). Everything about buildings is in [Building tab](#building).

Spark Build belongs to the same family as {designer}, Spark Vault and {instructor}, and [works with them](#family). It also runs alone.

Lengths are in millimeters and angles in degrees, unless a field shows another unit. A document can also use [inches](#unitsButton).

**Find help while you work:** rest the mouse on an icon to see what it does, then click **Open in the manual** for more. In Tablet mode, press and hold an icon. **F1** opens this manual, at the command whose description is showing.

![Spark Build with an example building: the Building tab at the top, the office building in the middle, and the levels with their parts at the right.](images/spark-build-window.png)

## Getting started

### Install and start the program {#start-program}

See [what your computer needs](#computer) first. Spark Build needs no other program. When {designer}, Spark Vault or {instructor} is installed too, they find each other.

**On Windows 10 or 11:**

1. Open the file that starts with `Spark-Build` and ends in `-setup.exe`. If Windows shows "Windows protected your PC", choose **More info** and then **Run anyway**. This appears because the program is not signed.
2. Follow the steps. It needs no administrator rights. If the free Visual C++ runtime from Microsoft is missing, choose **Yes** to download and install it.
3. Start Spark Build from the Start menu.

**On Linux:** install the `.deb`, `.rpm` or `.pkg.tar.zst` file that fits your system and start Spark Build from the menu. The `.AppImage` file runs without installing: allow it to be executed, then double-click it.

**On an Android tablet:** open the `.apk` file that starts with `Spark-Build`. It starts in [Tablet mode](#tablet).

A double-click on an IFC file opens it in Spark Build, unless another program already opens these files. Files that end in `.SPARK` open in {designer} when that is installed.

To remove Spark Build on Windows, open **Settings > Apps > Installed apps**. Your files stay.

### What your computer needs {#computer}

These numbers are estimates. They were not tested on different computers.

| | Minimum | Recommended |
| --- | --- | --- |
| System, 64-bit | Windows 10 or Ubuntu 24.04 | Windows 11 |
| Processor | 4 cores | 8 cores |
| Memory | 8 GB | 32 GB |
| Graphics | Built into the processor, with OpenGL 3.2 | Separate card with 6 to 8 GB |
| Storage | SSD with 10 GB free | SSD with 512 GB |
| Tablet | Android 9, 64-bit, with a screen for two hands | Android 13 with 8 GB of memory and a pen |

### Your first building {#first-building}

1. Click **Building** on the [Home page](#home), or choose **File > New Building**. Choose **Empty levels**, or an example to look around in.
2. Click [Plan View](#buildingPlanButton) to look at the lowest level from above.
3. Click [Wall](#buildingWallButton) and click the corners of the house in the view. Type a **Next length** for an exact wall. Press Esc to end the line.
4. Click [Door or Window](#openingButton) and click the walls where they belong.
5. Click [Floor, Roof or Room](#floorButton) for the floor, and [Sloped Roof](#slopedRoofButton) for the roof.
6. Click [Check](#checkBuildingButton) to find mistakes, such as a door that is too narrow.
7. Click [Building Drawing](#buildingDrawingButton) for the plans, the sides and the sections on paper.
8. Save the document. For other programs, click [Save Building As](#saveBuildingButton) and choose IFC.

### Open a building from another program {#open-ifc}

Choose **File > Open** and pick an IFC file, for example from Revit, Archicad or Vectorworks. It opens as a document of its own. Spark Build lists what it could not read.

To see the building of somebody else beside yours without changing it, use [Linked Buildings](#linkedBuildingsButton).

### On the building site {#field}

Tablet mode shows the same building with large buttons for fingers and a pen. Tap the button at the top right, or press **Ctrl+Shift+T**. On an Android tablet, it is always on.

![Spark Build in Tablet mode, with the menu for buildings open.](images/spark-build-tablet.png)

Tap **Building**. The commands for the site are together under **On Site**:

- [Issues](#buildingIssuesButton) writes down what is wrong, with the selected parts, the view and a picture. Others open the list as a BCF file in their own program.
- [Check](#checkBuildingButton) and [Compare](#compareBuildingButton) show faults, and what changed since the last plan.
- [Plan View](#buildingPlanButton) shows one level from above, and [Show](#showBuildingButton) hides levels and trades that are in the way.
- [Measure](#measureButton) gives the distance between two places that you tap.

**Before you go:** save the document on the tablet, because a building site often has no network. With [Spark Vault](#pdm-tablet), check it out first. Check it in when you are back.

**Several people at once:** share the building with [Work Together](#workTogetherButton). Everyone synchronizes when there is a network.

## Spark Build and its sister programs {#family}

| Program | What it is for | How it works with Spark Build |
| --- | --- | --- |
| {designer} | Parts, machines, sheet metal and simulations | Opens the same `.SPARK` files, and has the Building tab too. [Open in {designer}](#openInOtherButton) hands the building over |
| Spark Vault | Keeps every version of your files, alone or with a team | Opens `.SPARK` and `.ifc` files in Spark Build. The [Spark Vault tab](#pdm) does the same from inside |
| {instructor} | Step-by-step work instructions | [Open in {instructor}](#openBuildingInInstructorButton) hands it the building as STEP |

None of them is needed. When a program is not installed, its command says so.

Spark Build and {designer} on the same computer share their settings, such as the colors, the units and the keys.

{chapter building}

{chapter window}

{chapter tablet}

{chapter drawings render presentation files -updates pdm -spark-vault-app -pdm-phone}

{chapter view-tab sketching modeling history browser assemblies design sheet-metal checks annotate}

{chapter manage tools addons environments simulate electronics motion cam aircraft rockets}

{chapter shortcuts problems limits}

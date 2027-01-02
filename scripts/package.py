#!/usr/bin/env python3
"""Makes an installer of Spark Build from the folder that `cmake --install --component SparkBuild` filled.

    python scripts/package.py windows package/SparkBuild SparkBuild-setup.exe --tag v2027.1.1 --runtime 14.50
    python scripts/package.py linux package/SparkBuild SparkBuild.deb --tag v2027.1.1

On Linux, the ending of the last file says which package it makes: .deb, .rpm, .pkg.tar.zst or .AppImage.
The script of SPARK3D does the work. What it needs is described there, in external/SPARK3D/scripts/make_installer.py.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "external" / "SPARK3D" / "scripts"))
import make_installer  # noqa: E402

APP = make_installer.App(
    "spark-build", "Spark Build", "SparkBuild", "icon", "setup-side.bmp", "setup.nsi", "spark-build-mime.xml",
    "graphics", "Building design (BIM) and architecture",
    " Spark Build plans buildings in 3D, draws them on paper, checks them,\n"
    " makes pictures of them and exchanges them with other programs as IFC.\n",
    folder=ROOT / "packaging", homepage="https://github.com/jraya113/Spark-Build")


def project_version():
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    return re.search(r"^ *VERSION +(\d+\.\d+\.\d+) *$", text, re.M).group(1)


def main():
    make_installer.APPS[APP.package] = APP
    make_installer.project_version = project_version
    sys.argv += ["--app", APP.package]
    make_installer.main()


if __name__ == "__main__":
    main()

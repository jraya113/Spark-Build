"""Tests the files that installers are made from, and scripts/package.py."""

import os
import re
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
import package  # noqa: E402

sys.path.insert(0, str(ROOT / "external" / "SPARK3D" / "scripts"))
import linux_packages  # noqa: E402


class PackagingTest(unittest.TestCase):
    def test_every_file_of_the_installers_is_there(self):
        app, folder = package.APP, ROOT / "packaging"
        for name in (f"{app.icon}.ico", f"{app.icon}.svg", f"windows/{app.side_picture}", f"windows/{app.script}",
                     f"linux/{app.package}.desktop", f"linux/{app.mime}"):
            with self.subTest(name=name):
                self.assertTrue((folder / name).is_file())
        self.assertRegex(package.project_version(), r"^20\d\d\.([1-9]|1[0-2])\.[1-9]\d*$")

    @unittest.skipIf(os.name == "nt", "needs the links of Linux")
    def test_linux_finds_the_program_its_icon_and_its_files(self):
        with tempfile.TemporaryDirectory() as work:
            installed, root = Path(work, "installed"), Path(work, "root")
            (installed / "bin").mkdir(parents=True)
            (installed / "bin/SparkBuild").write_text("program")
            (root / "opt").mkdir(parents=True)
            linux_packages.lay_out(package.APP, installed, root)
            entry = (root / "usr/share/applications/spark-build.desktop").read_text(encoding="utf-8")
            self.assertIn("Name=Spark Build\n", entry)
            self.assertIn("application/x-ifc", entry)
            self.assertTrue((root / "usr/share/icons/hicolor/scalable/apps/spark-build.svg").is_file())
            self.assertEqual((root / "usr/bin/spark-build").readlink(), Path("/opt/spark-build/bin/SparkBuild"))
            types = ET.parse(root / "usr/share/mime/packages/spark-build.xml").getroot()
            self.assertEqual({t.get("type") for t in types}, {"application/x-ifc", "application/x-spark3d"})

    def test_the_android_app_has_its_own_name(self):
        text = (ROOT / "android/AndroidManifest.xml").read_text(encoding="utf-8")
        self.assertIn('package="org.spark3d.build"', text)
        self.assertNotIn('label="Spark Designer"', text)
        # The Java code is shared, and has the name of the program that it was made for.
        self.assertIn('android:name="org.spark3d.app.SparkActivity"', text)

    def test_windows_files_belong_to_one_program(self):
        text = (ROOT / "packaging/windows/setup.nsi").read_text(encoding="utf-8")
        added = set(re.findall(r'insertmacro AddFileType "(\w+)" "([\w.]+)"', text))
        removed = set(re.findall(r'insertmacro RemoveFileType "(\w+)" "([\w.]+)"', text))
        self.assertEqual(added, removed)
        self.assertTrue(all(kind.startswith("SparkBuild.") for _, kind in added))


if __name__ == "__main__":
    unittest.main()

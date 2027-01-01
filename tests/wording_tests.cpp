#include "spark_build/wording.hpp"

#include <gtest/gtest.h>

namespace {

std::string Worded(const char* text) { return spark_build::InOwnWords(QString::fromUtf8(text)).toStdString(); }

} // namespace

TEST(WordingTest, TheProgramHasItsOwnName) {
    EXPECT_EQ(Worded("Close SPARK3D and start it again."), "Close Spark Build and start it again.");
    EXPECT_EQ(Worded("%1 — SPARK3D"), "%1 — Spark Build");
    EXPECT_EQ(Worded("open `SPARK3D.exe` there"), "open `SparkBuild.exe` there");
    EXPECT_EQ(Worded("About SPARK3D"), "About Spark Build");
}

TEST(WordingTest, SharedFilesAndAddressesKeepTheirName) {
    for (const char* text : {"SPARK3D Parts (*.SPARK)", "SPARK3D Documents (*.SPARK *.spark3d)", "a SPARK3D file with a building",
                             "https://github.com/jraya113/SPARK3D", "SPARK3D_HOME", "[Read the license](license:SPARK3D)"}) {
        EXPECT_EQ(Worded(text), text);
    }
}

TEST(WordingTest, TextsWithoutTheNameAreNotTranslated) {
    const spark_build::NameTranslator names;
    EXPECT_TRUE(names.translate("Any", "Save", nullptr, -1).isNull());
    EXPECT_TRUE(names.translate("Any", nullptr, nullptr, -1).isNull());
    EXPECT_EQ(names.translate("Any", "Quit SPARK3D", nullptr, -1), QStringLiteral("Quit Spark Build"));
}

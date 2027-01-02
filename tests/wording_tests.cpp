#include "spark_build/wording.hpp"

#include <gtest/gtest.h>

namespace {

std::string Worded(const char* text) { return spark_build::InOwnWords(QString::fromUtf8(text)).toStdString(); }

} // namespace

TEST(WordingTest, TheProgramHasItsOwnName) {
    EXPECT_EQ(Worded("Close Spark Designer and start it again."), "Close Spark Build and start it again.");
    EXPECT_EQ(Worded("%1 — Spark Designer"), "%1 — Spark Build");
    EXPECT_EQ(Worded("open `SparkDesigner.exe` there"), "open `SparkBuild.exe` there");
    EXPECT_EQ(Worded("/opt/spark-designer/bin/spark3d-pdm-server"), "/opt/spark-build/bin/spark3d-pdm-server");
    EXPECT_EQ(Worded("About Spark Designer"), "About Spark Build");
}

TEST(WordingTest, SharedFilesAndAddressesKeepTheirName) {
    for (const char* text : {"Spark Designer Parts (*.SPARK)", "Spark Designer Documents (*.SPARK *.spark3d)", "a Spark Designer file with a building",
                             "This build can only open Spark Designer documents", "C:\\Spark Designer Vault", "Spark Designer Copies",
                             "None of Spark Designer, Spark Build and %1 opens %2.",
                             "https://github.com/jraya113/SPARK3D", "[Read the license](license:SPARK3D)"}) {
        EXPECT_EQ(Worded(text), text);
    }
}

TEST(WordingTest, TextsWithoutTheNameAreNotTranslated) {
    const spark_build::NameTranslator names;
    EXPECT_TRUE(names.translate("Any", "Save", nullptr, -1).isNull());
    EXPECT_TRUE(names.translate("Any", nullptr, nullptr, -1).isNull());
    EXPECT_EQ(names.translate("Any", "Quit Spark Designer", nullptr, -1), QStringLiteral("Quit Spark Build"));
}

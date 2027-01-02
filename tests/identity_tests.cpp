// The name, the manual and the About window of Spark Build
#include "spark3d/ui/help/about_window.hpp"
#include "spark3d/ui/help/manual.hpp"
#include "spark3d/ui/help/manual_window.hpp"
#include "spark3d/ui/help/program.hpp"
#include "spark3d/ui/icons/icon_library.hpp"
#include "spark3d/ui/shell/command_registry.hpp"
#include "spark_build/identity.hpp"

#include <gtest/gtest.h>

#include <QApplication>
#include <QFile>
#include <QImage>
#include <QRegularExpression>
#include <QTextBrowser>

namespace help = spark3d::ui::help;
namespace icons = spark3d::ui::icons;

TEST(IdentityTest, TheProgramIsSparkBuild) {
    EXPECT_EQ(help::ProgramName(), QStringLiteral("Spark Build"));
    EXPECT_EQ(QApplication::applicationName(), QStringLiteral("Spark Build"));
    EXPECT_EQ(QApplication::applicationVersion(), spark_build::Version());
    EXPECT_FALSE(QApplication::windowIcon().isNull());
    EXPECT_FALSE(icons::RenderLogo(72).isNull());
}

TEST(IdentityTest, TheStartupPictureIsThere) {
    EXPECT_EQ(QImage(spark_build::StartupPicture()).size(), QSize(1640, 960));
}

TEST(AboutTest, NamesTheProgramAndAllItsSoftware) {
    const QString text = help::AboutMarkdown();
    EXPECT_TRUE(text.contains(QStringLiteral("Spark Build is free software")));
    EXPECT_TRUE(text.contains(QStringLiteral("https://github.com/jraya113/Spark-Build")));
    EXPECT_TRUE(text.contains(QStringLiteral("made from the modules of [Spark Designer]")));
    EXPECT_TRUE(text.contains(spark_build::Version()));
    EXPECT_TRUE(text.contains(QStringLiteral("(license:SPARK3D)"))); // Opens the GPL
    for (const char* software : {"Open CASCADE Technology", "Qt 6", "VTK", "Gmsh", "SolveSpace libslvs", "CalculiX", "LibreDWG", "Embree"}) {
        EXPECT_TRUE(text.contains(QStringLiteral("| ") + QString::fromLatin1(software))) << software;
    }
    EXPECT_FALSE(help::LicenseText(QStringLiteral("SPARK3D")).isEmpty()); // The GPL, which both have
}

TEST(ManualTest, DescribesEveryCommand) {
    for (const auto& command : spark3d::ui::shell::CommandRegistry::Instance().AllCommands()) {
        const auto* topic = help::Manual::Instance().Find(QString::fromStdString(command.id));
        ASSERT_NE(topic, nullptr) << command.id;
        EXPECT_FALSE(topic->summary.isEmpty()) << command.id;
    }
}

TEST(ManualTest, SpeaksOfSparkBuild) {
    help::ManualWindow window;
    const QString text = window.findChild<QTextBrowser*>()->document()->toPlainText();
    EXPECT_TRUE(text.startsWith(QStringLiteral("Spark Build user manual"))) << text.left(80).toStdString();
    EXPECT_TRUE(text.contains(QStringLiteral("Your first building")));
    EXPECT_TRUE(text.contains(QStringLiteral("On the building site")));
    for (const char* left : {"{include", "{chapter", "{app}", "{designer}", "{instructor}", "{either"}) {
        EXPECT_FALSE(text.contains(QString::fromLatin1(left))) << left;
    }
    EXPECT_LT(text.indexOf(QStringLiteral("Building tab")), text.indexOf(QStringLiteral("Rocket tab")));
}

TEST(ManualTest, ItsOwnPicturesAndLinksExist) {
    QFile own(QStringLiteral(":/spark_build/manual.md"));
    ASSERT_TRUE(own.open(QIODevice::ReadOnly));
    const QString text = QString::fromUtf8(own.readAll());
    static const QRegularExpression kPicture(QStringLiteral("\\]\\(images/([^)]+)\\)"));
    static const QRegularExpression kLink(QStringLiteral("\\]\\(#([^)]+)\\)"));
    for (auto it = kPicture.globalMatch(text); it.hasNext();) {
        const QString name = it.next().captured(1);
        EXPECT_TRUE(QFile::exists(QStringLiteral(":/spark3d/ui/help/images/") + name)) << name.toStdString();
    }
    for (auto it = kLink.globalMatch(text); it.hasNext();) {
        const QString id = it.next().captured(1);
        EXPECT_NE(help::Manual::Instance().Find(id), nullptr) << id.toStdString();
    }
}

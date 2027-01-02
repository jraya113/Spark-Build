// The windows of SPARK3D as Spark Build shows them
#include "spark3d/document/document_session.hpp"
#include "spark3d/ui/desktop/desktop_workspace.hpp"
#include "spark3d/ui/help/manual.hpp"
#include "spark3d/ui/shell/program_setup.hpp"
#include "spark3d/ui/shell/spark_shell_window.hpp"

#include <gtest/gtest.h>

#include <QAction>
#include <QDockWidget>
#include <QTabWidget>
#include <QToolButton>

namespace ui = spark3d::ui;

class WindowsTest : public ::testing::Test {
protected:
    QToolButton* Button(const char* name) { return window.findChild<QToolButton*>(QString::fromLatin1(name)); }

    ui::shell::SparkShellWindow window;
};

TEST_F(WindowsTest, TheBuildingTabIsTheFirst) {
    const auto* ribbon = window.findChild<QTabWidget*>(QStringLiteral("InventorRibbon"));
    ASSERT_NE(ribbon, nullptr);
    EXPECT_EQ(ribbon->tabText(0), QStringLiteral("Building"));
    EXPECT_EQ(ribbon->currentIndex(), 0);
    const auto* levels = window.findChild<QDockWidget*>(QStringLiteral("buildingDock"));
    ASSERT_NE(levels, nullptr);
    EXPECT_FALSE(levels->isHidden());
    EXPECT_TRUE(window.windowTitle().endsWith(QStringLiteral("Spark Build"))) << window.windowTitle().toStdString();
}

TEST_F(WindowsTest, TheCommandsOfTheBuildingEnvironmentAreThere) {
    for (const char* name : {"newBuildingButton", "openBuildingButton", "saveBuildingButton", "buildingPlanButton", "buildingWallButton", "openingButton",
                             "floorButton", "slopedRoofButton", "stairButton", "ductButton", "equipmentButton", "terrainButton", "collisionsButton",
                             "schedulesButton", "energyButton", "buildingStressButton", "reinforcementButton", "buildingIssuesButton", "workTogetherButton",
                             "buildingDrawingButton", "openInOtherButton", "openBuildingInInstructorButton"}) {
        EXPECT_NE(Button(name), nullptr) << name;
    }
}

TEST_F(WindowsTest, EveryIconIsInTheManual) {
    int checked = 0;
    for (const auto* button : window.findChildren<QToolButton*>()) {
        if (button->icon().isNull() || button->text().contains(QChar(0x25be)) || button->metaObject() != &QToolButton::staticMetaObject) {
            continue; // Folded panels and Qt's own buttons
        }
        EXPECT_NE(ui::help::Manual::Instance().Find(button->objectName()), nullptr) << button->objectName().toStdString();
        ++checked;
    }
    EXPECT_GT(checked, 120);
}

TEST_F(WindowsTest, NoTextSaysThatThisIsAnotherProgram) {
    const QString other = QStringLiteral("Spark Designer");
    for (const auto* button : window.findChildren<QToolButton*>()) {
        if (button->objectName() != QStringLiteral("openInOtherButton")) {
            EXPECT_FALSE(button->text().contains(other)) << button->objectName().toStdString();
        }
    }
    for (const auto* action : window.findChildren<QAction*>()) {
        EXPECT_FALSE(action->text().contains(other) && action->objectName() != QStringLiteral("openInOtherButton")) << action->text().toStdString();
    }
}

TEST_F(WindowsTest, TheTabletShowsTheSameDocument) {
    window.SetMode(ui::shell::UiMode::Tablet);
    EXPECT_EQ(window.CurrentMode(), ui::shell::UiMode::Tablet);
    window.SetMode(ui::shell::UiMode::Desktop);
    EXPECT_EQ(window.CurrentMode(), ui::shell::UiMode::Desktop);
    EXPECT_TRUE(ui::shell::CurrentSetup().buildingsFirst);
}

#include "spark_build/identity.hpp"

#include "build_facts.hpp"
#include "spark3d/ui/help/program.hpp"
#include "spark3d/ui/icons/icon_library.hpp"
#include "spark3d/ui/shell/program_setup.hpp"
#include "spark_build/wording.hpp"

#include <QApplication>
#include <QDate>
#include <QLocale>

// A static library has to ask for its resources, from outside every namespace.
static void LoadResources() { Q_INIT_RESOURCE(spark_build); }

namespace spark_build {

namespace {

QString Created() {
    QString text = QLocale().toString(QDate::fromString(QStringLiteral(SPARK_BUILD_DATE), Qt::ISODate), QLocale::LongFormat);
    if (const QString commit = QStringLiteral(SPARK_BUILD_COMMIT); !commit.isEmpty()) {
        text += QApplication::translate("SparkBuild", " (commit %1)").arg(commit);
    }
    return text;
}

spark3d::ui::help::ProgramFacts Facts() {
    return {.name = QStringLiteral("Spark Build"),
            .manual = QStringLiteral(":/spark_build/manual.md"),
            .sourceCode = QStringLiteral("https://github.com/jraya113/Spark-Build"),
            .authors = QStringLiteral("the Spark Build authors"),
            .version = Version(),
            .created = Created(),
            .wording = &InOwnWords,
            // A literal, because the name must stay as it is here.
            .madeFrom = QStringLiteral("Spark Build is made from the modules of [Spark Designer](https://github.com/jraya113/SPARK3D), "
                                       "which is under the same license. Its geometry, its 3D view and its windows are those of Spark Designer.")};
}

} // namespace

QString Version() { return QStringLiteral(SPARK_BUILD_VERSION); }

QString StartupPicture() { return QStringLiteral(":/spark_build/startup/house.jpg"); }

void Prepare(QApplication& app) {
    LoadResources();
    auto* names = new NameTranslator(&app);
    QCoreApplication::installTranslator(names);

    spark3d::ui::shell::SetProgramSetup({.name = "Spark Build", .buildingsFirst = true, .offersUpdates = false});
    spark3d::ui::help::SetProgram(Facts());
    spark3d::ui::icons::UseProgramPictures(QStringLiteral(":/spark_build/icon"), QStringLiteral(":/spark_build/logo.svg"));

    QApplication::setApplicationName(QStringLiteral("Spark Build")); // Its folders for copies and reports have this name too.
    QApplication::setApplicationVersion(Version());
    QApplication::setWindowIcon(spark3d::ui::icons::AppIcon());
#if defined(Q_OS_LINUX) && !defined(Q_OS_ANDROID)
    QGuiApplication::setDesktopFileName(QStringLiteral("spark-build")); // Links the window to its icon in the menu.
#endif
}

} // namespace spark_build

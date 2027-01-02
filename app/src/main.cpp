// Spark Build, the program for buildings of the Spark family. Its windows come from external/SPARK3D.
#include "self_test.hpp"
#include "spark3d/drawing/view_store.hpp"
#include "spark3d/kernel/program_end.hpp"
#include "spark3d/ui/desktop/app_image.hpp"
#include "spark3d/ui/desktop/crash_reports.hpp"
#include "spark3d/ui/help/plain_labels.hpp"
#include "spark3d/ui/shell/running_window.hpp"
#include "spark3d/ui/shell/spark_shell_window.hpp"
#include "spark_build/identity.hpp"

#ifdef Q_OS_ANDROID
#include "android_back_button.hpp"
#include "android_device.hpp"
#include "android_screen_size.hpp"
#include "android_surface_guard.hpp"
#include "spark3d/ui/desktop/touch_dialogs.hpp"
#include "spark3d/ui/tablet/context_release.hpp"
#include "spark3d/ui/tablet/text_input_pause.hpp"
#endif

#include <QApplication>
#include <QDesktopServices>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QStandardPaths>
#include <QStyleFactory>
#include <QSurfaceFormat>
#include <QTimer>
#include <QUrl>
#ifndef Q_OS_ANDROID
#include "spark3d/ui/help/startup_screen.hpp"

#include <QVTKOpenGLNativeWidget.h>
#endif

#include <filesystem>
#include <optional>

namespace {

using spark3d::ui::shell::SparkShellWindow;
using spark3d::ui::shell::UiMode;

/// Qt Quick and the 3D view have to draw with the same library, or the view stays black. Call it before QApplication.
void ChooseGraphics() {
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
#ifdef Q_OS_ANDROID
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGLES);
    format.setVersion(3, 0);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
#else
    QSurfaceFormat format = QVTKOpenGLNativeWidget::defaultFormat();
    format.setSamples(0); // Some graphics cards show black pictures otherwise.
#endif
    QSurfaceFormat::setDefaultFormat(format);
}

/// Drawings that did not change open without working out their lines again.
void KeepDrawnViews() {
    if (const QString cache = QStandardPaths::writableLocation(QStandardPaths::CacheLocation); !cache.isEmpty()) {
        spark3d::drawing::KeepViewsIn(std::filesystem::path((cache + QStringLiteral("/views")).toStdU16String()));
    }
}

void OfferWhatIsThere(SparkShellWindow& window) {
    QTimer::singleShot(0, &window, [&window]() {
        window.OfferRecovery();
        spark3d::ui::desktop::OfferMenuEntry(&window);
    });
#ifndef Q_OS_ANDROID
    spark3d::ui::shell::TakeFilesFromVault(window);
#endif
}

void Open(SparkShellWindow& window, const QString& file) {
    // After the window is on screen, so that a message about the file has something to sit on.
    QTimer::singleShot(0, &window, [&window, file]() { window.OpenUrl(QUrl::fromLocalFile(file)); });
}

int RunProgram(int argc, char* argv[]) {
    ChooseGraphics();
    QApplication app(argc, argv);
#ifdef Q_OS_ANDROID
    spark3d::ui::shell::AndroidSurfaceGuard surfaceGuard(&app);
    const spark3d::ui::tablet::ContextRelease contextRelease(app);
    const spark3d::ui::tablet::TextInputPause textInputPause(app);
    spark3d::ui::shell::ListenToBackButton();
    spark3d::ui::shell::TellSizeAfterStart(&app);
#endif
    spark3d::ui::help::KeepLabelsPlain(app);
    spark_build::Prepare(app);
#ifdef Q_OS_ANDROID
    spark3d::ui::shell::PrepareSurroundings();
    spark3d::ui::shell::KeepWide();
#endif
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("Fusion"))); // The same look on every system

    const auto options = spark_build::ReadOptions(QCoreApplication::arguments());
#ifndef Q_OS_ANDROID
    std::optional<spark3d::ui::help::StartupScreen> startupScreen;
#endif
    if (!options.selfTest) {
        KeepDrawnViews();
#ifndef Q_OS_ANDROID
        startupScreen.emplace(spark_build::StartupPicture());
        startupScreen->Appear();
        if (spark3d::ui::desktop::StartCrashReports(spark3d::ui::desktop::CrashReportFolder())) {
            QObject::connect(&app, &QCoreApplication::aboutToQuit, []() { spark3d::ui::desktop::StopCrashReports(); });
        }
#endif
    }

    SparkShellWindow window;
#ifdef Q_OS_ANDROID
    const spark3d::ui::desktop::TouchDialogs touchDialogs(app, [&window]() { return window.GoBack(); });
    QDesktopServices::setUrlHandler(QStringLiteral("content"), &window, "OpenUrl"); // Files from other apps
#endif
    if (options.tablet) {
        window.SetMode(UiMode::Tablet);
    }
    window.show();
#ifndef Q_OS_ANDROID
    if (startupScreen) {
        startupScreen->LeaveAfter(window);
    }
#endif
    if (!options.selfTest) {
        OfferWhatIsThere(window);
    }
    if (!options.file.isEmpty()) {
        Open(window, options.file);
    } else if (!options.selfTest) {
        window.ShowStartPage();
    }
    if (options.selfTest) {
        spark_build::RunSelfTest(app, window, options);
    }
    return QApplication::exec();
}

} // namespace

int main(int argc, char* argv[]) {
    return spark3d::kernel::EndProgram(RunProgram(argc, argv));
}

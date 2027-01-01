#include "self_test.hpp"

#include "spark3d/ui/shell/spark_shell_window.hpp"
#include "spark3d/ui/shell/startup_options.hpp"

#include <QApplication>
#include <QFileInfo>
#include <QPixmap>
#include <QTimer>

#include <iostream>

namespace spark_build {

namespace {

constexpr int kDrawingTime = 2500; // Milliseconds, for a computer without a graphics card

using spark3d::ui::shell::SparkShellWindow;
using spark3d::ui::shell::UiMode;

bool Check(SparkShellWindow& window, const StartOptions& options) {
    const auto before = window.CurrentMode();
    const auto steps = window.Session().ListFeatures().size();
    window.ToggleMode();
    const bool switched = window.CurrentMode() != before;
    window.ToggleMode();
    const bool kept = window.CurrentMode() == before && window.Session().ListFeatures().size() == steps;
    const bool opened = options.file.isEmpty() || window.windowTitle().startsWith(QFileInfo(options.file).completeBaseName());
    std::cout << "SELF_TEST Spark Build switched=" << switched << " kept=" << kept << " opened=" << opened << " title=\""
              << window.windowTitle().toStdString() << '"' << std::endl;
    return switched && kept && opened;
}

} // namespace

StartOptions ReadOptions(const QStringList& arguments) {
    const QString picture = QStringLiteral("--picture=");
    StartOptions options;
    options.selfTest = arguments.contains(QStringLiteral("--self-test"));
    options.tablet = arguments.contains(QStringLiteral("--tablet"));
    for (const auto& argument : arguments) {
        if (argument.startsWith(picture)) {
            options.picture = argument.sliced(picture.size());
        }
    }
    options.file = spark3d::ui::shell::FileToOpen(arguments);
    return options;
}

void RunSelfTest(QApplication& app, SparkShellWindow& window, const StartOptions& options) {
    QTimer::singleShot(kDrawingTime, &app, [&app, &window, options]() {
        const bool ok = Check(window, options);
        QTimer::singleShot(kDrawingTime, &app, [&app, &window, options, ok]() {
            const bool saved = options.picture.isEmpty() || window.grab().save(options.picture);
            if (!saved) {
                std::cerr << "The picture could not be saved: " << options.picture.toStdString() << std::endl;
            }
            app.exit(ok && saved ? 0 : 1);
        });
    });
}

} // namespace spark_build

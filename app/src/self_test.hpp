#pragma once

#include <QString>

class QApplication;

namespace spark3d::ui::shell {
class SparkShellWindow;
}

namespace spark_build {

/// What the command line asks for. `--self-test` shows the window for a moment and ends the program.
struct StartOptions {
    bool selfTest = false;
    bool tablet = false; // `--tablet` starts in Tablet mode, also on a computer.
    QString picture;     // `--picture=file.png` keeps a picture of the window in the self test.
    QString file;
};

[[nodiscard]] StartOptions ReadOptions(const QStringList& arguments);

/// Switches between the two modes, checks that the building stays, and ends the program with 0 when all is well.
void RunSelfTest(QApplication& app, spark3d::ui::shell::SparkShellWindow& window, const StartOptions& options);

} // namespace spark_build

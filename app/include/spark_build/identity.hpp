#pragma once

#include <QString>

class QApplication;

namespace spark_build {

/// Makes the windows of Spark Designer those of Spark Build: name, logo, manual, About window, and buildings first.
/// Call it after QApplication is made, and before any window.
void Prepare(QApplication& app);

/// Such as "2027.1.1": the year, the month, and the number of the build in that month
[[nodiscard]] QString Version();

/// The picture that shows while the program starts, as the name of a resource. scripts/startup_pictures makes it.
[[nodiscard]] QString StartupPicture();

} // namespace spark_build

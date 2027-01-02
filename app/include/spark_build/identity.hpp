#pragma once

#include <QString>

class QApplication;

namespace spark_build {

/// Makes the windows of SPARK3D those of Spark Build: name, logo, manual, About window, and buildings first.
/// Call it after QApplication is made, and before any window.
void Prepare(QApplication& app);

/// Such as "2027.1.1": the year, the month, and the number of the build in that month
[[nodiscard]] QString Version();

} // namespace spark_build

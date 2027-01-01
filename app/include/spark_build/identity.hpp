#pragma once

#include <QString>

class QApplication;

namespace spark_build {

/// Makes the windows of SPARK3D those of Spark Build: name, logo, manual, About window, and buildings first.
/// Call it after QApplication is made, and before any window.
void Prepare(QApplication& app);

/// Such as "0.1.0", with the name of a review version
[[nodiscard]] QString Version();

} // namespace spark_build

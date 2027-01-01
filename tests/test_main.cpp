#include "spark_build/identity.hpp"

#include <gtest/gtest.h>

#include <QApplication>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QSettings>
#include <QTemporaryDir>

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    if (GTEST_FLAG_GET(list_tests)) {
        return RUN_ALL_TESTS();
    }
    qputenv("QT_QPA_PLATFORM", "offscreen");
#ifdef Q_OS_WIN
    if (!qEnvironmentVariableIsSet("QT_QPA_FONTDIR")) {
        qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts"); // The offscreen platform has no fonts otherwise.
    }
#endif
    QQuickWindow::setGraphicsApi(QSGRendererInterface::Software);
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);
    const QTemporaryDir settings; // The tests must not touch the settings of the person who runs them.
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
    spark_build::Prepare(app);
    return RUN_ALL_TESTS();
}

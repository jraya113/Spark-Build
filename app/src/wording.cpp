#include "spark_build/wording.hpp"

#include <QRegularExpression>

#include <cstring>

namespace spark_build {

namespace {

constexpr const char* kSharedName = "SPARK3D";

} // namespace

QString InOwnWords(const QString& text) {
    static const QRegularExpression kProgramFile(QStringLiteral("\\bSPARK3D(?=\\.exe\\b)"));
    // "SPARK3D Parts (*.SPARK)" is a kind of file, and "github.com/…/SPARK3D" and "license:SPARK3D" are
    // addresses.
    static const QRegularExpression kName(
        QStringLiteral("(?<![\\w/\\\\.%:])SPARK3D(?![\\w/\\\\]| (?:Parts?|Assembl(?:y|ies)|Drawings?|Presentations?|Features|Sheet "
                       "Templates|Documents?|Copies|files?|Files?)\\b)"));
    return QString(text).replace(kProgramFile, QStringLiteral("SparkBuild")).replace(kName, QStringLiteral("Spark Build"));
}

QString NameTranslator::translate(const char* /*context*/, const char* sourceText, const char* /*disambiguation*/, int /*n*/) const {
    if (sourceText == nullptr || std::strstr(sourceText, kSharedName) == nullptr) {
        return {}; // Qt then shows the text as it is.
    }
    return InOwnWords(QString::fromUtf8(sourceText));
}

} // namespace spark_build

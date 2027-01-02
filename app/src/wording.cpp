#include "spark_build/wording.hpp"

#include <QRegularExpression>

#include <cstring>

namespace spark_build {

namespace {

constexpr const char* kSharedName = "Spark Designer";

} // namespace

QString InOwnWords(const QString& text) {
    static const QRegularExpression kProgramFile(QStringLiteral("\\bSparkDesigner(?=\\.exe\\b)"));
    static const QRegularExpression kPackage(QStringLiteral("(?<=/opt/)spark-designer\\b"));
    // "Spark Designer Parts (*.SPARK)" is a kind of file, "C:\Spark Designer Vault" a folder that the programs share, and
    // "Spark Designer, Spark Build and …" names both.
    static const QRegularExpression kName(
        QStringLiteral("(?<![\\w/\\\\.%:])Spark Designer(?![\\w/\\\\]|, Spark Build\\b| (?:Parts?|Assembl(?:y|ies)|Drawings?|Presentations?|"
                       "Features|Sheet Templates|Documents?|documents?|Vault|Copies|Backups|files?|Files?)\\b)"));
    return QString(text)
        .replace(kProgramFile, QStringLiteral("SparkBuild"))
        .replace(kPackage, QStringLiteral("spark-build"))
        .replace(kName, QStringLiteral("Spark Build"));
}

QString NameTranslator::translate(const char* /*context*/, const char* sourceText, const char* /*disambiguation*/, int /*n*/) const {
    if (sourceText == nullptr || std::strstr(sourceText, kSharedName) == nullptr) {
        return {}; // Qt then shows the text as it is.
    }
    return InOwnWords(QString::fromUtf8(sourceText));
}

} // namespace spark_build

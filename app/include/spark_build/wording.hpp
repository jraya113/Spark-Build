#pragma once

#include <QString>
#include <QTranslator>

namespace spark_build {

/// A text of the shared windows or the shared manual, with the name of this program. Files that all programs of the
/// family share keep their name, and so do addresses.
[[nodiscard]] QString InOwnWords(const QString& text);

/// Gives every text on the screen to InOwnWords. The shared modules are never changed for it.
class NameTranslator : public QTranslator {
public:
    using QTranslator::QTranslator;
    [[nodiscard]] bool isEmpty() const override { return false; }
    [[nodiscard]] QString translate(const char* context, const char* sourceText, const char* disambiguation, int n) const override;
};

} // namespace spark_build

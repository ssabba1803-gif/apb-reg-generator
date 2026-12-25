#pragma once
#include <QString>
#include <QStringList>

namespace apb {

const QStringList& verilogKeywords();
bool isVerilogKeyword(const QString& word);
bool isReservedPortName(const QString& word);
bool isInternalRtlName(const QString& word);
// Internal REG_* wire name for an Address Map signal. Names that already
// start with REG_ are kept as-is so no double prefix is generated.
QString regInternalName(const QString& signal);
QString moduleNameError(const QString& name);
QString signalNameError(const QString& name);

}  // namespace apb

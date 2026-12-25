#pragma once
#include <QString>
#include <QStringList>

namespace apb {

const QStringList& verilogKeywords();
bool isVerilogKeyword(const QString& word);
bool isReservedPortName(const QString& word);
bool isInternalRtlName(const QString& word);
QString moduleNameError(const QString& name);
QString signalNameError(const QString& name);

}  // namespace apb

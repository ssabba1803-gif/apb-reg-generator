#include <QStringList>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

bool allDigits(const QString& s) {
  if (s.isEmpty()) { return false; }
  for (const QChar c : s) {
    const bool digit = c >= QLatin1Char('0') && c <= QLatin1Char('9');
    if (!digit) { return false; }
  }
  return true;
}

}  // namespace

RangeParse parseRangeText(const QString& text) {
  RangeParse out;
  QString t = text.trimmed();
  const bool hasOpen = t.startsWith(QLatin1Char('['));
  const bool hasClose = t.endsWith(QLatin1Char(']'));
  if (hasOpen != hasClose) { return out; }
  if (hasOpen) { t = t.mid(1, t.size() - 2).trimmed(); }
  if (t.isEmpty()) { return out; }
  const QStringList parts = t.split(QLatin1Char(':'));
  if (parts.size() > 2) { return out; }
  const QString hi = parts.at(0).trimmed();
  const QString lo = parts.size() == 2 ? parts.at(1).trimmed() : hi;
  if (!allDigits(hi) || !allDigits(lo)) { return out; }
  if (hi.size() > 6 || lo.size() > 6) { return out; }
  const int msb = hi.toInt();
  const int lsb = lo.toInt();
  if (msb < lsb) {
    out.reversed = true;
    return out;
  }
  out.msb = msb;
  out.lsb = lsb;
  out.ok = true;
  return out;
}

}  // namespace apb

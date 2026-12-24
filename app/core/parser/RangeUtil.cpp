#include "parser/RangeUtil.h"
#include <algorithm>

namespace apb {
namespace {

bool isDigit(QChar c) {
  return c >= QLatin1Char('0') && c <= QLatin1Char('9');
}

bool isLetter(QChar c) {
  return (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) ||
         (c >= QLatin1Char('a') && c <= QLatin1Char('z'));
}

}  // namespace

IntStatus parseIntStrict(const QString& text, int maxValue, int& value) {
  const QString t = text.trimmed();
  if (t.isEmpty()) { return IntStatus::Empty; }
  QString body = t;
  const bool plus = body.startsWith(QLatin1Char('+'));
  if (plus) { body = body.mid(1); }
  const bool minus = body.startsWith(QLatin1Char('-'));
  if (minus) {
    const QString rest = body.mid(1);
    const bool digits = !rest.isEmpty() && std::all_of(
        rest.cbegin(), rest.cend(), [](QChar c) { return isDigit(c); });
    return digits ? IntStatus::Negative : IntStatus::NotNumber;
  }
  if (body.isEmpty()) { return IntStatus::NotNumber; }
  if (!std::all_of(body.cbegin(), body.cend(),
                   [](QChar c) { return isDigit(c); })) {
    return IntStatus::NotNumber;
  }
  if (body.size() > 9) { return IntStatus::TooLarge; }
  const int parsed = body.toInt();
  if (parsed > maxValue) { return IntStatus::TooLarge; }
  value = parsed;
  return IntStatus::Ok;
}

int bitWidth(int msb, int lsb) { return msb - lsb + 1; }

QString rangeText(int msb, int lsb) {
  if (msb == lsb) { return QString("[%1]").arg(msb); }
  return QString("[%1:%2]").arg(msb).arg(lsb);
}

QString formatHex2(int value) {
  const QString digits =
      QString("%1").arg(value & 0xFF, 2, 16, QLatin1Char('0')).toUpper();
  return QStringLiteral("0x") + digits;
}

QString cellRef(int column, int row) {
  if (column >= 0 && column < 26) {
    return QString(QChar('A' + column)) + QString::number(row);
  }
  return QString::number(column) + QString::number(row);
}

bool isIdentifier(const QString& text) {
  if (text.isEmpty()) { return false; }
  const QChar first = text.at(0);
  if (!isLetter(first) && first != QLatin1Char('_')) { return false; }
  for (int i = 1; i < text.size(); ++i) {
    const QChar c = text.at(i);
    if (isLetter(c) || isDigit(c) || c == QLatin1Char('_')) { continue; }
    return false;
  }
  return true;
}

}  // namespace apb

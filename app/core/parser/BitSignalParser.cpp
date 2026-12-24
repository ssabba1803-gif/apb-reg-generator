#include "parser/BitSignalParser.h"
#include <QStringList>
#include "parser/RangeUtil.h"

namespace apb {
namespace {

QString rangeErrorText(const QString& what, const RangeParse& r) {
  if (r.reversed) { return what + " 비트 범위가 역순입니다(msb < lsb)"; }
  return what + " 비트 범위 형식이 잘못되었습니다";
}

bool isNameChar(QChar c) {
  if (c >= QLatin1Char('A') && c <= QLatin1Char('Z')) { return true; }
  if (c >= QLatin1Char('a') && c <= QLatin1Char('z')) { return true; }
  if (c >= QLatin1Char('0') && c <= QLatin1Char('9')) { return true; }
  return c == QLatin1Char('_');
}

FieldDef parseToken(const QString& token, int address, int excelRow) {
  FieldDef f;
  f.address = address;
  f.excelRow = excelRow;
  f.text = token;
  const QString t = token.trimmed();
  if (t.isEmpty()) {
    f.parseError = "빈 필드입니다(쉼표 사이에 항목이 없음)";
    return f;
  }
  if (!t.startsWith(QLatin1Char('['))) {
    f.parseError = "[Register_Bit_Range] 형식으로 시작해야 합니다";
    return f;
  }
  const int close = t.indexOf(QLatin1Char(']'));
  if (close < 0) {
    f.parseError = "Register 비트 범위의 ']'가 없습니다";
    return f;
  }
  const RangeParse reg = parseRangeText(t.mid(1, close - 1));
  if (!reg.ok) {
    f.parseError = rangeErrorText("Register", reg);
    return f;
  }
  f.regMsb = reg.msb;
  f.regLsb = reg.lsb;
  const QString rest = t.mid(close + 1).trimmed();
  int n = 0;
  while (n < rest.size() && isNameChar(rest.at(n))) { ++n; }
  const QString name = rest.left(n);
  if (!isIdentifier(name)) {
    f.parseError = "Signal 이름이 없거나 유효한 식별자가 아닙니다";
    return f;
  }
  f.signal = name;
  const QString tail = rest.mid(n).trimmed();
  if (tail.isEmpty()) {
    f.sigMsb = f.regWidth() - 1;
    f.sigLsb = 0;
    return f;
  }
  if (!tail.startsWith(QLatin1Char('[')) ||
      !tail.endsWith(QLatin1Char(']'))) {
    f.parseError = "Signal 비트 범위는 [msb:lsb] 형식이어야 합니다";
    return f;
  }
  const RangeParse sig = parseRangeText(tail.mid(1, tail.size() - 2));
  if (!sig.ok) {
    f.parseError = rangeErrorText("Signal", sig);
    return f;
  }
  f.sigMsb = sig.msb;
  f.sigLsb = sig.lsb;
  f.hasSignalRange = true;
  return f;
}

}  // namespace

QVector<FieldDef> BitSignalParser::parse(const QString& text, int address,
                                         int excelRow) {
  QVector<FieldDef> out;
  const QStringList tokens = text.split(QLatin1Char(','));
  for (const QString& token : tokens) {
    out.append(parseToken(token, address, excelRow));
  }
  return out;
}

}  // namespace apb

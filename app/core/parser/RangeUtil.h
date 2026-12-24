#pragma once
#include <QString>

namespace apb {

enum class IntStatus { Ok, Empty, NotNumber, Negative, TooLarge };

struct RangeParse {
  bool ok = false;
  bool reversed = false;
  int msb = -1;
  int lsb = -1;
};

// Strict base-10 integer: optional '+', digits only, 0..maxValue.
IntStatus parseIntStrict(const QString& text, int maxValue, int& value);

// Accepts "7:0", "5", "[7:0]", "[5]" with optional surrounding spaces.
RangeParse parseRangeText(const QString& text);

int bitWidth(int msb, int lsb);
QString rangeText(int msb, int lsb);
QString formatHex2(int value);
QString cellRef(int column, int row);
bool isIdentifier(const QString& text);

}  // namespace apb

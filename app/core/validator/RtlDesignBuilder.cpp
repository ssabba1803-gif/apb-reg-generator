#include "validator/RtlDesignBuilder.h"
#include <QHash>

namespace apb {
namespace {

QHash<QString, QString> directionMap(const MapDocument& doc) {
  QHash<QString, QString> dirs;
  for (const SignalConn& c : doc.conns) {
    if (!c.hasName() || !c.hasDirection()) { continue; }
    if (dirs.contains(c.name)) { continue; }
    dirs.insert(c.name, c.direction);
  }
  return dirs;
}

void collectSignal(RtlDesign& design, QHash<QString, int>& index,
                   const QString& name, const QString& dir, int sigBit) {
  const auto it = index.constFind(name);
  if (it == index.constEnd()) {
    RtlSignal sig;
    sig.name = name;
    sig.direction = dir;
    sig.msb = sigBit;
    sig.lsb = sigBit;
    index.insert(name, static_cast<int>(design.ports.size()));
    design.ports.append(sig);
    return;
  }
  RtlSignal& sig = design.ports[it.value()];
  if (sigBit > sig.msb) { sig.msb = sigBit; }
  if (sigBit < sig.lsb) { sig.lsb = sigBit; }
}

}  // namespace

RtlDesign RtlDesignBuilder::build(const MapDocument& doc,
                                  const QString& moduleName) {
  RtlDesign design;
  design.moduleName = moduleName;
  const QHash<QString, QString> dirs = directionMap(doc);
  QHash<QString, int> sigIndex;
  for (const AddressRow& row : doc.rows) {
    if (!row.used || !row.addressValid) { continue; }
    if (row.address < 0 || row.address >= kAddressCount) { continue; }
    RtlByte& byte = design.bytes[row.address];
    byte.used = true;
    byte.initial = row.initial;
    const bool ro = row.readOnlyText.trimmed() == QLatin1String("O");
    for (const FieldDef& f : row.fields) {
      if (!f.valid()) { continue; }
      const QString dir =
          dirs.value(f.signal, QStringLiteral("internal"));
      const bool isInput = dir == QLatin1String("input");
      for (int k = f.regLsb; k <= f.regMsb; ++k) {
        const int sb = f.sigLsb + (k - f.regLsb);
        RtlBit& bit = byte.bits[k];
        bit.mapped = true;
        bit.signal = f.signal;
        bit.sigBit = sb;
        bit.readOnly = ro;
        bit.isInput = isInput;
        collectSignal(design, sigIndex, f.signal, dir, sb);
      }
    }
  }
  return design;
}

}  // namespace apb

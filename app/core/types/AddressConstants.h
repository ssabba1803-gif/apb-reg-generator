#pragma once

namespace apb {

// I2C byte address space: 0..511, mapped onto 128 APB4 32-bit words.
constexpr int kAddressCount = 512;
constexpr int kMaxAddress = 511;
constexpr int kByteBits = 8;
constexpr int kWordBits = 32;
constexpr int kLanes = 4;
constexpr int kMaxInitial = 255;
// Signal bit index cap: a signal may use bits 0..1023 (max 1024 bits).
constexpr int kMaxSignalBits = 1024;
constexpr int kMaxSignalIndex = kMaxSignalBits - 1;
constexpr int kFirstDataRow = 2;
constexpr int kAddressRowCount = 512;

inline int wordBase(int i2cAddress) { return (i2cAddress / kLanes) * kLanes; }

inline int byteLane(int i2cAddress) { return i2cAddress % kLanes; }

inline int expectedAddress(int excelRow) { return excelRow - kFirstDataRow; }

}  // namespace apb

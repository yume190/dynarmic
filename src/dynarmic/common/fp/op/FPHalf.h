/* This file is part of the dynarmic project.
 * SPDX-License-Identifier: 0BSD
 */
#pragma once

#include "dynarmic/common/fp/fpsr.h"
#include "dynarmic/common/fp/fused.h"
#include "dynarmic/common/fp/info.h"
#include "dynarmic/common/fp/process_exception.h"
#include "dynarmic/common/fp/process_nan.h"
#include "dynarmic/common/fp/rounding_mode.h"
#include "dynarmic/common/fp/unpacked.h"

namespace Dynarmic::FP {

// Half arithmetic must round once in binary16. Widening through binary32 loses FZ16,
// exception flags and (for division and large exponent differences) rounding information.
enum class HalfBinaryOp { Add, Sub, Mul, MulX, Div, Min, Max, MinNumeric, MaxNumeric };

inline u16 FPHalfBinary(HalfBinaryOp op, u16 a, u16 b, FPCR fpcr, FPSR& fpsr) {
    const u16 original_b = b;
    if (op == HalfBinaryOp::Sub) b ^= 0x8000;
    const auto [ta, sa, va] = FPUnpack(a, fpcr, fpsr);
    const auto [tb, sb, vb] = FPUnpack(b, fpcr, fpsr);
    const bool za = ta == FPType::Zero, zb = tb == FPType::Zero;
    const bool ia = ta == FPType::Infinity, ib = tb == FPType::Infinity;
    const bool numeric = op == HalfBinaryOp::MinNumeric || op == HalfBinaryOp::MaxNumeric;
    if (numeric && ta == FPType::QNaN && tb != FPType::QNaN && tb != FPType::SNaN)
        return zb ? FPInfo<u16>::Zero(sb) : b;
    if (numeric && tb == FPType::QNaN && ta != FPType::QNaN && ta != FPType::SNaN)
        return za ? FPInfo<u16>::Zero(sa) : a;
    if (const auto nan = FPProcessNaNs(ta, tb, a, original_b, fpcr, fpsr)) return *nan;
    const bool sign = sa != sb;
    auto invalid = [&] {
        FPProcessException(FPExc::InvalidOp, fpcr, fpsr);
        return FPInfo<u16>::DefaultNaN();
    };
    switch (op) {
    case HalfBinaryOp::Add:
    case HalfBinaryOp::Sub: {
        if (ia && ib && sign) return invalid();
        if (ia) return FPInfo<u16>::Infinity(sa);
        if (ib) return FPInfo<u16>::Infinity(sb);
        if (za && zb && sa == sb) return FPInfo<u16>::Zero(sa);
        const auto sum = FusedMulAdd(va, ToNormalized(false, 0, 1), vb);
        if (!sum.mantissa) return FPInfo<u16>::Zero(fpcr.RMode() == RoundingMode::TowardsMinusInfinity);
        return FPRound<u16>(sum, fpcr, fpsr);
    }
    case HalfBinaryOp::Mul:
    case HalfBinaryOp::MulX:
        if ((ia && zb) || (ib && za)) {
            if (op == HalfBinaryOp::MulX) return u16(0x4000 | FPInfo<u16>::Zero(sign));
            return invalid();
        }
        if (ia || ib) return FPInfo<u16>::Infinity(sign);
        if (za || zb) return FPInfo<u16>::Zero(sign);
        return FPRound<u16>(FusedMulAdd({sign, 0, 0}, va, vb), fpcr, fpsr);
    case HalfBinaryOp::Div: {
        if ((ia && ib) || (za && zb)) return invalid();
        if (ia) return FPInfo<u16>::Infinity(sign);
        if (ib || za) return FPInfo<u16>::Zero(sign);
        if (zb) {
            FPProcessException(FPExc::DivideByZero, fpcr, fpsr);
            return FPInfo<u16>::Infinity(sign);
        }
        // Unpacked halves have exactly eleven significand bits. Thirty-two quotient
        // fraction bits plus a sticky bit suffice for every binary16 rounding mode.
        const u64 ma = va.mantissa >> 52, mb = vb.mantissa >> 52;
        const unsigned shift = ma < mb ? 33 : 32;
        const u64 numerator = ma << shift;
        u64 mantissa = (numerator / mb) << 30;
        if (numerator % mb) mantissa |= 1;
        return FPRound<u16>({sign, va.exponent - vb.exponent - int(shift - 32), mantissa}, fpcr, fpsr);
    }
    case HalfBinaryOp::Min:
    case HalfBinaryOp::Max:
    case HalfBinaryOp::MinNumeric:
    case HalfBinaryOp::MaxNumeric: {
        const bool maximum = op == HalfBinaryOp::Max || op == HalfBinaryOp::MaxNumeric;
        if (za && zb) return FPInfo<u16>::Zero(maximum ? sa && sb : sa || sb);
        const u16 aa = za ? FPInfo<u16>::Zero(sa) : a, bb = zb ? FPInfo<u16>::Zero(sb) : b;
        const bool less = sa != sb ? sa : sa ? aa > bb : aa < bb;
        return maximum ? (less ? bb : aa) : (less ? aa : bb);
    }
    }
    UNREACHABLE();
}

#define DYNARMIC_HALF_BINARY(name, operation) \
inline u16 name(u16 a, u16 b, FPCR fpcr, FPSR& fpsr) { return FPHalfBinary(HalfBinaryOp::operation, a, b, fpcr, fpsr); }
DYNARMIC_HALF_BINARY(FPAdd16, Add)
DYNARMIC_HALF_BINARY(FPSub16, Sub)
DYNARMIC_HALF_BINARY(FPMul16, Mul)
DYNARMIC_HALF_BINARY(FPMulX16, MulX)
DYNARMIC_HALF_BINARY(FPDiv16, Div)
DYNARMIC_HALF_BINARY(FPMin16, Min)
DYNARMIC_HALF_BINARY(FPMax16, Max)
DYNARMIC_HALF_BINARY(FPMinNumeric16, MinNumeric)
DYNARMIC_HALF_BINARY(FPMaxNumeric16, MaxNumeric)
#undef DYNARMIC_HALF_BINARY

inline u16 FPSqrt16(u16 a, FPCR fpcr, FPSR& fpsr) {
    const auto [type, sign, value] = FPUnpack(a, fpcr, fpsr);
    if (type == FPType::QNaN || type == FPType::SNaN) return FPProcessNaN(type, a, fpcr, fpsr);
    if (type == FPType::Zero) return FPInfo<u16>::Zero(sign);
    if (sign) {
        FPProcessException(FPExc::InvalidOp, fpcr, fpsr);
        return FPInfo<u16>::DefaultNaN();
    }
    if (type == FPType::Infinity) return a;
    const unsigned odd = unsigned(value.exponent) & 1;
    u64 remainder = (value.mantissa >> 52) << (22 + odd), root = 0;
    for (u64 bit = u64(1) << 32; bit; bit >>= 2) {
        if (remainder >= root + bit) {
            remainder -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
    }
    const u64 mantissa = (root << 46) | u64(remainder != 0);
    return FPRound<u16>({false, (value.exponent - int(odd)) / 2, mantissa}, fpcr, fpsr);
}

// Packed ARM NZCV: equal=0110, less=1000, greater=0010, unordered=0011.
inline u32 FPCompare16(u16 a, u16 b, bool exc_on_qnan, FPCR fpcr, FPSR& fpsr) {
    const auto [ta, sa, va] = FPUnpack(a, fpcr, fpsr);
    const auto [tb, sb, vb] = FPUnpack(b, fpcr, fpsr);
    if (ta == FPType::SNaN || tb == FPType::SNaN || ta == FPType::QNaN || tb == FPType::QNaN) {
        if (exc_on_qnan || ta == FPType::SNaN || tb == FPType::SNaN) FPProcessException(FPExc::InvalidOp, fpcr, fpsr);
        return 0x30000000;
    }
    if ((ta == FPType::Zero && tb == FPType::Zero) || a == b) return 0x60000000;
    const u16 aa = ta == FPType::Zero ? FPInfo<u16>::Zero(sa) : a;
    const u16 bb = tb == FPType::Zero ? FPInfo<u16>::Zero(sb) : b;
    const bool less = sa != sb ? sa : sa ? aa > bb : aa < bb;
    return less ? 0x80000000 : 0x20000000;
}
inline u16 FPEqual16(u16 a, u16 b, FPCR fpcr, FPSR& fpsr) {
    return FPCompare16(a, b, false, fpcr, fpsr) == 0x60000000 ? 0xffff : 0;
}
inline u16 FPGreater16(u16 a, u16 b, FPCR fpcr, FPSR& fpsr) {
    return FPCompare16(a, b, true, fpcr, fpsr) == 0x20000000 ? 0xffff : 0;
}
inline u16 FPGreaterEqual16(u16 a, u16 b, FPCR fpcr, FPSR& fpsr) {
    const u32 flags = FPCompare16(a, b, true, fpcr, fpsr);
    return flags == 0x20000000 || flags == 0x60000000 ? 0xffff : 0;
}

inline u16 FPFixedToHalf(u64 a, unsigned bits, bool is_unsigned, unsigned fbits, RoundingMode rounding, FPCR fpcr, FPSR& fpsr) {
    if (bits < 64) a &= (u64(1) << bits) - 1;
    const bool sign = !is_unsigned && (a >> (bits - 1));
    u64 magnitude = sign ? ~a + 1 : a;
    if (bits < 64) magnitude &= (u64(1) << bits) - 1;
    if (!magnitude) return FPInfo<u16>::Zero(false);
    const FPUnpacked value = magnitude >> 63
        ? FPUnpacked{sign, 63 - int(fbits), (magnitude >> 1) | (magnitude & 1)}
        : ToNormalized(sign, -int(fbits), magnitude);
    return FPRound<u16>(value, fpcr, rounding, fpsr);
}

}  // namespace Dynarmic::FP

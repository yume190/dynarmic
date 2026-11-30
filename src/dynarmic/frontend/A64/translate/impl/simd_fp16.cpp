/* This file is part of the dynarmic project.
 * SPDX-License-Identifier: 0BSD
 */
#include <array>
#include "dynarmic/common/fp/rounding_mode.h"
#include "dynarmic/frontend/A64/translate/impl/fp16.h"

namespace Dynarmic::A64 {

bool TranslatorVisitor::FMULX_vec_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPMulX(a, b));
    return true;
}

bool TranslatorVisitor::FMULX_vec_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMulX(a, b); });
}

bool TranslatorVisitor::FCMGE_reg_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPGreaterEqual(a, b));
    return true;
}

bool TranslatorVisitor::FCMGE_reg_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPGreaterEqual(a, b); });
}

bool TranslatorVisitor::FCMGT_reg_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPGreater(a, b));
    return true;
}

bool TranslatorVisitor::FCMGT_reg_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPGreater(a, b); });
}

bool TranslatorVisitor::FMAXNM_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMaxNumeric(a, b); });
}

bool TranslatorVisitor::FADD_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPAdd(a, b); });
}

bool TranslatorVisitor::FMAX_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMax(a, b); });
}

bool TranslatorVisitor::FMINNM_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMinNumeric(a, b); });
}

bool TranslatorVisitor::FSUB_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPSub(a, b); });
}

bool TranslatorVisitor::FMIN_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMin(a, b); });
}

bool TranslatorVisitor::FMUL_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMul(a, b); });
}

bool TranslatorVisitor::FDIV_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPDiv(a, b); });
}

bool TranslatorVisitor::FACGE_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPGreaterEqual(IR::U16(ir.FPAbs(a)), IR::U16(ir.FPAbs(b))));
    return true;
}

bool TranslatorVisitor::FACGE_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPGreaterEqual(IR::U16(ir.FPAbs(a)), IR::U16(ir.FPAbs(b))); });
}

bool TranslatorVisitor::FACGT_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPGreater(IR::U16(ir.FPAbs(a)), IR::U16(ir.FPAbs(b))));
    return true;
}

bool TranslatorVisitor::FACGT_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPGreater(IR::U16(ir.FPAbs(a)), IR::U16(ir.FPAbs(b))); });
}

bool TranslatorVisitor::FABD_1(Vec Vm, Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn), b = V_scalar(16, Vm);
    V_scalar(16, Vd, ir.FPAbs(ir.FPSub(a, b)));
    return true;
}

bool TranslatorVisitor::FABD_3(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorBinary(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPAbs(ir.FPSub(a, b)); });
}

bool TranslatorVisitor::FCMGT_zero_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPGreater(a, ir.Imm16(0)));
    return true;
}

bool TranslatorVisitor::FCMLT_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPGreater(ir.Imm16(0), a));
    return true;
}

bool TranslatorVisitor::FCMGE_zero_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPGreaterEqual(a, ir.Imm16(0)));
    return true;
}

bool TranslatorVisitor::FCMLE_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPGreaterEqual(ir.Imm16(0), a));
    return true;
}

bool TranslatorVisitor::FCMGT_zero_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPGreater(a, ir.Imm16(0)); });
}

bool TranslatorVisitor::FCMLT_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPGreater(ir.Imm16(0), a); });
}

bool TranslatorVisitor::FCMGE_zero_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPGreaterEqual(a, ir.Imm16(0)); });
}

bool TranslatorVisitor::FCMLE_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPGreaterEqual(ir.Imm16(0), a); });
}

bool TranslatorVisitor::FCVTNS_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedS16(a, 0, FP::RoundingMode::ToNearest_TieEven));
    return true;
}

bool TranslatorVisitor::FCVTMS_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsMinusInfinity));
    return true;
}

bool TranslatorVisitor::FCVTAS_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedS16(a, 0, FP::RoundingMode::ToNearest_TieAwayFromZero));
    return true;
}

bool TranslatorVisitor::FCVTPS_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsPlusInfinity));
    return true;
}

bool TranslatorVisitor::FCVTZS_int_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsZero));
    return true;
}

bool TranslatorVisitor::SCVTF_int_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPSignedFixedToHalf(a, 0, FP::RoundingMode::Current));
    return true;
}

bool TranslatorVisitor::FCVTNU_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedU16(a, 0, FP::RoundingMode::ToNearest_TieEven));
    return true;
}

bool TranslatorVisitor::FCVTMU_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsMinusInfinity));
    return true;
}

bool TranslatorVisitor::FCVTAU_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedU16(a, 0, FP::RoundingMode::ToNearest_TieAwayFromZero));
    return true;
}

bool TranslatorVisitor::FCVTPU_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsPlusInfinity));
    return true;
}

bool TranslatorVisitor::FCVTZU_int_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsZero));
    return true;
}

bool TranslatorVisitor::UCVTF_int_1(Vec Vn, Vec Vd) {
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPUnsignedFixedToHalf(a, 0, FP::RoundingMode::Current));
    return true;
}

bool TranslatorVisitor::FCVTNS_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedS16(a, 0, FP::RoundingMode::ToNearest_TieEven); });
}

bool TranslatorVisitor::FCVTMS_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsMinusInfinity); });
}

bool TranslatorVisitor::FCVTAS_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedS16(a, 0, FP::RoundingMode::ToNearest_TieAwayFromZero); });
}

bool TranslatorVisitor::FCVTPS_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsPlusInfinity); });
}

bool TranslatorVisitor::FCVTZS_int_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedS16(a, 0, FP::RoundingMode::TowardsZero); });
}

bool TranslatorVisitor::SCVTF_int_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPSignedFixedToHalf(a, 0, FP::RoundingMode::Current); });
}

bool TranslatorVisitor::FCVTNU_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedU16(a, 0, FP::RoundingMode::ToNearest_TieEven); });
}

bool TranslatorVisitor::FCVTMU_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsMinusInfinity); });
}

bool TranslatorVisitor::FCVTAU_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedU16(a, 0, FP::RoundingMode::ToNearest_TieAwayFromZero); });
}

bool TranslatorVisitor::FCVTPU_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsPlusInfinity); });
}

bool TranslatorVisitor::FCVTZU_int_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPToFixedU16(a, 0, FP::RoundingMode::TowardsZero); });
}

bool TranslatorVisitor::UCVTF_int_3(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPUnsignedFixedToHalf(a, 0, FP::RoundingMode::Current); });
}

bool TranslatorVisitor::FMAXNMP_pair_1(Vec Vn, Vec Vd) {
    const IR::U128 input = V(64, Vn);
    const IR::U16 a = ir.VectorGetElement(16, input, 0), b = ir.VectorGetElement(16, input, 1);
    V_scalar(16, Vd, ir.FPMaxNumeric(a, b));
    return true;
}

bool TranslatorVisitor::FMAXNMP_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorPairwise(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMaxNumeric(a, b); });
}

bool TranslatorVisitor::FADDP_pair_1(Vec Vn, Vec Vd) {
    const IR::U128 input = V(64, Vn);
    const IR::U16 a = ir.VectorGetElement(16, input, 0), b = ir.VectorGetElement(16, input, 1);
    V_scalar(16, Vd, ir.FPAdd(a, b));
    return true;
}

bool TranslatorVisitor::FADDP_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorPairwise(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPAdd(a, b); });
}

bool TranslatorVisitor::FMAXP_pair_1(Vec Vn, Vec Vd) {
    const IR::U128 input = V(64, Vn);
    const IR::U16 a = ir.VectorGetElement(16, input, 0), b = ir.VectorGetElement(16, input, 1);
    V_scalar(16, Vd, ir.FPMax(a, b));
    return true;
}

bool TranslatorVisitor::FMAXP_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorPairwise(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMax(a, b); });
}

bool TranslatorVisitor::FMINNMP_pair_1(Vec Vn, Vec Vd) {
    const IR::U128 input = V(64, Vn);
    const IR::U16 a = ir.VectorGetElement(16, input, 0), b = ir.VectorGetElement(16, input, 1);
    V_scalar(16, Vd, ir.FPMinNumeric(a, b));
    return true;
}

bool TranslatorVisitor::FMINNMP_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorPairwise(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMinNumeric(a, b); });
}

bool TranslatorVisitor::FMINP_pair_1(Vec Vn, Vec Vd) {
    const IR::U128 input = V(64, Vn);
    const IR::U16 a = ir.VectorGetElement(16, input, 0), b = ir.VectorGetElement(16, input, 1);
    V_scalar(16, Vd, ir.FPMin(a, b));
    return true;
}

bool TranslatorVisitor::FMINP_vec_1(bool Q, Vec Vm, Vec Vn, Vec Vd) {
    return FP16VectorPairwise(*this, Q, Vm, Vn, Vd, [&](IR::U16 a, IR::U16 b) { return ir.FPMin(a, b); });
}

bool TranslatorVisitor::FMAXNMV_1(bool Q, Vec Vn, Vec Vd) {
    const IR::U128 input = V(128, Vn);
    std::array<IR::U16, 8> values;
    const size_t lanes = Q ? 8 : 4;
    for (size_t i = 0; i < lanes; ++i) values[i] = ir.VectorGetElement(16, input, i);
    for (size_t count = lanes; count > 1; count /= 2)
        for (size_t i = 0; i < count / 2; ++i) values[i] = ir.FPMaxNumeric(values[2 * i], values[2 * i + 1]);
    V_scalar(16, Vd, values[0]);
    return true;
}

bool TranslatorVisitor::FMAXV_1(bool Q, Vec Vn, Vec Vd) {
    const IR::U128 input = V(128, Vn);
    std::array<IR::U16, 8> values;
    const size_t lanes = Q ? 8 : 4;
    for (size_t i = 0; i < lanes; ++i) values[i] = ir.VectorGetElement(16, input, i);
    for (size_t count = lanes; count > 1; count /= 2)
        for (size_t i = 0; i < count / 2; ++i) values[i] = ir.FPMax(values[2 * i], values[2 * i + 1]);
    V_scalar(16, Vd, values[0]);
    return true;
}

bool TranslatorVisitor::FMINNMV_1(bool Q, Vec Vn, Vec Vd) {
    const IR::U128 input = V(128, Vn);
    std::array<IR::U16, 8> values;
    const size_t lanes = Q ? 8 : 4;
    for (size_t i = 0; i < lanes; ++i) values[i] = ir.VectorGetElement(16, input, i);
    for (size_t count = lanes; count > 1; count /= 2)
        for (size_t i = 0; i < count / 2; ++i) values[i] = ir.FPMinNumeric(values[2 * i], values[2 * i + 1]);
    V_scalar(16, Vd, values[0]);
    return true;
}

bool TranslatorVisitor::FMINV_1(bool Q, Vec Vn, Vec Vd) {
    const IR::U128 input = V(128, Vn);
    std::array<IR::U16, 8> values;
    const size_t lanes = Q ? 8 : 4;
    for (size_t i = 0; i < lanes; ++i) values[i] = ir.VectorGetElement(16, input, i);
    for (size_t count = lanes; count > 1; count /= 2)
        for (size_t i = 0; i < count / 2; ++i) values[i] = ir.FPMin(values[2 * i], values[2 * i + 1]);
    V_scalar(16, Vd, values[0]);
    return true;
}

bool TranslatorVisitor::FSQRT_1(bool Q, Vec Vn, Vec Vd) {
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPSqrt(a); });
}

bool TranslatorVisitor::FMUL_elt_1(Imm<1> L, Imm<1> M, Imm<4> Vmlo, Imm<1> H, Vec Vn, Vec Vd) {
    const IR::U16 element = ir.VectorGetElement(16, V(128, Vmlo.ZeroExtend<Vec>()), concatenate(H, L, M).ZeroExtend());
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPMul(a, element));
    return true;
}

bool TranslatorVisitor::FMULX_elt_1(Imm<1> L, Imm<1> M, Imm<4> Vmlo, Imm<1> H, Vec Vn, Vec Vd) {
    const IR::U16 element = ir.VectorGetElement(16, V(128, Vmlo.ZeroExtend<Vec>()), concatenate(H, L, M).ZeroExtend());
    const IR::U16 a = V_scalar(16, Vn);
    V_scalar(16, Vd, ir.FPMulX(a, element));
    return true;
}

bool TranslatorVisitor::FMUL_elt_3(bool Q, Imm<1> L, Imm<1> M, Imm<4> Vmlo, Imm<1> H, Vec Vn, Vec Vd) {
    const IR::U16 element = ir.VectorGetElement(16, V(128, Vmlo.ZeroExtend<Vec>()), concatenate(H, L, M).ZeroExtend());
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPMul(a, element); });
}

bool TranslatorVisitor::FMULX_elt_3(bool Q, Imm<1> L, Imm<1> M, Imm<4> Vmlo, Imm<1> H, Vec Vn, Vec Vd) {
    const IR::U16 element = ir.VectorGetElement(16, V(128, Vmlo.ZeroExtend<Vec>()), concatenate(H, L, M).ZeroExtend());
    return FP16VectorUnary(*this, Q, Vn, Vd, [&](IR::U16 a) { return ir.FPMulX(a, element); });
}

}  // namespace Dynarmic::A64

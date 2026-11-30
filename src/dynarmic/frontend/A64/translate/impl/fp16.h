/* This file is part of the dynarmic project.
 * SPDX-License-Identifier: 0BSD
 */
#pragma once

#include "dynarmic/frontend/A64/translate/impl/impl.h"

namespace Dynarmic::A64 {

// Only active lanes execute floating operations: evaluating padding lanes can add
// spurious exceptions (for example a reciprocal or division of padding zeroes).
template<typename Operation>
bool FP16VectorUnary(TranslatorVisitor& v, bool Q, Vec Vn, Vec Vd, Operation operation) {
    const IR::U128 source = v.V(128, Vn);
    IR::U128 result = v.ir.ZeroVector();
    for (size_t lane = 0; lane < (Q ? 8 : 4); ++lane) {
        const IR::U16 a = v.ir.VectorGetElement(16, source, lane);
        result = v.ir.VectorSetElement(16, result, lane, operation(a));
    }
    v.V(Q ? 128 : 64, Vd, result);
    return true;
}

template<typename Operation>
bool FP16VectorBinary(TranslatorVisitor& v, bool Q, Vec Vm, Vec Vn, Vec Vd, Operation operation) {
    const IR::U128 a = v.V(128, Vn), b = v.V(128, Vm);
    IR::U128 result = v.ir.ZeroVector();
    for (size_t lane = 0; lane < (Q ? 8 : 4); ++lane) {
        const IR::U16 x = v.ir.VectorGetElement(16, a, lane), y = v.ir.VectorGetElement(16, b, lane);
        result = v.ir.VectorSetElement(16, result, lane, operation(x, y));
    }
    v.V(Q ? 128 : 64, Vd, result);
    return true;
}

template<typename Operation>
bool FP16VectorPairwise(TranslatorVisitor& v, bool Q, Vec Vm, Vec Vn, Vec Vd, Operation operation) {
    const IR::U128 a = v.V(128, Vn), b = v.V(128, Vm);
    const size_t lanes = Q ? 8 : 4;
    IR::U128 result = v.ir.ZeroVector();
    for (size_t lane = 0; lane < lanes; ++lane) {
        const auto& source = lane < lanes / 2 ? a : b;
        const size_t index = (lane % (lanes / 2)) * 2;
        const IR::U16 x = v.ir.VectorGetElement(16, source, index), y = v.ir.VectorGetElement(16, source, index + 1);
        result = v.ir.VectorSetElement(16, result, lane, operation(x, y));
    }
    v.V(Q ? 128 : 64, Vd, result);
    return true;
}

}  // namespace Dynarmic::A64

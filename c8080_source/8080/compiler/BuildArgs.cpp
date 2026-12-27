/*
 * c8080 compiler
 * Copyright (c) 2025 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Compiler.h"
#include "SaveReg.h"
#include "PushMainPopDe.h"

namespace I8080 {

enum BuildArgsMode {
    BAM_ANY,
    BAM_A_MAIN,
    BAM_B_MAIN,
};

bool Compiler::Case_Args2_MM(CNodePtr &a, CNodePtr &b, AsmRegister main, AsmRegister alt, unsigned bam,
                             bool no_b_stack) {
    if (bam == BAM_A_MAIN && main == R8_A) {
        if (no_b_stack)
            return false;
        Build(a, R8_A);
        out.push_reg(R16_AF);
        Build(b, R8_A);
        out.ld_r8_r8(R8_D, R8_A);
        out.pop_reg(R16_AF);
        return true;
    }

    Build(a, main);
    PushMainPopDe sr(out, main, b->compiler.Get(main));  // or LD D, A or EX HL, DE
    Build(b, main);
    bool cancel = (sr.enabled && no_b_stack);
    sr.PopDe();
    if (bam == BAM_A_MAIN)
        out.ex_hl_de();
    return !cancel;
}

bool Compiler::Case_Args2_MA(CNodePtr &a, CNodePtr &b, AsmRegister main, AsmRegister alt, unsigned bam,
                             bool no_b_stack) {
    if (!b->compiler.alt.able)
        return false;

    if (bam == BAM_B_MAIN && main == R8_A) {
        if (no_b_stack)
            return false;
        Build(a, R8_A);
        out.push_reg(R16_AF);
        Build(b, R8_D);
        out.ld_r8_r8(R8_A, R8_D);
        out.pop_reg(R16_DE);
        return true;
    }

    Build(a, main);
    SaveReg sr(out, b->compiler.alt, main);
    Build(b, alt);
    bool cancel = (sr.enabled && no_b_stack);
    sr.Pop();
    if (bam == BAM_B_MAIN)
        out.ex_hl_de();
    return !cancel;
}

bool Compiler::Case_Args2_AM(CNodePtr &a, CNodePtr &b, AsmRegister main, AsmRegister alt, unsigned bam,
                             bool no_b_stack) {
    if (!a->compiler.alt.able)
        return false;

    if (bam == BAM_A_MAIN && main == R8_A) {
        if (no_b_stack)
            return false;
        Build(a, R8_D);
        out.push_reg(R16_DE);
        Build(b, R8_A);
        out.ld_r8_r8(R8_D, R8_A);
        out.pop_reg(R16_AF);
        return true;
    }

    Build(a, alt);
    SaveReg sr(out, b->compiler.main, alt);
    Build(b, main);
    bool cancel = (sr.enabled && no_b_stack);
    sr.Pop();
    if (bam == BAM_A_MAIN)
        out.ex_hl_de();
    return !cancel;
}

void Compiler::BuildArgs2(const CNodePtr &node, AsmRegister reg, CNodePtr &a, CNodePtr &b, AsmRegister main,
                          AsmRegister alt, bool can_swap) {
    if (out.measure) {
        assert(out.measure_metric == 0);
        assert(out.measure_regs == 0);
        out.measure_args_id = 0;

        // CNT_POP can only appear in node->a.
        // Evaluate node->b first, as it contains the matching CNT_PUSH.
        if (!a->IsPop()) {
            MeasureArgsBegin();
            if (Case_Args2_MM(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN))
                MeasureArgsEnd(0x01);
            MeasureArgsBegin();
            if (Case_Args2_AM(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN))
                MeasureArgsEnd(0x02);
            MeasureArgsBegin();
            if (Case_Args2_MA(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN))
                MeasureArgsEnd(0x03);
        }

        // CNT_PUSH can only appear in node->a.
        // Do not wrap its evaluation in push/pop, as it leaves a value on the stack itself.
        bool a_is_push = a->IsPush();
        MeasureArgsBegin();
        if (Case_Args2_MM(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN, a_is_push))
            MeasureArgsEnd(0x11);
        MeasureArgsBegin();
        if (Case_Args2_AM(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN, a_is_push))
            MeasureArgsEnd(0x12);
        MeasureArgsBegin();
        if (Case_Args2_MA(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN, a_is_push))
            MeasureArgsEnd(0x13);

        assert(out.measure_args_id != 0);
        out.measure_metric = out.measure_args_metric;
        out.measure_regs = out.measure_args_regs;
        return;
    }

    unsigned args = node->compiler.Get(reg).args;
    switch (args) {
        case 0x01:
            Case_Args2_MM(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN);
            break;
        case 0x02:
            Case_Args2_AM(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN);
            break;
        case 0x03:
            Case_Args2_MA(a, b, main, alt, can_swap ? BAM_ANY : BAM_A_MAIN);
            break;
        case 0x11:
            Case_Args2_MM(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN);
            break;
        case 0x12:
            Case_Args2_AM(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN);
            break;
        case 0x13:
            Case_Args2_MA(b, a, main, alt, can_swap ? BAM_ANY : BAM_B_MAIN);
            break;
        default:
            C_ERROR_INTERNAL(node->e, __PRETTY_FUNCTION__);
    }
}

}  // namespace I8080

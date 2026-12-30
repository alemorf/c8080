/*
 * c8080 compiler
 * Copyright (c) 2026 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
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

#include "index.h"

static inline bool PrepareAddConstantChain2(CNodePtr &a, CNodePtr &b) {
    if (a->type == CNT_OPERATOR && a->operator_code == COP_ADD && b->IsConstNode()) {
        // Replace
        // CNT_OPERATOR.COP_ADD(CNT_OPERATOR.COP_ADD(X, CONST_A), CONST_B) == (X + C1) + C2
        // with:
        // CNT_OPERATOR.COP_ADD(CNT_OPERATOR.COP_ADD(CONST_B, CONST_A), X) == (C2 + C1) + X
        if (!a->a->IsConstNode() && a->b->IsConstNode()) {
            swap(a->a, b);
            return true;
        }

        // Replace
        // CNT_OPERATOR.COP_ADD(CNT_OPERATOR.COP_ADD(CONST_A, X), CONST_B) == (C1 + X) + C2
        // with:
        // CNT_OPERATOR.COP_ADD(CNT_OPERATOR.COP_ADD(CONST_A, CONST_B), X) == (C1 + C2) + X
        if (a->a->IsConstNode() && !a->b->IsConstNode()) {
            swap(a->b, b);
            return true;
        }
    }
    return false;
}

bool PrepareAddConstantChain(Prepare &, CNodePtr &node) {
    if (node->type == CNT_OPERATOR && node->operator_code == COP_ADD) {
        if (PrepareAddConstantChain2(node->a, node->b))
            return true;
        if (PrepareAddConstantChain2(node->b, node->a))
            return true;
    }
    return false;
}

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

#include "index.h"
#include "../c/tools/getnumberasuint64.h"

// Operation A[B] for stack variables is parsed into ADD(STACK_ADDRESS(A), B).

static inline bool IsStackAddressNode(const CNodePtr &node) {
    return node->type == CNT_STACK_ADDRESS || node->type == CNT_ARG_STACK_ADDRESS;
}

static inline CNodePtr FindInnerStackAddress(const CNodePtr &node) {
    if (node->type == CNT_OPERATOR && node->operator_code == COP_ADD) {
        if (IsStackAddressNode(node->a))
            return node->a;
        if (IsStackAddressNode(node->b))
            return node->b;
        CNodePtr result = FindInnerStackAddress(node->a);
        if (result)
            return result;
        return FindInnerStackAddress(node->b);
    }
    return nullptr;
}

static inline bool Prepare8080AddWithStackAddress2(const CNodePtr &a, const CNodePtr &b) {
    if (b->type == CNT_NUMBER) {
        // Replace
        // ADD(STACK_ADDRESS(A), B)   or ARG_STACK_ADDRESS
        // with
        // STACK_ADDRESS(A + B)

        if (IsStackAddressNode(a)) {
            a->number.u += GetNumberAsUint64(b);
            return true;
        }

        // Replace
        // ADD(ADD(STACK_ADDRESS(A), C), B)   or ARG_STACK_ADDRESS
        // with
        // ADD(STACK_ADDRESS(A + B), C)

        CNodePtr x = FindInnerStackAddress(a);
        if (x) {
            x->number.u += GetNumberAsUint64(b);
            return true;
        }
    }
    return false;
}

bool PrepareAddWithStackAddress(Prepare &, CNodePtr &node) {
    if (node->type == CNT_OPERATOR && node->operator_code == COP_ADD) {
        if (Prepare8080AddWithStackAddress2(node->a, node->b)) {
            DeleteNodeSaveType(node, 'a');
            return true;
        }
        if (Prepare8080AddWithStackAddress2(node->b, node->a)) {
            DeleteNodeSaveType(node, 'b');
            return true;
        }
    }
    return false;
}

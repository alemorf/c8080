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
#include "../c/cnodelist.h"
#include "../c/tools/makecnode.h"
#include "../c/tools/nodeisnumber.h"

static CNodePtr MakePointerToArrayItem(const CVariablePtr &variable, uint64_t offset, const CErrorPosition &e) {
    CNodePtr result = CNODE({CNT_LOAD_VARIABLE, ctype : variable->type, variable : variable, e : e});

    if (offset == 0)
        return result;

    return CNODE({
        CNT_OPERATOR,
        a : result,
        b : MakeCNodeNumberSizeT(offset, e),
        ctype : variable->type,
        operator_code : COP_ADD,
        e : e
    });
}

static bool IsPointerBased(const CType &type) {
    for (size_t i = type.pointers.size(); i > 0; i--)
        if (!type.pointers[i - 1].is_array)
            return true;
    return false;
}

// C parser stores local arrays as CNT_DECLARE_VARIABLE.
// Its initialization is in node->variable->body.
// The code generator does not support array initialization in node->variable->body.
// Must be replaced with a sequence of:
// OPERATOR.SET(DEADDR(OPERATOR.ADD(LOAD_VARIABLE(variable), offset)), item)
// and
// FUNCTION_CALL(memset, ...) for the zero-initialized tail.

static bool PrepareLocalArrayInit(Prepare &p, CNodePtr &node) {
    CVariablePtr variable;
    std::swap(variable, node->variable);
    CErrorPosition e = node->e;
    CNodePtr src;
    std::swap(src, variable->body);

    CNodePtr dest = node;
    CNodePtr saved_next_node;
    std::swap(saved_next_node, dest->next_node);

    uint64_t string_size = 0, item_size = 0;
    if (IsPointerBased(node->ctype)) {
        item_size = C_SIZEOF_POINTER;
    } else {
        item_size = node->ctype.SizeOfBase(node->e);
        if (!node->ctype.pointers.empty() && node->ctype.pointers[0].is_array && node->ctype.pointers[0].array_size &&
            item_size == 1)
            string_size = node->ctype.pointers[0].array_size;
    }

    const size_t total_size = node->ctype.SizeOf(e);
    assert(total_size);  // Иначе останется CNT_DECLARE_VARIABLE. Но массив нулевого размера с инициализацией не бывает.

    uint64_t offset = 0;

    // TODO: Написать оптимизатор заменяющий вызов memset на более короткий код. Если осталось 2 байта, то
    // использовать var = 0.

    // TODO: Возможно не нужно вызывать memset

    // TODO: Сделать константный массив и копировать из него

    dest->type = CNT_FUNCTION_CALL;
    dest->variable = p.programm.memset;
    if (!dest->variable->function_arguments.empty())
        dest->ctype = dest->variable->function_arguments[0]->type;
    dest->a = MakePointerToArrayItem(variable, 0, e);
    dest->a->next_node = MakeCNodeNumberSizeT(0, e);
    dest->a->next_node->next_node = MakeCNodeNumberSizeT(total_size, e);

    while (src) {
        CNodePtr src_next = src->next_node;
        src->next_node = nullptr;

        if (src->type == CNT_IMMEDIATE_STRING && string_size != 0) {
            uint64_t size = std::min(string_size, (uint64_t)src->const_string->text.size());
            if (size > 0) {
                src->type = CNT_CONST_STRING;
                if (node->type != CNT_DECLARE_VARIABLE) {
                    dest->next_node = CNODE({e : e});
                    dest = dest->next_node;
                }
                dest->type = CNT_FUNCTION_CALL;
                dest->variable = p.programm.memcpy;
                if (!dest->variable->function_arguments.empty())
                    dest->ctype = dest->variable->function_arguments[0]->type;
                dest->a = MakePointerToArrayItem(variable, offset, e);
                dest->a->next_node = src;
                dest->a->next_node->next_node = MakeCNodeNumberSizeT(size, node->e);
            }
            offset += string_size;
        } else {
            if (!NodeIsNumber0(src)) {
                if (node->type != CNT_DECLARE_VARIABLE) {
                    dest->next_node = CNODE({e : e});
                    dest = dest->next_node;
                }
                dest->type = CNT_OPERATOR;
                dest->operator_code = COP_SET;
                dest->a = MakeCNodeDeaddr2(MakePointerToArrayItem(variable, offset, e));
                dest->b = src;
                dest->ctype = src->ctype;
            }
            offset += item_size;
        }

        src = src_next;
    }

    dest->next_node = saved_next_node;
    return true;
}

bool PrepareLocalVariablesInit(Prepare &p, CNodePtr &node) {
    if (!p.programm.memset || !p.programm.memcpy)
        return false;

    if (node->type == CNT_DECLARE_VARIABLE && node->variable->body != nullptr && !node->variable->type.flag_static) {
        if (node->ctype.IsArray())
            return PrepareLocalArrayInit(p, node);

        // TODO: Структура

        // C parser stores local variables as CNT_DECLARE_VARIABLE.
        // Its initialization is in node->variable->body.
        // The code generator does not support variable initialization in node->variable->body.
        // Must be replaced with:
        // OPERATOR.SET(LOAD_VARIABLE(variable), variable->body)

        node->type = CNT_OPERATOR;
        node->operator_code = COP_SET;
        node->a = CNODE({CNT_LOAD_VARIABLE, ctype : node->ctype, variable : node->variable, e : node->e});
        node->b = node->variable->body;
        node->variable->body = nullptr;
        return true;
    }
    return false;
}

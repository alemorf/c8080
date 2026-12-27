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

static CNodePtr MakeNumber(uint64_t number, const CErrorPosition &e) {
    return CNODE({CNT_NUMBER, ctype : CType{CBT_SIZE}, number : {u : number}, e : e});
}

static CNodePtr MakePointerToArrayItem(const CVariablePtr &variable, uint64_t offset, const CErrorPosition &e) {
    CNodePtr result = CNODE({CNT_LOAD_VARIABLE, ctype : variable->type, variable : variable, e : e});

    if (offset == 0)
        return result;

    return CNODE(
        {CNT_OPERATOR, a : result, b : MakeNumber(offset, e), ctype : variable->type, operator_code : COP_ADD, e : e});
}

static size_t GetCountWoZeroTail(CNodePtr node) {
    size_t count = 0;
    for (size_t i = 0; node; node = node->next_node, i++)
        if (!NodeIsNumber0(node))
            count = i + 1;
    return count;
}

static uint64_t SizeOfArrayElement(const CType &type, const CErrorPosition &e) {
    for (size_t i = type.pointers.size(); i > 0; i--)
        if (!type.pointers[i - 1].is_array)
            return C_SIZEOF_POINTER;
    return type.SizeOfBase(e);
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

    const size_t item_size = SizeOfArrayElement(node->ctype, e);
    const size_t total_size = node->ctype.SizeOf(e);
    assert(total_size);  // Иначе останется CNT_DECLARE_VARIABLE. Но массив нулевого размера с инициализацией не бывает.

    // TODO: Сделать константный массив и копировать из него

    size_t i, count = GetCountWoZeroTail(src);
    uint64_t offset = 0;
    for (i = 0; i < count; i++) {
        if (offset > 0) {
            dest->next_node = CNODE({e : e});
            dest = dest->next_node;
        }
        dest->type = CNT_OPERATOR;
        dest->operator_code = COP_SET;
        dest->a = MakeCNodeDeaddr2(MakePointerToArrayItem(variable, offset, e));
        assert(src);
        dest->b = src;
        dest->ctype = src->ctype;

        offset += item_size;

        src = src->next_node;
        dest->b->next_node = nullptr;
    }

    if (offset < total_size && p.programm.memset) {
        if (offset > 0) {
            dest->next_node = CNODE({e : e});
            dest = dest->next_node;
        }
        // TODO: Написать оптимизатор заменяющий вызов memset на более короткий код. Если осталось 2 байта, то
        // использовать var = 0.
        dest->type = CNT_FUNCTION_CALL;
        dest->ctype = CType{CBT_VOID};
        dest->variable = p.programm.memset;
        dest->a = MakePointerToArrayItem(variable, offset, e);
        dest->a->next_node = MakeNumber(0, e);
        dest->a->next_node->next_node = MakeNumber(total_size - offset, e);
        if (!p.programm.memset->type.function_args.empty())
            dest->ctype = p.programm.memset->type.function_args[0].type;
    }

    dest->next_node = saved_next_node;
    return true;
}

bool PrepareLocalVariablesInit(Prepare &p, CNodePtr &node) {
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

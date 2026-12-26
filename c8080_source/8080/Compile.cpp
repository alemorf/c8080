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

#include "compiler/Compiler.h"
#include <assert.h>

namespace I8080 {

bool ParseOutputFormat(enum OutputFormat &result, CString str) {
    if (0 == str.CaseCmp("i1080")) {
        result = OF_I1080;
        return true;
    }
    if (0 == str.CaseCmp("cpm")) {
        result = OF_CPM;
        return true;
    }
    if (0 == str.CaseCmp("rks")) {
        result = OF_RKS;
        return true;
    }
    return false;
}

void RegisterProhibitedOutputNames(CProgramm &programm) {
    static const char *prohibited_output_names[] = {
        // These names conflicts with static headers
        "__begin",
        "__entry",
        "__bss",
        "__end",

        // These names conflicts with the assembler
        // Example:
        //      ld a, (a)
        //   a: db 10

        // Built-in SjASMPlus macros and counters
        "__date__",
        "__time__",
        "__line__",
        "__file__",
        "__pass__",
        "__version__",
        "__errors__",
        "__warnings__",
        "__counter__",

        // 8-bit registers
        "a",
        "b",
        "c",
        "d",
        "e",
        "f",
        "h",
        "l",
        "i",
        "r",

        // Undocumented 8-bit index register halves (all SjASMPlus aliases)
        "ixh",
        "ixl",
        "hx",
        "lx",
        "xh",
        "xl",
        "iyh",
        "iyl",
        "hy",
        "ly",
        "yh",
        "yl",

        // 16-bit register pairs
        "af",
        "bc",
        "de",
        "hl",
        "sp",
        "ix",
        "iy",

        // Condition flags (conflict in jp/call/ret/jr; "c" is already listed above)
        "z",
        "nz",
        "nc",
        "po",
        "pe",
        "p",
        "m",

        // Built-in SjASMPlus unary and functional expression operators
        "high",
        "low",
        "lsb",
        "msb",
        "not",
        "abs",
        "exist",
        "sizeof",
        "pair",
        "u8",
        "i8",
        "u16",
        "i16",
        "u24",
        "i24",
        "u32",
        "i32",

        // Built-in SjASMPlus binary expression operators
        "mod",
        "shl",
        "shr",
        "and",
        "or",
        "xor",
    };

    for (auto name : prohibited_output_names)
        programm.AddOutputName(name);
}

void Compile(CParser &parser, CProgramm &programm, OutputFormat output_format, CString output_file_bin,
             CString asm_file_name) {
    Compiler compile(programm);
    compile.Compile(parser, output_format, output_file_bin, asm_file_name);
}

}  // namespace I8080

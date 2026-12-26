/*
 * c8080 stdlib
 * Copyright (c) 2026 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <string.h>

int8_t __global strncmp(const char *, const char *, size_t) {
    asm {
__a_3_strncmp=0
        ex   hl, de
__a_2_strncmp=$+1
        ld   bc, 0
__a_1_strncmp=$+1
        ld   hl, 0
strncmp_1:
        ld   a, d
        or   e
        ret  z
        ld   a, (bc)
        cp   (hl)
        jp   nz, strncmp_2
        inc  hl
        inc  bc
        dec  de
        or   a
        jp   nz, strncmp_1
        ret
strncmp_2:
        ccf
        sbc  a
        ret  c
        inc  a
    }
}

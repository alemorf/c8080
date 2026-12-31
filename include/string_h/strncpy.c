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

char *__global strncpy(char *, const char *, size_t) {
    asm {
__a_3_strncpy=0    ; hl - size
__a_2_strncpy=$+1
        ld   bc, 0 ; bc - source
__a_1_strncpy=$+1
        ld   de, 0 ; de - destination
        push de
strncpy_1:
        ld   a, h
        or   l
        jp   z, strncpy_2
        dec  hl
        ld   a, (bc)
        ld   (de), a
        inc  de
        or   a
        jp   z, strncpy_1
        inc  bc
        jp   strncpy_1
strncpy_2:
        pop  hl
    }
}

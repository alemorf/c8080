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

void *__global memchr(const void *, uint8_t, size_t) {
    asm {
__a_3_memchr=0
        ex   hl, de
__a_1_memchr=$+1
        ld   hl, 0
        inc  d
        xor  a
        or   e
__a_2_memchr=$+1
        ld   a, 0
        jp   z, memchr_2
memchr_1:
        cp   (hl)
        ret  z
        inc  hl
        dec  e
        jp   nz, memchr_1
memchr_2:
        dec  d
        jp   nz, memchr_1
        ex   hl, de
    }
}

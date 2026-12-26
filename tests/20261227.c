/*
 * c8080 tests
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

#include <stdio.h>

static int f_call_count;

static unsigned f() {
    return f_call_count++;
}

static unsigned add_val(unsigned a, unsigned b) {
    return a + b;
}

int main(int, char **) {
    volatile char array[2];

    // CONST INDEX

    array[1] = 5;

#ifndef __GNUC__
    asm("test_start=$");
#endif

    array[1] += 10;

#ifndef __GNUC__
    // ld hl, (0FFFFh & ((main_array) + (2)))
    // ld de, 10
    // add hl, de
    // ld (0FFFFh & ((main_array) + (2))), hl
    asm(" .assert $ - test_start <= 10");
#endif

    printf("%u\n", array[1]);  // ASSERT:15

    // CALCULATED INDEX

    volatile unsigned array16[2];
    f_call_count = 0;
    array16[0] = 31;
    array16[1] = 42;
    array16[f()] += add_val(2, 3);
    unsigned result16 = (array16[f()] += add_val(1, 5));
    printf("%u %u %u %u\n", array16[0], array16[1], result16, f_call_count);  // ASSERT:36 48 48 2

    // call f_0
    // add hl, hl
    // ld de, main_array16
    // add hl, de
    // push hl
    // ld e, (hl)
    // inc hl
    // ld d, (hl)
    // push de
    // ld hl, 2
    // ld (__a_1_add_val), hl
    // ld hl, 3
    // call add_val
    // pop de
    // add hl, de
    // ex hl, de
    // pop hl
    // ld (hl), e
    // inc hl
    // ld (hl), d

    f_call_count = 0;
    array[f()] += f();

    // CALCULATED INDEX

    volatile long array32[2];
    f_call_count = 0;
    array32[0] = 11;
    array32[1] = 22;
    array32[f()] += add_val(2, 3);
    long result = (array32[f()] += add_val(1, 5));
    printf("%lu %lu %lu %u\n", array32[0], array32[1], result, f_call_count);  // ASSERT:16 28 28 2

    // call f_0
    // add hl, hl
    // add hl, hl
    // ld de, main_array32
    // add hl, de
    // push hl
    // call __o_load_32
    // push de
    // push hl
    // ld hl, 2
    // ld (__a_1_add_val), hl
    // ld hl, 3
    // call add_val
    // ld de, 0
    // call __o_add_32
    // call __o_set_32

    return 0;
}

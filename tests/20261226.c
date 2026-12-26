/*
 * c8080 stdlib
 * Copyright (c) 2025 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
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

#ifdef __C8080_COMPILER
#define static_assert(X) typedef char[(X) ? 1 : -1];
#else
#include <assert.h>
#endif

#include <stdio.h>
#include <stdint.h>

void hx(int x) {
    putchar(x);
}
void High(int x) {
    hx(x);
}

int main(int, char **) {
    int8_t i = -1;
    int j = i < 2;
    printf("%d\n", i < 2);  // ASSERT:1

    uint8_t u = 1;
    int16_t r;
    r = -u;
    printf("%d\n", r);  // ASSERT:-1
    r = ~u;
    printf("%d\n", r);  // ASSERT:-2

    volatile int a = -30000, b = 30000;
    printf("%d\n", a < b);  // ASSERT:1
    printf("%d\n", b < a);  // ASSERT:0

    a = -20000;
    b = -10000;
    printf("%d\n", a < b);  // ASSERT:1
    printf("%d\n", b < a);  // ASSERT:0

    a = -32767 - 1;
    b = 32767;
    printf("%d\n", a < b);  // ASSERT:1
    printf("%d\n", a < a);  // ASSERT:0

    volatile int32_t a32 = -0x60000000L, b32 = 0x60000000L;
    printf("%d\n", a32 < b32);  // ASSERT:1
    printf("%d\n", b32 < a32);  // ASSERT:0

    a32 = -0x20000000L;
    b32 = -0x10000000L;
    printf("%d\n", a32 < b32);  // ASSERT:1
    printf("%d\n", b32 < a32);  // ASSERT:0

    a32 = -0x00010002L;
    b32 = -0x00010001L;
    printf("%d\n", a32 < b32);  // ASSERT:1
    printf("%d\n", b32 < a32);  // ASSERT:0

    a32 = 0x7FFFFFFFL;
    b32 = -0x7FFFFFFFL - 1;
    printf("%d\n", b32 < a32);  // ASSERT:1
    printf("%d\n", a32 < b32);  // ASSERT:0
    printf("%d\n", b32 < b32);  // ASSERT:0

    High('B');  // ASSERT:B

    return 1;
}

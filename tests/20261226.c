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

#ifdef __C8080_COMPILER
#define static_assert(X) typedef char[(X) ? 1 : -1];
#else
#include <assert.h>
#endif

#include <stdio.h>
#include <stdint.h>

void hx(int x) {
    printf("%c\n", x);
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

    uint16_t x, y;
    x = 0;
    y = 3 || x;
    printf("%d\n", y);  // ASSERT:1
    if (4 || x)
        printf("OK\n");  // ASSERT:OK
    else
        printf("NOT OK\n");
    y = x || 5;
    printf("%d\n", y);  // ASSERT:1
    if (x || 6)
        printf("OK\n");  // ASSERT:OK
    else
        printf("NOT OK\n");

    x = 7;
    y = 0 && x;
    printf("%d\n", y);  // ASSERT:0
    if (0 && x)
        printf("OK\n");  // ASSERT:NOT OK
    else
        printf("NOT OK\n");
    y = 2 && x;
    printf("%d\n", y);  // ASSERT:1
    if (2 && x)
        printf("OK\n");  // ASSERT:OK
    else
        printf("NOT OK\n");
    y = x && 0;
    printf("%d\n", y);  // ASSERT:0
    if (x && 0)
        printf("OK\n");  // ASSERT:NOT OK
    else
        printf("NOT OK\n");

    static int array[3] = {1, 2, 3};
    printf("%d %d %d\n", array[0], array[1], array[2]);  // ASSERT: 1 2 3

    return 0;
}

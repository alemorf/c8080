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
#include <stdint.h>

volatile int one = 1;
volatile int two = 2;
char def[] = "DEF";

static void test(void) {
    long zarray[16] = {0};
    printf("%ld %ld %ld\n", zarray[0], zarray[9], zarray[15]);
    // ASSERT: 0 0 0
    zarray[0] = 0x7FFFFFFF;
    zarray[9] = 0x7FFFFFFF;
    zarray[15] = 0x7FFFFFFF;

    int array[] = {one, 0, one + two, 0};
    const unsigned count = sizeof(array) / sizeof(array[0]);
    printf("%d %d %d %d %u\n", array[0], array[1], array[2], array[3], count);
    // ASSERT: 1 0 3 0 4
    array[0] = 10;
    array[1] = 11;
    array[2] = 12;
    array[3] = 13;

    const char *sarray[4] = {"ABC", def, "GHI"};
    printf("%s %s %s %d\n", sarray[0], sarray[1], sarray[2], sarray[3] == 0);
    // ASSERT: ABC DEF GHI 1
    sarray[0] = "?";
    sarray[1] = "?";
    sarray[2] = "?";
    sarray[3] = "?";

    int m[4][2][2] = {{{1}}, {{2, 3}}};
    printf("%d %d %d %d\n", m[0][0][0], m[0][0][1], m[1][0][0], m[1][0][1]);
    // ASSERT: 1 0 2 3

    // ASSERT: 0 0 0
    // ASSERT: 1 0 3 0 4
    // ASSERT: ABC DEF GHI 1
    // ASSERT: 1 0 2 3
}

int main(int, char **) {
    test();
    test();
    return 0;
}

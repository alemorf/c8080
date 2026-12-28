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

unsigned f_count = 0;

static unsigned f() {
    return f_count++;
}

int main(int, char **) {
    uint8_t d[3];
    int i = 1, k = 2;
    d[2] = 100;
    d[i + 1] -= k + i;
    printf("%u\n", d[2]);  // ASSERT: 97

    int8_t s = 5;
    int r;
    r = -s / 2;
    printf("%d\n", r);  // ASSERT: -2

    int8_t a = 100, b = -100;
    printf("%d\n", a > b);  // ASSERT: 1

    uint8_t array[] = {1, 6};
    f_count = 0;
    array[f()]++;
    printf("%u %u %u\n", array[0], array[1], f_count);  // ASSERT: 2 6 1

    uint16_t array16[] = {
        10,
        60,
    };
    f_count = 0;
    array16[f()]++;
    printf("%u %u %u\n", array16[0], array16[1], f_count);  // ASSERT: 11 60 1

    for (int a[2] = {1, 2}; a[0] < 2; a[0]++)
        printf("%u %u\n", a[0], a[1]);  // ASSERT: 1 2

    long a32 = 5, b32 = 7;
    printf("%d\n", a32 == b32);  // ASSERT: 0
    printf("%d\n", a32 < b32);   // ASSERT: 1
    printf("%d\n", a32 <= b32);  // ASSERT: 1
    printf("%d\n", a32 > b32);   // ASSERT: 0
    printf("%d\n", a32 >= b32);  // ASSERT: 0

    char text1[10] = "Hello";
    printf("%s %u %u\n", text1, text1[6], text1[9]);  // ASSERT: Hello 0 0

    char text2[] = {
        "Good",
    };
    printf("%s %u\n", text2, sizeof(text2));  // ASSERT: Good 5

    char text3[4] =
        "Tr"
        "im";
    printf("%c %u\n", text3[3], sizeof(text3));  // ASSERT: m 4

    return 0;
}

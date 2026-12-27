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
    printf("%d", a > b);  // ASSERT: 1

    return 0;
}

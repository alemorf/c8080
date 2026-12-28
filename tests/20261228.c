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
    int8_t a = 5;
    printf("%d %d\n", a > 127, a <= 127);                // ASSERT: 0 1
    printf("%d %d\n", a > 32767, a <= 32767);            // ASSERT: 0 1
    printf("%d %d\n", a > 2147483647, a <= 2147483647);  // ASSERT: 0 1

    int8_t r;
    r = +a;
    printf("%d\n", r);  // ASSERT: 5

    char s1[2][4] = {"ab", "cde"};
    printf("%s %s\n", s1[0], s1[1]);  // ASSERT: ab cde

    char s2[2][4] = {{"ab"}, "cde"};
    printf("%s %s\n", s2[0], s2[1]);  // ASSERT: ab cde

    char s3[2][4] = {{'a', 'b'}, "cde"};
    printf("%s %s\n", s3[0], s3[1]);  // ASSERT: ab cde

    char s4[2][4] = {{"abc"}, "cde"};
    printf("%s %s\n", s4[0], s4[1]);  // ASSERT: abc cde

    char s5[1][2][4] = {{{"abc"}, "cde"}};
    printf("%s %s\n", s5[0][0], s5[0][1]);  // ASSERT: abc cde

    char s6[3][4] = {"", "abcd", "x"};
    printf("[%s] %s\n", s6[0], s6[1]);  // ASSERT: [] abcdx

    return 0;
}

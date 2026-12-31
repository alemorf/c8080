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

void p(char *s) {
    printf("%s", s);
}

int main(int, char **) {
#ifdef __GNUC__
    printf("Hello\n");  // Segmentation fault
#else
    "hello\n"[0] = 'H';
    printf("hello\n");  // ASSERT: Hello
#endif

    char *q = "zz";
    char *a[2] = {"ab", "cde"};
    p("ab\n");  // ASSERT: ab

    short m[3][10] = {{0}};
    m[1][2] = 7;
    m[0][0] = 11;
    printf("%d\n", (int)(m + 1) - (int)m);  // ASSERT: 20

    printf("%d\n", **m);                    // ASSERT: 11
    printf("%d\n", (*(m + 1))[2]);          // ASSERT: 7
    printf("%d\n", *(*(m + 1) + 2));        // ASSERT: 7
    printf("%d\n", (int)sizeof(*(m + 1)));  // ASSERT: 20

    return 0;
}

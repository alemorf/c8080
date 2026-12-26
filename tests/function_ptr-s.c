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

extern int (*ptr)(int);

int test(int a) {
    printf("test %i\n", a);
    if (a < 0)
        test(-a);
}

int (*a)(int) = test;
int (*b)(int) = &test;

int main(int, char **) {
    int (*ptr)(int);
    ptr = test;
    ptr = &test;
#ifndef __GNUC__
    ptr = &(&test);
#endif

    ptr(-5);
    // ASSERT:test -5
    // ASSERT:test 5

    (*ptr)(-11);
    // ASSERT:test -11
    // ASSERT:test 11

    a(25);
    // ASSERT:test 25

    (*b)(-110);
    // ASSERT:test -110
    // ASSERT:test 110

#ifndef __GNUC__
    (**b)(-512);
#else
    (*b)(-512);
#endif
    // ASSERT:test -512
    // ASSERT:test 512

    return 0;
}

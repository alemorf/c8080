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

#define A 5

int main(int, char **) {
#if A == 1
#error A1
#elif A <= 2
#error A2
#elif A <= 3
#error A3
#elif A <= 4
#error A4
#else
    puts("CHECK 1");  // ASSERT: CHECK 1
#endif

#ifdef B
#error B1
#elifndef A
#error B2
#elifdef A
    puts("CHECK 2");  // ASSERT: CHECK 2
#elif defined(A)
#if defined(__GNUC__) && __GNUC__ < 12
#warning GCC is not support #elifdef (Хоть в чем то мы обогнали GCC)
    puts("CHECK 2");
#endif
#elif defined(B)
#error B4
#else
#error B5
#endif

    return 0;
}

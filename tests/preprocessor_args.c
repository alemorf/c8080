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

#define A1(B) B *B
#define A2(A) A1(A1(A))

static_assert(A2(2) == 16);

#define MACRO(X) ((X) * (X))

static_assert(MACRO(MACRO(MACRO(2))) == 256);

#define LOOP LOOP

int LOOP;

#define LOOP2 LOOP1
#define LOOP1 LOOP2

int LOOP1;

int main(int, char **) {
    return 0;
}

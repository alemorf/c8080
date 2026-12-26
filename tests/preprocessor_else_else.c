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

#define A 1
#define B 1

#if A == 1
#if B != 1
#error Bad 1
#else
int a;
#endif
#else
#if B != 1
#error Bad 2
#else
#error Bad 3
#endif
#endif

#if A != 1
#if B == 1
#error Bad 4
#else
#error Bad 5
#endif
#else
#if B == 1
int b;
#else
#error Bad 6
#endif
#endif

int main(int, char **) {
    a = 1;
    b = 2;
    return 0;
}

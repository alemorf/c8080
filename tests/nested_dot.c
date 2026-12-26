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

// Regression test for nested struct member access.
//
// Before the ctokenizer.cpp:202 fix, the tokenizer treated any `.X.`
// sequence as the `...` operator, so `o.i.a` was lexed as the single
// token `.i.` and the parser reported "unexpected '.i.'".
//
// Expected behaviour: compiles without error.

struct Inner {
    int a;
};

struct Outer {
    struct Inner i;
};

int main(int, char **) {
    struct Outer o;
    o.i.a = 42;
    return 0;
}

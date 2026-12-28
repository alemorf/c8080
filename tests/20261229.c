/*
 * c8080 tests
 * Copyright (c) 2026 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://apache.org
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdio.h>

// 1. Базовый тест и многоуровневый проброс параметров (macro_arg_level)
#define N(x, e) ((x) + (e))
#define PASS_1(a, b) N(a, b)
#define PASS_2(x, y) PASS_1(x, y)

struct S {
    int x;
    int a;
    int y;
};

// 2. Тест прямой и взаимной рекурсии (disabled / disabled_level)
int SELF(int x) {
    return x;
}

int PING(int x) {
    return x;
}

int PONG(int x) {
    return x;
}

#define SELF(x) (1 + SELF(x))
#define PING(x) (1 + PONG(x))
#define PONG(x) (2 + PING(x))
#define ID(x) x

// 3. Тест склейки токенов (##)
#define CAT(a, b) a##b
#define MAKE_VAR(prefix, num) prefix##_##num

// 4. Тест стрингификации (#)
#define STR(x) #x
#define VAL 123

// 5. Тест variadic-макросов и __VA_OPT__
#define SUM_VA(first, ...) ((first)__VA_OPT__(+) __VA_ARGS__)
#define WRAP_ARGS(...) (__VA_ARGS__)

// 6. Раскрытие результата ## как имени функции
#define FUNC_IMPL(name) impl_##name

int impl_foo(void) {
    return 77;
}

// 7. Макрос без аргументов
#define ZERO() 0

// 8. Условная компиляция (#if, defined, вложенность)
#define FLAG_A 1
#define FLAG_B 0

int test_if(void) {
#if defined(FLAG_A) && !defined FLAG_MISSING
#if FLAG_B
    return 1;
#elif FLAG_A == 1
    return 99;
#else
    return 2;
#endif
#else
    return 3;
#endif
}

// 9. Скрытая рекурсия при самоподстановке через ##
int SELF2(int x) {
    return x + 100;
}

#define SELF2(x) CAT(SEL, F2)(x)

int main(int, char **) {
    // 1. Проверка подстановки параметров и вложенных вызовов
    struct S s;
    s.x = 10;
    s.a = 20;
    s.y = 30;

    // Тут была проблема: s.x заменялось на s.5
    printf("%d\n", N(5, s.x));               // ASSERT: 15
    printf("%d\n", PASS_2(s.x, s.a + s.y));  // ASSERT: 60
    printf("%d\n", N(1, N(2, s.x)));         // ASSERT: 13

    // 2. Проверка рекурсии (должна останавливаться на самовызове, но работать через аргументы)
    printf("%d\n", SELF(5));        // ASSERT: 6
    printf("%d\n", PING(5));        // ASSERT: 8
    printf("%d\n", ID(ID(10)));     // ASSERT: 10
    printf("%d\n", N(1, N(2, 3)));  // ASSERT: 6

    // 3. Проверка склейки токенов ##
    int xy = 42;
    int var_1 = 100;
    printf("%d\n", CAT(x, y));         // ASSERT: 42
    printf("%d\n", MAKE_VAR(var, 1));  // ASSERT: 100

    // 4. Проверка стрингификации #
    printf("%s\n", STR(VAL));        // ASSERT: VAL
    printf("%s\n", STR(N(1, s.x)));  // ASSERT: N(1, s.x)

    // 5. Проверка variadic-макросов и __VA_OPT__
    printf("%d\n", SUM_VA(10));            // ASSERT: 10
    printf("%d\n", SUM_VA(10, 20 + 5));    // ASSERT: 35
    printf("%d\n", WRAP_ARGS((1, 2, 3)));  // ASSERT: 3

    // 6. Проверка запятых и скобок внутри строковых и символьных литералов в аргументах
    printf("%c%c%s\n", ID(','), ID(')'), ID("a, b) (c"));  // ASSERT: ,)a, b) (c

    // 7. Проверка вызова склеенной функции и макроса без аргументов
    printf("%d\n", FUNC_IMPL(foo)());  // ASSERT: 77
    printf("%d\n", ZERO());            // ASSERT: 0

    // 8. Проверка условной компиляции
    printf("%d\n", test_if());  // ASSERT: 99

    // 9. Проверка скрытой рекурсии через ##
    printf("%d\n", SELF2(5));  // ASSERT: 105

    return 0;
}

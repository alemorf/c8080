/*
 * c8080 tests
 * Copyright (c) 2026 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
 * Generated with Gemini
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

#ifdef __GNUC__
#pragma pack(push, 1)
#endif

struct Item {
    uint8_t a;
    uint16_t b;
    uint8_t c;
};

#ifdef __GNUC__
#pragma pack(pop)
#endif

static void test_stack_chains(uint8_t i, uint8_t j);
static void test_args(struct Item arg_items[3], uint8_t idx);

int main(int, char **) {
    int i = 1;
    int a[2][3];
    a[i][2] = 7;
    printf("%d\n", a[1][2]);  // ASSERT: 7

    int b[2][3];
    b[1][2] = 7;
    printf("%d\n", a[1][2]);  // ASSERT: 7

    char c[2][4] = {"ab", "cde"};
    printf("%c\n", c[1][0]);  // ASSERT: c

    printf("%c\n", *(c[1] - 3));  // ASSERT: b

    // In asm file:
    // ld hl, 27
    // add hl, sp
    // ld a, (hl)

    test_stack_chains(1, 2);

    return 0;
}

static void test_stack_chains(uint8_t i, uint8_t j) {
    struct Item items[3];
    uint8_t matrix[2][4];

    items[0].a = 10;
    items[0].b = 20;
    items[0].c = 30;
    items[1].a = 11;
    items[1].b = 22;
    items[1].c = 33;
    items[2].a = 12;
    items[2].b = 24;
    items[2].c = 36;

    matrix[0][0] = 1;
    matrix[0][1] = 2;
    matrix[0][2] = 3;
    matrix[0][3] = 4;
    matrix[1][0] = 5;
    matrix[1][1] = 6;
    matrix[1][2] = 7;
    matrix[1][3] = 8;

    // 1. (STACK + VAR) + CONST (поле структуры: &items[0] + i*sizeof(Item) + offsetof(c))
    printf("%u\n", items[i].c);  // ASSERT: 33

    // 2. CONST + (STACK + VAR) (коммутативность: константа слева от адресного выражения)
    printf("%u\n", *(1 + (uint8_t *)&items[i]));  // ASSERT: 22

    // 3. Глубокая цепочка с 2D-массивом: ((STACK + i*4) + j) + 1
    printf("%u\n", *(&matrix[i][j] + 1));  // ASSERT: 8

    // 4. Комбинация с вычитанием константы: (STACK + VAR) - CONST
    printf("%u\n", *(&items[i].c - 3));  // ASSERT: 11

    // 5. Проверка работы с аргументами стека
    test_args(items, i);
}

// Проверка аргументов функции (CNT_ARG_STACK_ADDRESS)
static void test_args(struct Item arg_items[3], uint8_t idx) {
    // 1. (ARG_STACK + VAR) + CONST — классическое обращение к полю структуры в массиве
    printf("%u\n", arg_items[idx].c);  // ASSERT: 33

    // 2. ((ARG_STACK + VAR) + CONST) - CONST — комбинация с PrepareSub16ToAdd16
    printf("%u\n", *((uint8_t *)&arg_items[idx].c - 2));  // ASSERT: 22
}

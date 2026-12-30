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
#include <string.h>

static uint8_t big_buf[300];

int main(int, char **) {
    const char *str = "Hello, world!";
    const char *p;

    // 1. Первый символ (offset 0)
    p = (const char *)memchr(str, 'H', 13);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: 0

    // 2. Символ в середине и проверка, что возвращается ПЕРВОЕ вхождение ('l' на позиции 2, а не 3 или 10)
    p = (const char *)memchr(str, 'l', 13);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: 2

    // 3. Последний доступный символ (граница n)
    p = (const char *)memchr(str, '!', 13);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: 12

    // 4. Символ есть в строке, но за пределами n
    p = (const char *)memchr(str, '!', 12);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: -1

    // 5. Символа вообще нет
    p = (const char *)memchr(str, 'z', 13);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: -1

    // 6. Поиск нулевого байта '\0'
    p = (const char *)memchr(str, '\0', 14);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: 13

    // 7. Нулевой размер n = 0 (проверка ветки jp z, memchr_2 при D=0, E=0)
    p = (const char *)memchr(str, 'H', 0);
    printf("%d\n", p ? (int)(p - str) : -1);  // ASSERT: -1

    // 8. Граничные случаи 16-битного счётчика (255, 256, 257 байт)
    memset(big_buf, 0xAA, sizeof(big_buf));
    big_buf[255] = 0x55;
    big_buf[256] = 0x77;

    // Ровно 256 байт: элемент на индексе 255 должен находиться (E=0, D=1 -> inc d -> D=2)
    uint8_t *bp = (uint8_t *)memchr(big_buf, 0x55, 256);
    printf("%d\n", bp ? (int)(bp - big_buf) : -1);  // ASSERT: 255

    // Ровно 256 байт: элемент на индексе 256 НЕ должен находиться
    bp = (uint8_t *)memchr(big_buf, 0x77, 256);
    printf("%d\n", bp ? (int)(bp - big_buf) : -1);  // ASSERT: -1

    // 257 байт: элемент на индексе 256 должен находиться (E=1, D=1)
    bp = (uint8_t *)memchr(big_buf, 0x77, 257);
    printf("%d\n", bp ? (int)(bp - big_buf) : -1);  // ASSERT: 256

    return 0;
}

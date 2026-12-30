/*
 * c8080 stdlib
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
#include <string.h>

// Нормализуем результат к -1, 0, 1 для совместимости с GCC (glibc может возвращать разницу кодов или -1/0/1)
static int sign(int x) {
    if (x < 0)
        return -1;
    if (x > 0)
        return 1;
    return 0;
}

int main(int, char **) {
    // 1. Базовое равенство и различие в пределах n
    printf("%d\n", sign(strncmp("abc", "abc", 3)));   // ASSERT:0
    printf("%d\n", sign(strncmp("abc", "abc", 10)));  // ASSERT:0
    printf("%d\n", sign(strncmp("abc", "abd", 3)));   // ASSERT:-1
    printf("%d\n", sign(strncmp("abd", "abc", 3)));   // ASSERT:1

    // 2. Различия за пределами лимита n (должны игнорироваться)
    printf("%d\n", sign(strncmp("abcX", "abcY", 3)));  // ASSERT:0
    printf("%d\n", sign(strncmp("abc", "abd", 2)));    // ASSERT:0

    // 3. Нулевая длина n = 0 (всегда возвращает 0, даже для разных строк)
    printf("%d\n", sign(strncmp("abc", "xyz", 0)));  // ASSERT:0
    printf("%d\n", sign(strncmp("", "a", 0)));       // ASSERT:0

    // 4. Пустые строки и строки разной длины (остановка по '\0' раньше достижения n)
    printf("%d\n", sign(strncmp("", "", 5)));       // ASSERT:0
    printf("%d\n", sign(strncmp("", "a", 5)));      // ASSERT:-1
    printf("%d\n", sign(strncmp("a", "", 5)));      // ASSERT:1
    printf("%d\n", sign(strncmp("ab", "abc", 5)));  // ASSERT:-1
    printf("%d\n", sign(strncmp("abc", "ab", 5)));  // ASSERT:1

    // 5. Символы после '\0' не должны сравниваться, даже если n больше длины строки
    printf("%d\n", sign(strncmp("a\0b", "a\0c", 3)));  // ASSERT:0

    // 6. Беззнаковое сравнение символов > 127 (по стандарту C char сравнивается как unsigned char)
    // '\x7F' (127) < '\x80' (128), при знаковом char было бы наоборот (127 > -128)
    printf("%d\n", sign(strncmp("\x7F", "\x80", 1)));  // ASSERT:-1
    printf("%d\n", sign(strncmp("\x80", "\x7F", 1)));  // ASSERT:1
    printf("%d\n", sign(strncmp("\xFF", "\x01", 1)));  // ASSERT:1

    // 7. Проверка 16-битного счётчика n (n >= 256: проверка, что декрементируется вся пара BC/DE, а не только младший
    // байт)
    printf("%d\n", sign(strncmp("abc", "abd", 256)));  // ASSERT:-1
    printf("%d\n", sign(strncmp("abc", "abd", 258)));  // ASSERT:-1
    printf("%d\n", sign(strncmp("abc", "abc", 300)));  // ASSERT:0

    return 0;
}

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

int main(int, char **) {
    char dst[10];
    char *ret;

    /* 1. Нулевая длина (size == 0): буфер не должен измениться */
    memset(dst, 'X', sizeof(dst));
    ret = strncpy(dst, "ABC", 0);
    printf("%u %u\n", ret == dst, 0 == memcmp(dst, "XXXXXXXXXX", 10));  // ASSERT: 1 1

    /* 2. Строка короче size: остаток должен добиваться нулями до size, но не дальше */
    memset(dst, 'X', sizeof(dst));
    ret = strncpy(dst, "HI", 5);
    printf("%u %u\n", ret == dst, 0 == memcmp(dst, "HI\0\0\0XXXXX", 10));  // ASSERT: 1 1

    /* 3. Пустая строка (source == ""): должно записаться ровно size нулей */
    memset(dst, 'X', sizeof(dst));
    ret = strncpy(dst, "", 4);
    printf("%u %u\n", ret == dst, 0 == memcmp(dst, "\0\0\0\0XXXXXX", 10));  // ASSERT: 1 1

    /* 4. Длина строки равна size: нуль-терминатор НЕ добавляется */
    memset(dst, 'X', sizeof(dst));
    ret = strncpy(dst, "12345", 5);
    printf("%u %u\n", ret == dst, 0 == memcmp(dst, "12345XXXXX", 10));  // ASSERT: 1 1

    /* 5. Строка длиннее size: копируются ровно первые size символов без '\0' */
    memset(dst, 'X', sizeof(dst));
    ret = strncpy(dst, "ABCDEFGH", 3);
    printf("%u %u\n", ret == dst, 0 == memcmp(dst, "ABCXXXXXXX", 10));  // ASSERT: 1 1

    /* 6. Проверка 16-битного счётчика (n >= 256) */
    char big[265];
    memset(big, 'X', sizeof(big));
    ret = strncpy(big, "ABC", 260);
    printf("%u %u %u %u\n", ret == big, 0 == memcmp(big, "ABC\0", 4), big[259] == '\0',
           big[260] == 'X');  // ASSERT: 1 1 1 1

    return 0;
}

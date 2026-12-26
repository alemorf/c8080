/*
 * c8080 stdlib
 * Copyright (c) 2025 Aleksey Morozov aleksey.f.morozov@gmail.com aleksey.f.morozov@yandex.ru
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

// char
// signed char
// unsigned char
// int
// unsigned
// long long
// unsigned long long
// float
// double
// long double

static_assert(_Generic((char)1 + (char)1, int : 1));
static_assert(_Generic((char)1 + (signed char)1, int : 1));
static_assert(_Generic((char)1 + (unsigned char)1, int : 1));
static_assert(_Generic((char)1 + (int)1, int : 1));
static_assert(_Generic((char)1 + (unsigned)1, unsigned : 1));  // unsigned -> unsigned
static_assert(_Generic((char)1 + (long long)1, long long : 1));
static_assert(_Generic((char)1 + (unsigned long long)1, unsigned long long : 1));  // unsigned long -> unsigned long
static_assert(_Generic((char)1 + (float)1, float : 1));
static_assert(_Generic((char)1 + (double)1, double : 1));
static_assert(_Generic((char)1 + (long double)1, long double : 1));

static_assert(_Generic((signed char)1 + (char)1, int : 1));
static_assert(_Generic((signed char)1 + (signed char)1, int : 1));
static_assert(_Generic((signed char)1 + (unsigned char)1, int : 1));
static_assert(_Generic((signed char)1 + (int)1, int : 1));
static_assert(_Generic((signed char)1 + (unsigned)1, unsigned : 1));
static_assert(_Generic((signed char)1 + (long long)1, long long : 1));
static_assert(_Generic((signed char)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((signed char)1 + (float)1, float : 1));
static_assert(_Generic((signed char)1 + (double)1, double : 1));
static_assert(_Generic((signed char)1 + (long double)1, long double : 1));

static_assert(_Generic((unsigned char)1 + (char)1, int : 1));
static_assert(_Generic((unsigned char)1 + (signed char)1, int : 1));
static_assert(_Generic((unsigned char)1 + (unsigned char)1, int : 1));
static_assert(_Generic((unsigned char)1 + (int)1, int : 1));
static_assert(_Generic((unsigned char)1 + (unsigned)1, unsigned : 1));
static_assert(_Generic((unsigned char)1 + (long long)1, long long : 1));
static_assert(_Generic((unsigned char)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((unsigned char)1 + (float)1, float : 1));
static_assert(_Generic((unsigned char)1 + (double)1, double : 1));
static_assert(_Generic((unsigned char)1 + (long double)1, long double : 1));

static_assert(_Generic((int)1 + (char)1, int : 1));
static_assert(_Generic((int)1 + (signed char)1, int : 1));
static_assert(_Generic((int)1 + (unsigned char)1, int : 1));
static_assert(_Generic((int)1 + (int)1, int : 1));
static_assert(_Generic((int)1 + (unsigned)1, unsigned : 1));
static_assert(_Generic((int)1 + (long long)1, long long : 1));
static_assert(_Generic((int)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((int)1 + (float)1, float : 1));
static_assert(_Generic((int)1 + (double)1, double : 1));
static_assert(_Generic((int)1 + (long double)1, long double : 1));

static_assert(_Generic((unsigned)1 + (char)1, unsigned : 1));
static_assert(_Generic((unsigned)1 + (signed char)1, unsigned : 1));
static_assert(_Generic((unsigned)1 + (unsigned char)1, unsigned : 1));
static_assert(_Generic((unsigned)1 + (int)1, unsigned : 1));
static_assert(_Generic((unsigned)1 + (unsigned)1, unsigned : 1));
static_assert(_Generic((unsigned)1 + (long long)1, long long : 1));
static_assert(_Generic((unsigned)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((unsigned)1 + (float)1, float : 1));
static_assert(_Generic((unsigned)1 + (double)1, double : 1));
static_assert(_Generic((unsigned)1 + (long double)1, long double : 1));

static_assert(_Generic((long long)1 + (char)1, long long : 1));
static_assert(_Generic((long long)1 + (signed char)1, long long : 1));
static_assert(_Generic((long long)1 + (unsigned char)1, long long : 1));
static_assert(_Generic((long long)1 + (int)1, long long : 1));
static_assert(_Generic((long long)1 + (unsigned)1, long long : 1));
static_assert(_Generic((long long)1 + (long long)1, long long : 1));
static_assert(_Generic((long long)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((long long)1 + (float)1, float : 1));
static_assert(_Generic((long long)1 + (double)1, double : 1));
static_assert(_Generic((long long)1 + (long double)1, long double : 1));

static_assert(_Generic((unsigned long long)1 + (char)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (signed char)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (unsigned char)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (int)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (unsigned)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (long long)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (unsigned long long)1, unsigned long long : 1));
static_assert(_Generic((unsigned long long)1 + (float)1, float : 1));
static_assert(_Generic((unsigned long long)1 + (double)1, double : 1));
static_assert(_Generic((unsigned long long)1 + (long double)1, long double : 1));

static_assert(_Generic((float)1 + (char)1, float : 1));
static_assert(_Generic((float)1 + (signed char)1, float : 1));
static_assert(_Generic((float)1 + (unsigned char)1, float : 1));
static_assert(_Generic((float)1 + (int)1, float : 1));
static_assert(_Generic((float)1 + (unsigned)1, float : 1));
static_assert(_Generic((float)1 + (long long)1, float : 1));
static_assert(_Generic((float)1 + (unsigned long long)1, float : 1));
static_assert(_Generic((float)1 + (float)1, float : 1));
static_assert(_Generic((float)1 + (double)1, double : 1));
static_assert(_Generic((float)1 + (long double)1, long double : 1));

static_assert(_Generic((double)1 + (char)1, double : 1));
static_assert(_Generic((double)1 + (signed char)1, double : 1));
static_assert(_Generic((double)1 + (unsigned char)1, double : 1));
static_assert(_Generic((double)1 + (int)1, double : 1));
static_assert(_Generic((double)1 + (unsigned)1, double : 1));
static_assert(_Generic((double)1 + (long long)1, double : 1));
static_assert(_Generic((double)1 + (unsigned long long)1, double : 1));
static_assert(_Generic((double)1 + (float)1, double : 1));
static_assert(_Generic((double)1 + (double)1, double : 1));
static_assert(_Generic((double)1 + (long double)1, long double : 1));

static_assert(_Generic((long double)1 + (char)1, long double : 1));
static_assert(_Generic((long double)1 + (signed char)1, long double : 1));
static_assert(_Generic((long double)1 + (unsigned char)1, long double : 1));
static_assert(_Generic((long double)1 + (int)1, long double : 1));
static_assert(_Generic((long double)1 + (unsigned)1, long double : 1));
static_assert(_Generic((long double)1 + (long long)1, long double : 1));
static_assert(_Generic((long double)1 + (unsigned long long)1, long double : 1));
static_assert(_Generic((long double)1 + (float)1, long double : 1));
static_assert(_Generic((long double)1 + (double)1, long double : 1));
static_assert(_Generic((long double)1 + (long double)1, long double : 1));

int main(int, char **) {
}

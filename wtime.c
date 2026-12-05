/*
 * Copyright (c) Olof Lagerkvist, LTR Data
 *
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <wtime.h>
#include <stdio.h>

#ifdef _M_ARM

#ifdef CharToOemA
#undef CharToOemA
#endif

#define CharToOemA(s,t)

#endif

EXTERN_C VOID CDECL PrintShortDate(SYSTEMTIME *st)
{
    char cBuf[160];
    if (GetDateFormat(LOCALE_USER_DEFAULT, 0, st, NULL, cBuf, sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        fputs(cBuf, stdout);
    }
}

EXTERN_C VOID CDECL PrintLongDate(SYSTEMTIME *st)
{
    char cBuf[160];
    if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_LONGDATE, st, NULL, cBuf,
        sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        fputs(cBuf, stdout);
    }
}

EXTERN_C VOID CDECL PrintTime(SYSTEMTIME *st)
{
    char cBuf[160];
    if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, st, NULL, cBuf, sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        fputs(cBuf, stdout);
    }
}

EXTERN_C VOID CDECL PrintShortDateAndTime(SYSTEMTIME *st)
{
    char cBuf[160];
    if (GetDateFormat(LOCALE_USER_DEFAULT, 0, st, NULL, cBuf, sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        printf("%s ", cBuf);
    }

    if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, st, NULL, cBuf, sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        fputs(cBuf, stdout);
    }
}

EXTERN_C VOID CDECL PrintLongDateAndTime(SYSTEMTIME *st)
{
    char cBuf[160];
    if (GetDateFormat(LOCALE_USER_DEFAULT, DATE_LONGDATE, st, NULL, cBuf,
        sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        printf("%s ", cBuf);
    }

    if (GetTimeFormat(LOCALE_USER_DEFAULT, 0, st, NULL, cBuf, sizeof cBuf))
    {
        CharToOem(cBuf, cBuf);
        fputs(cBuf, stdout);
    }
}

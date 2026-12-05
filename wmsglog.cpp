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

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <werrlog.h>
#include <wtime.h>

EXTERN_C void
LogMsg(LPCSTR szMsgStr, ...)
{
    va_list args;
    va_start(args, szMsgStr);

    WSystemTime st;
    st.GetUTC();
    st.PrintShortDateAndTime();
    fputs(": ", stdout);
    vprintf(szMsgStr, args);
    fflush(stdout);
}

EXTERN_C void
LogErr(LPCSTR szMsgStr, ...)
{
    va_list args;
    va_start(args, szMsgStr);

    WSystemTime st;
    st.GetUTC();
    st.PrintShortDateAndTime(stderr);
    fputs(": ", stderr);
    vfprintf(stderr, szMsgStr, args);
    fflush(stderr);
}

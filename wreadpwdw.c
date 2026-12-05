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

#include <winstrct.h>
#include <wio.h>

EXTERN_C DWORD
ReadPasswordW(HANDLE h, LPWSTR pBuf, DWORD dwBufSiz)
{
    LPWSTR ptr = pBuf;

    DWORD mode;

    BOOL got_mode = GetConsoleMode(h, &mode);

    if (got_mode)
    {
        SetConsoleMode(h, mode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));
    }

    while (ptr < pBuf + dwBufSiz - 2)
    {
        DWORD dwReadLen;

        if (!ReadConsoleW(h, ptr, 1, &dwReadLen, NULL))
        {
            *ptr = '\x00';
            break;
        }

        if (dwReadLen != 1)
        {
            *ptr = '\x00';
            break;
        }

        if ((*ptr == '\r') || (*ptr == '\n'))
        {
            *ptr = '\x00';
            break;
        }

        if (*ptr == 8)
        {
            if (ptr > pBuf)
            {
                fputs("\x08 \x08", stdout);
                --ptr;
            }
            continue;
        }

        fputc('*', stdout);
        ++ptr;
    }

    if (got_mode)
    {
        SetConsoleMode(h, mode);
    }

    return (DWORD)(ptr - pBuf);
}

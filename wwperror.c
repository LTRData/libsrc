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
#include <winstrct.h>
#include <stdio.h>

#pragma comment(lib, "user32")

void win_perrorW(LPCWSTR __errmsg)
{
    LPSTR errmsg = NULL;
    DWORD errcode = GetLastError();

    FormatMessageA(FORMAT_MESSAGE_MAX_WIDTH_MASK |
        FORMAT_MESSAGE_FROM_SYSTEM |
        FORMAT_MESSAGE_ALLOCATE_BUFFER,
        NULL,
        errcode,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&errmsg,
        0,
        NULL);

    if (__errmsg ? !!*__errmsg : FALSE)
        if (errmsg != NULL)
            oem_printf(stderr, "%1!ws!: %2%%n", __errmsg, errmsg);
        else
            oem_printf(stderr, "%1!ws!: Win32 error %2!u!%%n",
                __errmsg, (DWORD)errcode);
    else
        if (errmsg != NULL)
            oem_printf(stderr, "%1%%n", errmsg);
        else
            fprintf(stderr, "Win32 error %u\n", (DWORD)errcode);

    if (errmsg != NULL)
        LocalFree(errmsg);
}

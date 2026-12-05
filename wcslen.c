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
#include <stdlib.h>

#ifdef _DLL
#pragma comment(lib, "minwcrt")
#endif

size_t
__declspec(naked) wcslen(LPCWSTR lp)
{
  __asm
    {
      mov edi,[esp+4] ;
      mov ax,0 ;
      mov ecx,0xffffffff ;
      repne scasw ;
      mov eax,0xfffffffe ;
      sub eax,ecx ;
      ret ;
    }
}

int wmain(int argc, LPWSTR *argv)
{
  WCHAR a[] = L"ABCDEF";
  wcscpy(a, argv[0]);
  printf("'%s'\n", a);
}

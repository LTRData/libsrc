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

int oem_printf_line_length = 78;

BOOL
oem_printf(FILE *stream, LPCSTR lpMessage, ...)
{
  va_list param_list;
  LPSTR lpBuf = NULL;
  LPSTR lpBuf2 = NULL;

  va_start(param_list, lpMessage);

  if (!FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER |
		      FORMAT_MESSAGE_FROM_STRING, lpMessage, 0, 0,
		      (LPSTR) &lpBuf, 0, &param_list))
    return FALSE;

  if (!FormatMessageA((oem_printf_line_length &
		       FORMAT_MESSAGE_MAX_WIDTH_MASK) |
		      FORMAT_MESSAGE_IGNORE_INSERTS |
		      FORMAT_MESSAGE_ALLOCATE_BUFFER |
		      FORMAT_MESSAGE_FROM_STRING, lpBuf, 0, 0,
		      (LPSTR) &lpBuf2, 0, NULL))
    {
      LocalFree(lpBuf);
      return FALSE;
    }

  LocalFree(lpBuf);

  CharToOemA(lpBuf2, lpBuf2);
  fprintf(stream, "%s", lpBuf2);
  LocalFree(lpBuf2);
  fflush(stream);
  return TRUE;
}

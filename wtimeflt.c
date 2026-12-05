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

EXTERN_C VOID CDECL PrintAbsoluteTime(DWORDLONG qwTime)
{
  double dblMilliseconds;
  DWORD dwSeconds;
  DWORD dwMinutes;
  DWORD dwHours;
  DWORD dwDays;
  DWORD dwWeeks;

  dwWeeks = (DWORD)(qwTime / 6048000000000); qwTime %= 6048000000000;
  dwDays = (DWORD)(qwTime / 864000000000); qwTime %= 864000000000;
  dwHours = (DWORD)(qwTime / 36000000000); qwTime %= 36000000000;
  dwMinutes = (DWORD)(qwTime / 600000000); qwTime %= 600000000;
  dwSeconds = (DWORD)(qwTime / 10000000); qwTime %= 10000000;
  dblMilliseconds = (double)qwTime / 10000;

  if (dwWeeks)
    printf("%u weeks, ", dwWeeks);

  if (dwDays)
    printf("%u days, ", dwDays);

  printf("%u:%.2u:%.2u %f",
	 dwHours, dwMinutes, dwSeconds, dblMilliseconds);

}

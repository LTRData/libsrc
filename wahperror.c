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

#include <stdio.h>

#define WIN32_LEAN_AND_MEAN
#include <winsock.h>
#include <winstrct.h>

#pragma comment(lib, "user32")

typedef VOID (WINAPI * s_perror_t)(LPCSTR,int);

/* h_perrorW()
 *
 */
void h_perrorA(LPCSTR __errmsg)
{
  DWORD __h_errno = h_errno;
  LPSTR errmsg = NULL;
  HMODULE hMSWSOCKLib = NULL;
  s_perror_t s_perror;

  if (!FormatMessageA(FORMAT_MESSAGE_MAX_WIDTH_MASK |
		      FORMAT_MESSAGE_FROM_SYSTEM |
		      FORMAT_MESSAGE_ALLOCATE_BUFFER, NULL, __h_errno,
		      MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		      (LPSTR)&errmsg, 0, NULL))
    {
      errmsg = NULL;
      hMSWSOCKLib = LoadLibrary("MSWSOCK.DLL");
      if (hMSWSOCKLib != NULL)
	{
	  s_perror = (s_perror_t)GetProcAddress(hMSWSOCKLib, "s_perror");
	  if (s_perror != NULL)
	    {
	      s_perror(__errmsg ? __errmsg : "", __h_errno);
	      FreeLibrary(hMSWSOCKLib);
	      return;
	    }
	  FreeLibrary(hMSWSOCKLib);
	}
    }

  if (__errmsg ? !!*__errmsg : FALSE)
    if (errmsg != NULL)
      oem_printf(stderr, "%1: %2%%n", __errmsg, errmsg);
    else
      fprintf(stderr, "%s: Winsock error %u\n", __errmsg, (DWORD) __h_errno);
  else
    if (errmsg != NULL)
      oem_printf(stderr, "%1%%n", errmsg);
    else
      fprintf(stderr, "Winsock error %u\n", (DWORD) __h_errno);

  if (errmsg != NULL)
    LocalFree(errmsg);
}
 

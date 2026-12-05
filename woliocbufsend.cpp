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
#include <wio.h>

#ifdef _MSC_VER
#pragma comment(lib, "kernel32")
#endif

//-- wio.h definitions
//--------------- SafeSend(), LineRecv(), BufRecv() and BufSend() functions are
//--------------- used for I/O on overlapped streams such as sockets, comm
//--------------- devices or named pipes.

EXTERN_C BOOL BufSend(HANDLE h, const void *pBuf, DWORD dwBufSize,
		      DWORD dwTimeout)
{
  WOverlappedIOC ol;
  if (!ol)
    return FALSE;

  return ol.BufSend(h, pBuf, dwBufSize, dwTimeout);
}

/// Write fixed number of bytes.
BOOL
WOverlappedIOC::BufSend(HANDLE h, const void *pBuf, DWORD dwBufSize,
			DWORD dwTimeout)
{
  // First try non-overlapped. If ERROR_INVALID_PARAMETER, try overlapped.
  DWORD dwDone = 0;
  for (const void *ptr = pBuf; ; )
    {
      DWORD dwWriteLen;
      if (!WriteFile(h, ptr, dwBufSize-dwDone, &dwWriteLen, NULL))
	break;

      if (dwWriteLen == 0)
	return dwDone == dwBufSize;

      dwDone += dwWriteLen;
      *(LPBYTE*)&ptr += dwWriteLen;
      if (dwDone >= dwBufSize)
	return dwDone == dwBufSize;
    }

  dwDone = 0;
  for (const void *ptr = pBuf; dwDone < dwBufSize; )
    {
      if (!Write(h, ptr, dwBufSize-dwDone))
	break;

      if (!Wait(dwTimeout))
	break;

      DWORD dwWriteLen;
      if (!GetResult(&dwWriteLen))
	break;

      if (dwWriteLen == 0)
	break;

      dwDone += dwWriteLen;
      *(CONST BYTE**)&ptr += dwWriteLen;
    }

  return dwDone == dwBufSize;
}


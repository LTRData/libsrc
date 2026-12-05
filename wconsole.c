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
#include <wconsole.h>

#pragma comment(lib, "kernel32")

EXTERN_C void clreol()
{
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  HANDLE hConOut = GetStdHandle(STD_OUTPUT_HANDLE);
  LPSTR cBlankStr;
  DWORD dwWriteLength;

  if (!GetConsoleScreenBufferInfo(hConOut, &csbi))
    return;

  dwWriteLength = csbi.dwSize.X - csbi.dwCursorPosition.X;
  cBlankStr = (LPSTR)HeapAlloc(GetProcessHeap(), 0, dwWriteLength);
  if (cBlankStr == (LPSTR)NULL)
    return;
  FillMemory(cBlankStr, dwWriteLength, ' ');

  WriteConsoleOutputCharacter(hConOut, cBlankStr, dwWriteLength,
			      csbi.dwCursorPosition, &dwWriteLength);

  HeapFree(GetProcessHeap(), 0, (LPVOID)cBlankStr);
}  

EXTERN_C void gotoxy(SHORT x, SHORT y)
{
  COORD coord;
  coord.X = x-1;
  coord.Y = y-1;

  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}  

EXTERN_C void clrscr()
{
  CONSOLE_SCREEN_BUFFER_INFO csbi;
  HANDLE hConOut = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD dwConSize;
  LPSTR lpStr;
  DWORD c;
  COORD coord;

  if (!GetConsoleScreenBufferInfo(hConOut, &csbi))
    return;

  coord.X = 0;
  coord.Y = 0;

  dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
  lpStr = (LPSTR)HeapAlloc(GetProcessHeap(), 0, dwConSize);
  c = dwConSize;

  while (c--)
    lpStr[c] = ' ';

  WriteConsoleOutputCharacter(hConOut, lpStr, dwConSize, coord, &dwConSize);
  SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

  HeapFree(GetProcessHeap(), 0, (LPVOID)lpStr);
}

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

EXTERN_C
int
WINAPI
ConsoleMessageA(
    HWND,
    LPCSTR lpText,
    LPCSTR lpCaption,
    UINT uType)
{
    FILE *stream;

    switch (uType & MB_ICONMASK)
    {
    case MB_ICONASTERISK:
    case MB_ICONHAND:
    case MB_SERVICE_NOTIFICATION:
        stream = stderr;
        break;

    default:
        stream = stdout;
    }
    
    LPCSTR prompt = NULL;
    LPCSTR buttons = NULL;

    switch (uType & MB_TYPEMASK)
    {
    case MB_CANCELTRYCONTINUE:
        prompt = "(C)ancel, (T)ry again, Contin(u)e?";
        buttons = "CTU";
        break;

    case MB_RETRYCANCEL:
        prompt = "(R)etry, (C)ancel?";
        buttons = "RC";
        break;

    case MB_YESNO:
        prompt = "(Y)es, (N)o?";
        buttons = "YN";
        break;

    case MB_YESNOCANCEL:
        prompt = "(Y)es, (N)o, (C)ancel?";
        buttons = "YNC";
        break;

    case MB_ABORTRETRYIGNORE:
        prompt = "(A)bort, (R)etry, (I)gnore?";
        buttons = "ARI";
        break;

    case MB_OKCANCEL:
        prompt = "(O)K, (C)ancel?";
        buttons = "OC";
        break;
    }

    fprintf(stream,
        "\r\n"
        " -- %s --\r\n"
        "\n"
        "%s\r\n",
        lpCaption ? lpCaption : "***", lpText);

    fflush(stream);

    if (prompt == NULL || buttons == NULL)
    {
        return IDOK;
    }

    UINT defbtn = (uType & MB_DEFMASK) >> 8;
    if (defbtn >= strlen(buttons))
    {
        defbtn = 0;
    }

    int answer;
    for (;;)
    {
        fprintf(stream,
            "%s %c\b",
            prompt, buttons[defbtn]);

        fflush(stream);

        answer = toupper(_fgetchar());

        if (answer == '\r' || answer == '\n' || answer == 0)
        {
            answer = buttons[defbtn];
        }
        else if (strchr(buttons, answer) == NULL)
        {
            continue;
        }

        switch (answer)
        {
        case 'O':
            return IDOK;

        case 'C':
            return IDCANCEL;

        case 'A':
            return IDABORT;

        case 'R':
            return IDRETRY;

        case 'I':
            return IDIGNORE;

        case 'Y':
            return IDYES;

        case 'N':
            return IDNO;

        case 'T':
            return IDTRYAGAIN;

        case 'U':
            return IDCONTINUE;
        }
    }
}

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

#include <wimath.h>

/*
 * Compute the greatest common divisor of a and b.
 */
int CDECL
gcd(int a,
    int b)
{
  int c = a % b;

  while (c != 0)
    {
      a = b;
      b = c;
      c = a % b;
    }
  
  return b;
}

/*
 * Return each prime factor for i to callback function f. If f returns != 0
 * the calculation is cancelled and this function returns 1. Otherwise it
 * returns 0. The u parameter can be any user data returned in each call to
 * callback function.
 */
int CDECL
getprimefactors(int i,
		void *u,
		int (CDECL *f)(void *, int))
{
  int c;

  while (i > 0)
    {
      if ((i & 1) == 0)
	if (f(u, 2))
	  return 1;
	else
	  {
	    i >>= 1;
	    continue;
	  }

      for (c = 3; i % c; c += 2)
	if (c > i)
	  return 0;

      if (f(u, c))
	return 1;

      i /= c;
    }

  return -1;
}

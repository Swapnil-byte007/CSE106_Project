/*
 * numberTheory.c
 * ---------------------------------------------------------------
 * Course  : CSE106 - Discrete Mathematics
 * Project : Custom C Header Files for Number Theory and Graph Theory
 * Author  : Swapnil Roy (ID: 2026-2-60-475)
 *
 * Source file of the numberTheory library (bodies of the functions
 * declared in numberTheory.h). It has no main() and never reads
 * from the keyboard or prints anything.
 * ---------------------------------------------------------------
 */

#include "numberTheory.h"

/* Upper limits taken from the project specification. */
#define GCD_MAX    1000000000000000000LL   /* 10^18 */
#define PRIME_MAX  1000000000000LL         /* 10^12 */
#define NPR_MAX    20
#define NCR_MAX    60

/* ---------------------------------------------------------------
 * GCD: Euclidean algorithm (iterative).
 * Idea: gcd(a, b) = gcd(b, a mod b). Repeat until the remainder is 0;
 * the last non-zero value is the answer.
 * Only % is used, so no overflow can happen.
 * --------------------------------------------------------------- */
long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 || a > GCD_MAX || b > GCD_MAX)
        return -1;                      /* outside the stated limits */

    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;                           /* GCD(0, 0) ends here as 0 */
}

/* ---------------------------------------------------------------
 * isPrime: trial division up to sqrt(n).
 * Every prime > 3 has the form 6k-1 or 6k+1, so after checking 2 and 3
 * we only test divisors 5, 7, 11, 13, ... (step 6). For n = 10^12 this
 * is about 330,000 checks, far below one second.
 * i * i <= 10^12 + small, so i * i never overflows a long long.
 * --------------------------------------------------------------- */
bool isPrime(long long n)
{
    long long i;

    if (n < 2 || n > PRIME_MAX)
        return false;                   /* too small, or out of limits */
    if (n < 4)
        return true;                    /* 2 and 3 are prime */
    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

/* ---------------------------------------------------------------
 * nPr: multiply n * (n-1) * ... * (n-r+1)   (r factors).
 * This avoids computing two huge factorials. The largest answer,
 * 20P20 = 20! = 2,432,902,008,176,640,000, fits in a long long.
 * --------------------------------------------------------------- */
long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NPR_MAX)
        return -1;                      /* invalid input */
    if (r > n)
        return 0;                       /* cannot pick more than exist */

    for (i = 0; i < r; i++)
        result *= (n - i);
    return result;
}

/* ---------------------------------------------------------------
 * nCr: multiplicative formula, one step at a time.
 *   result_i = result_(i-1) * (m + i) / i      where m = n - r
 * After step i, result equals C(m + i, i), which is always an integer,
 * so the division is exact. We use r = min(r, n-r) to keep r small.
 * The biggest intermediate value (about 3.5 * 10^18 for n = 60,
 * r = 30) is still smaller than the long long maximum (9.2 * 10^18).
 * --------------------------------------------------------------- */
long long nCr(int n, int r)
{
    long long result = 1;
    int i, m;

    if (n < 0 || r < 0 || n > NCR_MAX)
        return -1;                      /* invalid input */
    if (r > n)
        return 0;                       /* cannot pick more than exist */

    if (r > n - r)
        r = n - r;                      /* C(n, r) = C(n, n-r) */
    m = n - r;

    for (i = 1; i <= r; i++)
        result = result * (m + i) / i;
    return result;
}

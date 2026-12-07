#pragma once

#include <base.hpp>

// math
/**
 * @see https://trap.jp/post/2728/
 */
unsigned long long isqrt_aux(int c, unsigned long long n) {
    if (c == 0) {
        return 1;
    } else {
        int k = (c - 1) / 2;
        unsigned long long a = isqrt_aux(c / 2, n >> (2 * k + 2));
        return (a << k) + (n >> (k + 2)) / a;
    }
}
/**
 * @see https://trap.jp/post/2728/
 */
ll isqrt(unsigned long long n) {
    if (n == 0) {
        return 0;
    } else {
        unsigned long long a = isqrt_aux((63 - __builtin_clzll(n)) / 2, n);
        return n <= a * a - 1 ? a - 1 : a;
    }
}
ll capped_lcm(ll a, ll b, ll Y = inf) {
    if (a == 0 or b == 0) {
        return 0ll;
    }
    assert(a >= 0 and b >= 0);
    if (a >= Y)
        return Y;

    ll g = std::gcd(a, b);

    __int128 x = (__int128)(a / g) * b;

    if (x >= Y)
        return Y;
    return (ll)x;
}

ll cdiv(ll a, ll b) {
    ll q = a / b;
    if (a % b != 0 && ((a < 0) == (b < 0))) ++q;
    return q;
}
ll fdiv(ll a, ll b) {
    ll q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) q--;
    return q;
}

/**
 * @brief 非負の剰余を返す。
 * @pre m > 0
 */
template <class T> T mod(T a, T m) {
    T r = a % m;

    if (r < 0)
        r += m;

    return r;
}

/** @brief ax + by = gcd(a, b) を満たす x, y を求める。 O(ln max(|a|, |b|))
 * * a, b >= 0 かつ (a, b) != (0, 0)
 * * |a|, |b| <= 10^18 ならば、|x|, |y| <= 10^18 となる。
 **/
ll extgcd(ll a, ll b, ll &x, ll &y) {
    assert(a >= 0 and b >= 0);
    assert(not(a == 0 and b == 0));
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    ll g = extgcd(b, a % b, y, x);
    y -= (a / b) * x;

    return g;
}

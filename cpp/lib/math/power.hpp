#pragma once

#include <base.hpp>

// power
template <class T> struct is_modint : false_type {};
template <int m> struct is_modint<atcoder::static_modint<m>> : true_type {};
template <int id> struct is_modint<atcoder::dynamic_modint<id>> : true_type {};
template <class T>
inline constexpr bool is_modint_v = is_modint<remove_cvref_t<T>>::value;
template <class T> ll integer_value(T x) {
    if constexpr (is_modint_v<T>) {
        return x.val();
    } else {
        return static_cast<ll>(x);
    }
}
template <class A, class N> ll power(A a, N n) {
    ll e0 = integer_value(n);

    if constexpr (is_modint_v<A>) {
        if (e0 < 0) {
            a = a.inv();
        }
        unsigned long long e = e0 < 0
                                   ? 0ULL - static_cast<unsigned long long>(e0)
                                   : static_cast<unsigned long long>(e0);
        A res = 1;
        while (e > 0) {
            if (e & 1) {
                res *= a;
            }
            e >>= 1;
            if (e) a *= a;
        }
        return res.val();
    } else {
        ll x = integer_value(a);
        assert(e0 >= 0);
        unsigned long long e = e0;
        ll res = 1;
        while (e > 0) {
            if (e & 1) {
                res *= x;
            }
            e >>= 1;
            if (e) x *= x;
        }
        return res;
    }
}

template <class A, class N, class M> ll power(A a_, N n_, M mod_) {
    ll a = integer_value(a_);
    ll n = integer_value(n_);
    ll mod = integer_value(mod_);

    assert(mod > 0);
    return atcoder::pow_mod(a, n, mod);
}

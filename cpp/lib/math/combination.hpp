#pragma once

#include <base.hpp>

// combinations

template <class mint> struct Comb {
    vector<mint> fac;
    vector<mint> finv;
    Comb(int n) : fac(n + 1), finv(n + 1) {
        fac[0] = 1;
        for (int i = 1; i <= n; i++) {
            fac[i] = fac[i - 1] * i;
        }
        finv[n] = fac[n].inv();
        for (int i = n; i >= 1; i--) {
            finv[i - 1] = finv[i] * i;
        }
    }
    mint factorial(int n) const { return fac[n]; }
    mint inv_factorial(int n) const { return finv[n]; }
    mint inv(int n) const {
        assert(n >= 1);
        return fac[n - 1] * finv[n];
    }
    mint comb(int n, int r) const {
        if (r < 0 || r > n)
            return 0;
        return fac[n] * finv[r] * finv[n - r];
    }
    mint perm(int n, int r) const {
        if (r < 0 || r > n)
            return 0;
        return fac[n] * finv[n - r];
    }
};

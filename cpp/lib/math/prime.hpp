#pragma once

#include <math/integer.hpp>

vector<ll> all_primes_le_(ll limit) {

    if (limit < 2)
        return {};
    if (limit == 2)
        return {2};

    size_t n_odds = static_cast<size_t>((limit - 3) / 2 + 1);
    vector<unsigned char> sieve(n_odds, 1);

    ll r = static_cast<ll>(isqrt(static_cast<unsigned long long>(limit)));

    if (r >= 3) {
        size_t last_i_to_check = static_cast<size_t>((r - 3) / 2);

        for (size_t i = 0; i <= last_i_to_check; ++i) {
            if (!sieve[i])
                continue;

            ll p = 2 * static_cast<ll>(i) + 3;
            size_t start = static_cast<size_t>((p * p - 3) / 2);

            for (size_t j = start; j < n_odds; j += static_cast<size_t>(p)) {
                sieve[j] = 0;
            }
        }
    }

    vector<ll> primes;
    primes.push_back(2);

    for (size_t i = 0; i < n_odds; ++i) {
        if (sieve[i]) {
            primes.push_back(2 * static_cast<ll>(i) + 3);
        }
    }

    return primes;
}

vector<ll> all_primes_in_(ll L, ll R) {

    if (R <= 2)
        return {};

    if (L < 0) {
        throw invalid_argument("L must be non-negative.");
    }

    if (L >= R)
        return {};

    size_t n = static_cast<size_t>(R - L);
    vector<unsigned char> is_prime(n, 1);

    if (L == 0) {
        if (n >= 1)
            is_prime[0] = 0;
        if (n >= 2)
            is_prime[1] = 0;
    } else if (L == 1) {
        is_prime[0] = 0;
    }

    ll limit = static_cast<ll>(isqrt(static_cast<unsigned long long>(R - 1)));

    auto base_primes = all_primes_le_(limit);

    for (ll p : base_primes) {
        ll pp = p * p;

        if (pp >= R)
            break;

        ll start = ((L + p - 1) / p) * p;
        if (start < pp)
            start = pp;

        for (ll x = start; x < R; x += p) {
            is_prime[static_cast<size_t>(x - L)] = 0;
        }
    }

    vector<ll> primes;

    for (size_t i = 0; i < n; ++i) {
        if (is_prime[i]) {
            primes.push_back(L + static_cast<ll>(i));
        }
    }

    return primes;
}

struct PrimeTools {
    static PrimeTools setup_primes() {
        return PrimeTools(all_primes_le_(10000));
    }

    /**
     * @brief n の素因数を重複ありで全列挙する。
     *
     * 例:
     * 20 -> [2, 2, 5]
     */
    vector<ll> factorize(ll n) const {
        vector<ll> out;
        factorize_impl(n, out);
        sort(all(out));
        return out;
    }

    vector<ll> &factorize(ll n, vector<ll> &out) const {
        factorize_impl(n, out);
        sort(out.begin(), out.end());
        return out;
    }

    /**
     * @brief n の素因数分解を {素数: 指数} 形式で返す。
     *
     * 例:
     * 20 -> {{2, 2}, {5, 1}}
     */
    map<ll, int> pf(ll n) const {
        auto fs = factorize(n);

        sort(fs.begin(), fs.end());

        map<ll, int> res;

        for (ll p : fs) {
            ++res[p];
        }

        return res;
    }

    /**
     * @brief 素因数分解から約数を全列挙する。
     *
     * 例:
     * {{2, 2}, {5, 1}}
     * ->
     * [1, 2, 4, 5, 10, 20]
     */
    vector<ll> divisors_from_pf(const map<ll, int> &pf,
                                bool need_sort = true) const {
        vector<ll> divs = {1};

        for (auto [p, a] : pf) {
            vector<ll> base = divs;

            ll mul = 1;

            for (int e = 0; e < a; ++e) {
                mul *= p;

                for (ll d : base) {
                    divs.push_back(d * mul);
                }
            }
        }

        if (need_sort) {
            sort(divs.begin(), divs.end());
        }

        return divs;
    }

  private:
    vector<ll> small_primes_;

    // Miller-Rabin
    static constexpr array<ll, 7> MR_BASES = {
        2LL, 325LL, 9375LL, 28178LL, 450775LL, 9780504LL, 1795265022LL,
    };

    // Pollard-Rho
    static constexpr array<pair<ll, ll>, 10> PR_SEEDS = {{
        {2, 1},
        {2, 3},
        {2, 5},
        {2, 7},
        {2, 11},
        {3, 1},
        {5, 1},
        {7, 1},
        {11, 1},
        {13, 1},
    }};

    explicit PrimeTools(vector<ll> small_primes)
        : small_primes_(std::move(small_primes)) {}
    static ll mul_mod(ll a, ll b, ll m) {
        return static_cast<ll>(static_cast<i128>(a) * b % m);
    }
    static ll pow_mod(ll a, ll e, ll m) {
        ll res = 1 % m;
        a %= m;
        while (e > 0) {
            if (e & 1) {
                res = mul_mod(res, a, m);
            }
            a = mul_mod(a, a, m);
            e >>= 1;
        }
        return res;
    }
    // Miller-Rabin
    bool is_prime_64(ll n) const {
        if (n < 2) {
            return false;
        }
        for (int i = 0; i < 12; ++i) {
            ll p = small_primes_[i];
            if (n % p == 0) {
                return n == p;
            }
        }
        ll d = n - 1;
        int s = 0;
        while (d % 2 == 0) {
            d /= 2;
            ++s;
        }
        for (ll a : MR_BASES) {
            if (a % n == 0) {
                return true;
            }
            ll x = pow_mod(a, d, n);
            if (x == 1 || x == n - 1) {
                continue;
            }
            bool passed = false;
            for (int i = 0; i < s - 1; ++i) {
                x = mul_mod(x, x, n);
                if (x == n - 1) {
                    passed = true;
                    break;
                }
            }
            if (!passed) {
                return false;
            }
        }
        return true;
    }
    static ll f_brent(ll x, ll c, ll m) { return (mul_mod(x, x, m) + c) % m; }
    ll pollard_rho_brent(ll n) const {
        if (n % 2 == 0) {
            return 2;
        }
        if (n % 3 == 0) {
            return 3;
        }
        for (auto [x0, c] : PR_SEEDS) {
            ll y = x0;
            ll r = 1;
            ll q = 1;
            ll g = 1;
            ll x = 0;
            ll ys = 0;
            while (g == 1) {
                x = y;
                for (ll i = 0; i < r; ++i) {
                    y = f_brent(y, c, n);
                }
                ll k = 0;
                while (k < r && g == 1) {
                    ys = y;
                    constexpr ll M = 128;
                    ll cnt = min(M, r - k);
                    for (ll i = 0; i < cnt; ++i) {
                        y = f_brent(y, c, n);
                        q = mul_mod(q, mod(x - y, n), n);
                    }
                    g = gcd(q, n);
                    k += M;
                }
                r <<= 1;
            }
            if (g == n) {
                g = 1;
                while (g == 1) {
                    ys = f_brent(ys, c, n);
                    g = gcd(abs(x - ys), n);
                }
            }
            if (1 < g && g < n) {
                return g;
            }
        }
        ll i = 5;
        while (i <= n / i) {
            if (n % i == 0) {
                return i;
            }
            if (n % (i + 2) == 0) {
                return i + 2;
            }
            i += 6;
        }
        return n;
    }
    void factorize_impl(ll n, vector<ll> &out) const {
        if (n < 0) {
            out.push_back(-1);
            n = -n;
        }
        if (n == 0 || n == 1) {
            return;
        }
        for (ll p : small_primes_) {
            if (p > n / p) {
                break;
            }
            if (n % p == 0) {
                while (n % p == 0) {
                    n /= p;
                    out.push_back(p);
                }
            }
        }
        if (n == 1) {
            return;
        }
        if (is_prime_64(n)) {
            out.push_back(n);
            return;
        }
        ll d = pollard_rho_brent(n);
        if (d == n) {
            out.push_back(n);
        } else {
            factorize_impl(d, out);
            factorize_impl(n / d, out);
        }
    }
};

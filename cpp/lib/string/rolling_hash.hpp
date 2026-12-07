#pragma once

#include <base.hpp>

namespace rolling_hash {

using ull = uint64_t;
using u128 = __uint128_t;

constexpr ull MOD = (1ULL << 61) - 1;

/**
 * @brief a + b mod MOD を返す。
 *
 * @pre 0 <= a, b < MOD
 */
ull add(ull a, ull b) {
    ull res = a + b;
    if (res >= MOD)
        res -= MOD;
    return res;
}

/**
 * @brief a - b mod MOD を返す。
 *
 * @pre 0 <= a, b < MOD
 */
ull sub(ull a, ull b) {
    if (a >= b)
        return a - b;
    return a + MOD - b;
}

/**
 * @brief a * b mod MOD を返す。
 */
ull mul(ull a, ull b) {
    u128 x = static_cast<u128>(a) * b;

    x = (x >> 61) + (x & MOD);

    if (x >= MOD)
        x -= MOD;

    return static_cast<ull>(x);
}

/**
 * @brief Rolling Hash で使用する base を返す。
 */
ull base() {
    static const ull b = [] {
        uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();

        mt19937_64 rng(seed);

        return uniform_int_distribution<ull>(1ULL << 10, MOD - 2)(rng);
    }();

    return b;
}

/**
 * @brief base^i を管理するテーブル。
 *
 * 必要な長さまで自動的に拡張される。
 */
vector<ull> &powers() {
    static vector<ull> p = {1};
    return p;
}

/**
 * @brief base^n まで powers を拡張する。
 */
void ensure_power(size_t n) {
    auto &p = powers();

    while (p.size() <= n) {
        p.push_back(mul(p.back(), base()));
    }
}

/**
 * @brief base^n mod MOD を返す。
 */
ull pow_base(size_t n) {
    ensure_power(n);
    return powers()[n];
}

/**
 * @brief 文字をハッシュ用の整数に変換する。
 */
ull value(char c) { return static_cast<unsigned char>(c) + 1; }

/**
 * @brief 左の文字列と右の文字列のハッシュを連結する。
 *
 * left_hash が文字列 L のハッシュ、
 * right_hash が文字列 R のハッシュのとき、
 * L + R のハッシュを返す。
 *
 * @param left_hash L のハッシュ
 * @param right_hash R のハッシュ
 * @param right_len R の長さ
 */
ull concat(ull left_hash, ull right_hash, size_t right_len) {
    return add(mul(left_hash, pow_base(right_len)), right_hash);
}

/**
 * @brief 通常の Rolling Hash。
 *
 * 任意の部分文字列 s[l, r) のハッシュを O(1) で取得する。
 */
struct RollingHash {
    vector<ull> hash;

    RollingHash(string_view s) : hash(s.size() + 1) {

        ensure_power(s.size());

        for (size_t i = 0; i < s.size(); i++) {
            hash[i + 1] = add(mul(hash[i], base()), value(s[i]));
        }
    }

    /**
     * @brief s[l, r) のハッシュを返す。
     *
     * @complexity O(1)
     */
    ull get(size_t l, size_t r) const {
        return sub(hash[r], mul(hash[l], pow_base(r - l)));
    }
};
// struct RollingHash {
//     vector<ull> hash;
//
//     RollingHash(vector<ll> s) : hash(s.size() + 1) {
//
//         ensure_power(s.size());
//
//         for (size_t i = 0; i < s.size(); i++) {
//             hash[i + 1] = add(mul(hash[i], base()), s[i]);
//         }
//     }
//
//     /**
//      * @brief s[l, r) のハッシュを返す。
//      *
//      * @complexity O(1)
//      */
//     ull get(size_t l, size_t r) const {
//         return sub(hash[r], mul(hash[l], pow_base(r - l)));
//     }
// };
} // namespace rolling_hash

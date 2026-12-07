#pragma once

#include <base.hpp>

mt19937_64 rng(random_device{}());

/**
 * @brief 閉区間 [l, r] から一様ランダムに整数を生成する。
 * @param l 生成する整数の下限
 * @param r 生成する整数の上限
 * @return l 以上 r 以下のランダムな整数
 * @pre l <= r
 *
 * @code
 * ll x = randint(1, 6);  // サイコロ
 * ll i = randint(0, N - 1);  // ランダムな添字
 * shuffle(all(A), rng);  // 数列 A のランダムな並べ替え
 * @endcode
 */
ll randint(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }


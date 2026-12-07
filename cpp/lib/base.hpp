#pragma once

// --- BEGIN SOURCE: https://github.com/HarutoKobayashi/cp-templates/blob/main/cpp/lib/base.hpp ---

#include <debug.hpp>

#include <atcoder/all>
#include <bits/stdc++.h>
#include <cassert>

using namespace std;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define elif else if
#define ld long double
#define ll long long
#define pb push_back
#define mp make_pair
#define LARGE_PRIME 999999999999999023ll
#define el '\n'
constexpr ll inf = 2e18;

using mint = atcoder::modint;

using i128 = __int128;
using ull = uint64_t;
using u128 = __uint128_t;

using std::views::keys;
using std::views::values;


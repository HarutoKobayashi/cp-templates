#pragma once

#include <base.hpp>

// ============================================================
// modint の入出力
// ============================================================

// static_modint
template <int MOD>
istream &operator>>(istream &is, atcoder::static_modint<MOD> &x) {
    long long v;
    is >> v;
    x = v;
    return is;
}
template <int MOD>
ostream &operator<<(ostream &os, const atcoder::static_modint<MOD> &x) {
    return os << x.val();
}

// dynamic_modint
template <int id>
istream &operator>>(istream &is, atcoder::dynamic_modint<id> &x) {
    long long v;
    is >> v;
    x = v;
    return is;
}
template <int id>
ostream &operator<<(ostream &os, const atcoder::dynamic_modint<id> &x) {
    return os << x.val();
}

// ============================================================
// 出力
// ============================================================

template <class T>
concept StringLike = same_as<remove_cvref_t<T>, string> ||
                     same_as<remove_cvref_t<T>, string_view> ||
                     is_convertible_v<T, const char *>;

template <class T>
concept PrintableRange = ranges::range<T> && (!StringLike<T>);

template <class T> void print_one(const T &x) { cout << x; }
template <class T> void print_arg(const T &x, bool &first) {
    if constexpr (PrintableRange<T>) {
        for (const auto &e : x) {
            if (!first)
                cout << ' ';
            first = false;
            print_one(e);
        }
    } else {
        if (!first)
            cout << ' ';
        first = false;
        print_one(x);
    }
}

template <class T, class U> void print_arg(const pair<T, U> &p, bool &first) {
    print_arg(p.first, first);
    print_arg(p.second, first);
}

/**
 * @brief 任意個の引数を空白区切りで出力し、最後に改行する。
 * @param args 出力する値、文字列、range、pair など
 * @note range の各要素は operator<< で出力可能である必要がある。
 *       二次元 vector や vector<pair<T, U>> の直接出力には対応しない。
 *
 * @code
 * print(1, 2, 3);                  // 1 2 3
 * print("Yes");                    // Yes
 * print(vector<int>{1, 2, 3});     // 1 2 3
 * print(make_pair(1, 2), 3);        // 1 2 3
 * print("Answer:", 42);             // Answer: 42
 * print();                         // 改行のみ
 * @endcode
 */
template <class... Args> void print(const Args &...args) {
    bool first = true;
    (print_arg(args, first), ...);
    cout << '\n';
}

/**
 * @brief print() で出力した後、return 0; を実行する。
 *
 * @code
 * if (N == 0) kill("No");
 * @endcode
 */
#define kill(...)                                                              \
    do {                                                                       \
        print(__VA_ARGS__);                                                    \
        return 0;                                                              \
    } while (0)


// ============================================================
// 入力
// ============================================================

/**
 * @brief vector の各要素を順に入力する。
 * @param n 入力先の vector
 * @note あらかじめ必要なサイズを確保しておくこと。
 *
 * @code
 * vector<ll> A(N);
 * getvec(A);
 * @endcode
 */
template <class T> void getvec(vector<T> &n) {
    for (int i = 0; i < int(n.size()); i++)
        cin >> n[i];
}

template <class... Ts> void read(Ts &...xs) { (cin >> ... >> xs); }

/**
 * @brief ll 型の変数を宣言し、順に入力する。
 * @note if 文などの直下では波括弧が必要。
 */
#define getints(...)                                                           \
    ll __VA_ARGS__;                                                            \
    read(__VA_ARGS__)


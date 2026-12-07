#pragma once

#include <base.hpp>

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
template <class... Args> void print(const Args &...args) {
    bool first = true;
    (print_arg(args, first), ...);
    cout << '\n';
}

#define kill(...)                                                              \
    do {                                                                       \
        print(__VA_ARGS__);                                                    \
        return 0;                                                              \
    } while (0)

// io
void setup() {
    ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cout << fixed << setprecision(15);
}
template <class T> void getvec(vector<T> &n) {
    for (int i = 0; i < int(n.size()); i++)
        cin >> n[i];
}
template <class T, class K> void getvec(vector<T> &n, vector<K> &m) {
    for (int i = 0; i < int(n.size()); i++)
        cin >> n[i] >> m[i];
}
template <class... Ts> void read(Ts &...xs) { (cin >> ... >> xs); }
#define getints(...)                                                           \
    ll __VA_ARGS__;                                                            \
    read(__VA_ARGS__)

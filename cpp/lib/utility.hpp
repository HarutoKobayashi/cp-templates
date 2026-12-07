#pragma once

#include <base.hpp>

// ============================================================
// range
// ============================================================

// 引数を ll 型に統一
template <class T> constexpr ll range_arg(T x) {
    if constexpr (requires { x.val(); }) {
        return static_cast<ll>(x.val());
    } else {
        return static_cast<ll>(x);
    }
}
struct Range : std::ranges::view_interface<Range> {
private:
    using U = std::make_unsigned_t<ll>;
    static constexpr U dist(ll a, ll b) {
        return static_cast<U>(b) - static_cast<U>(a);
    }
    static constexpr U step_size(ll s) {
        return s > 0 ? static_cast<U>(s) : U(0) - static_cast<U>(s);
    }

public:
    struct S {ll r;};

    struct I {
        using value_type = ll;
        using difference_type = ll;
        using iterator_concept = std::forward_iterator_tag;
        using iterator_category = std::input_iterator_tag;

        ll x = 0, r = 0, s = 1;

        constexpr ll operator*() const { return x; }
        constexpr I &operator++() {
            U remaining = s > 0 ? dist(x, r) : dist(r, x);
            if (remaining <= step_size(s)) x = r;
            else x += s;
            return *this;
        }

        constexpr I operator++(int) {
            I old = *this;
            ++*this;
            return old;
        }

        friend constexpr bool operator==(const I &, const I &) = default;
        friend constexpr bool operator==(const I &i, const S &end) {
            return i.s > 0 ? i.x >= end.r : i.x <= end.r;
        }
    };

    ll l, r, s;

    constexpr Range(ll l, ll r, ll s) : l(l), r(r), s(s) {
        if (s == 0) throw std::invalid_argument("range() step must not be zero");
    }

    constexpr I begin() const { return {l, r, s}; }
    constexpr S end() const { return {r}; }

    constexpr U size() const {
        if (s > 0 ? l >= r : l <= r) return 0;
        U d = s > 0 ? dist(l, r) : dist(r, l);
        U step = step_size(s);
        return d / step + (d % step != 0);
    }
};
template <> inline constexpr bool std::ranges::enable_borrowed_range<Range> = true;

template <class A> constexpr auto range(A r) {
    return Range{0, range_arg(r), 1};
}
template <class A, class B> constexpr auto range(A l, B r) {
    return Range{range_arg(l), range_arg(r), 1};
}
template <class A, class B, class C> constexpr auto range(A l, B r, C s) {
    return Range{range_arg(l), range_arg(r), range_arg(s)};
}
template <class C> constexpr ll len(C &&c) {
    return static_cast<ll>(std::ranges::size(c));
}

// ============================================================
// 最大値・最小値・総和
// ============================================================

namespace utility_detail {
template <class V, class Key, class Ref>
auto key_value(Key &key, Ref &&x) {
    if constexpr (std::same_as<std::remove_cvref_t<Ref>, V>) {
        return std::invoke(key, std::forward<Ref>(x));
    } else {
        V value = std::forward<Ref>(x);
        return std::invoke(key, value);
    }
}

template <bool Max, bool Index, std::ranges::input_range R, class Key>
auto extreme(R &&r, Key &key, const char *error) {
    using V = std::ranges::range_value_t<R>;
    auto it = std::ranges::begin(r);
    const auto last = std::ranges::end(r);
    if (it == last) throw std::invalid_argument(error);
    using Result = std::conditional_t<Index, ll, V>;
    std::optional<Result> best;
    if constexpr (Index) best.emplace(0);
    else best.emplace(*it);
    using K = decltype(key_value<V>(key, *it));
    std::optional<K> best_key{std::in_place, key_value<V>(key, *it)};
    ll i = 0;
    for (++it; it != last; ++it) {
        ++i;
        auto k = key_value<V>(key, *it);
        bool better;
        if constexpr (Max) better = *best_key < k;
        else better = k < *best_key;

        if (better) {
            if constexpr (Index) best.emplace(i);
            else best.emplace(*it);
            best_key.emplace(std::move(k));
        }
    }
    return std::move(*best);
}

}  // namespace utility_detail

/**
 * @brief range 内で key の値が最大となる要素を返す。
 * @param r 探索対象の range
 * @param key 各要素の比較基準を与える関数（省略時は要素自身）
 * @return key の値が最大となる要素のコピー
 * @pre r が空でないこと。
 * @note Python の max(r, key=...) に相当する。
 *       最大となる要素が複数ある場合は最初の要素を返す。
 *       key の値ではなく、元の要素を返すことに注意。
 *       key は元の要素を変更せず、独立に保持できる比較値を返すこと。
 *       計算量: O(N)（key の評価・比較・要素のコピーを O(1) とする）
 *
 * @code
 * amax(vector<int>{3, 1, 4});  // 4
 *
 * vector<int> A = {-5, 2, 3};
 * amax(A, [](int x) { return abs(x); });  // -5
 *
 * vector<pair<int, int>> B = {{1, 5}, {3, 2}};
 * amax(B, [](auto p) { return p.second; });  // {1, 5}
 * @endcode
 */
template <std::ranges::input_range R, class Key = std::identity>
auto amax(R &&r, Key key = {}) {
    return utility_detail::extreme<true, false>(
        std::forward<R>(r), key, "amax() arg is an empty range");
}

/**
 * @brief range 内で key の値が最小となる要素を返す。
 * @param r 探索対象の range
 * @param key 各要素の比較基準を与える関数（省略時は要素自身）
 * @return key の値が最小となる要素のコピー
 * @pre r が空でないこと。
 * @note Python の min(r, key=...) に相当する。
 *       最小となる要素が複数ある場合は最初の要素を返す。
 *       key の値ではなく、元の要素を返すことに注意。
 *       key は元の要素を変更せず、独立に保持できる比較値を返すこと。
 *       計算量: O(N)（key の評価・比較・要素のコピーを O(1) とする）
 *
 * @code
 * amin(vector<int>{3, 1, 4});  // 1
 *
 * vector<int> A = {-5, -2, 3};
 * amin(A, [](int x) { return abs(x); });  // -2
 * @endcode
 */
template <std::ranges::input_range R, class Key = std::identity>
auto amin(R &&r, Key key = {}) {
    return utility_detail::extreme<false, false>(
        std::forward<R>(r), key, "amin() arg is an empty range");
}

/**
 * @brief range 内で key の値が最大となる要素の位置を ll 型で返す。
 * @param r 探索対象の range
 * @param key 比較基準を与える関数（省略時は要素自身）
 * @return 0-indexed の位置（走査順序に基づく）
 * @pre r が空でないこと。空の場合は std::invalid_argument を投げる。
 * @note 同値なら最初の要素を採用する。計算量: O(N)
 *
 * @code
 * argmax(vector<int>{3, 8, 2, 8});  // 1
 * argmax(vector<int>{-5, 2, 3}, [](int x) { return abs(x); });  // 0
 * @endcode
 */
template <std::ranges::input_range R, class Key = std::identity>
ll argmax(R &&r, Key key = {}) {
    return utility_detail::extreme<true, true>(
        std::forward<R>(r), key, "argmax() arg is an empty range");
}

/**
 * @brief range 内で key の値が最小となる要素の位置を ll 型で返す。
 * @param r 探索対象の range
 * @param key 比較基準を与える関数（省略時は要素自身）
 * @return 0-indexed の位置（走査順序に基づく）
 * @pre r が空でないこと。空の場合は std::invalid_argument を投げる。
 * @note 同値なら最初の要素を採用する。計算量: O(N)
 *
 * @code
 * argmin(vector<int>{3, 1, 4, 1});  // 1
 * @endcode
 */
template <std::ranges::input_range R, class Key = std::identity>
ll argmin(R &&r, Key key = {}) {
    return utility_detail::extreme<false, true>(
        std::forward<R>(r), key, "argmin() arg is an empty range");
}

/**
 * @brief range 内の要素の総和を求める。
 * @param r 総和を求める range
 * @param init 初期値（デフォルトは ll 型の 0）
 * @return init + range 内の要素の総和
 * @note 戻り値および内部の累積値の型は、
 *       要素の型と init の型の common_type_t となる。
 *       r が空の場合は init に相当する値を返す。
 *       計算量: O(N)（各加算を O(1) とする）
 *
 * @code
 * vector<int> A = {1, 2, 3};
 * asum(A);       // 6 (ll)
 * asum(A, 0);    // 6 (int)
 * asum(A, 10);   // 16 (int)
 * @endcode
 */
template <std::ranges::input_range R, class Init = ll>
auto asum(R &&r, Init init = {}) {
    using V = std::ranges::range_value_t<R>;
    using T = std::common_type_t<V, Init>;
    T ans = static_cast<T>(init);
    for (auto &&x : r)
        ans += x;
    return ans;
}

// ============================================================
// コンテナの変換
// ============================================================

/**
 * @brief range の全要素を vector にコピーする。
 * @param r 変換元の range
 * @return 元のコンテナと同じ走査順序で要素を格納した vector
 * @note 計算量: O(N)（各要素のコピーを O(1) とする）
 *       追加空間計算量: O(N)
 *
 * @code
 * set<int> S = {3, 1, 2};
 * auto A = to_vector(S);  // vector<int>{1, 2, 3}
 * auto B = to_vector(range(5));  // vector<ll>{0, 1, 2, 3, 4}
 * @endcode
 */
template <std::ranges::input_range R>
auto to_vector(R &&r) {
    using T = std::ranges::range_value_t<R>;
    vector<T> res;
    if constexpr (std::ranges::sized_range<R>) {
        res.reserve(std::ranges::size(r));
    }
    for (auto &&x : r) res.emplace_back(x);
    return res;
}

// ============================================================
// ソート・反転・重複除去
// ============================================================

/**
 * @brief 要素を key の昇順に並べた vector を返す。
 * @param r ソート対象の range
 * @param key 比較基準を与える関数（省略時は要素自身）
 * @note 元の range は変更しない。同値の要素の順序は維持する。
 *       要素はコピー・ソート可能であること。
 *       計算量: 通常 O(N log N)、補助メモリ不足時 O(N log^2 N)
 *
 * @code
 * sorted(vector<int>{3, 1, 2});  // {1, 2, 3}
 * sorted(vector<int>{-5, 2, -3}, [](int x) { return abs(x); });  // {2, -3, -5}
 * @endcode
 */
template <std::ranges::input_range R, class Key = std::identity>
auto sorted(R &&r, Key key = {}) {
    auto res = to_vector(std::forward<R>(r));
    std::stable_sort(res.begin(), res.end(), [&](const auto &a, const auto &b) {
        return std::invoke(key, a) < std::invoke(key, b);
    });
    return res;
}

/**
 * @brief 要素の走査順序を反転した vector を返す。
 * @param r 反転対象の range
 * @note 元の range は変更しない。計算量: O(N)
 *       双方向に走査できない場合は、コピー後に vector を反転する。
 *
 * @code
 * reversed(vector<int>{3, 1, 2});  // {2, 1, 3}
 * reversed(range(5));  // {4, 3, 2, 1, 0}
 * @endcode
 */
template <std::ranges::input_range R>
auto reversed(R &&r) {
    if constexpr (std::ranges::bidirectional_range<R>) {
        auto first = std::ranges::begin(r);
        auto last = std::ranges::next(first, std::ranges::end(r));
        return to_vector(std::ranges::subrange(
            std::make_reverse_iterator(last), std::make_reverse_iterator(first)));
    } else {
        auto res = to_vector(std::forward<R>(r));
        std::reverse(res.begin(), res.end());
        return res;
    }
}

/**
 * @brief 昇順にソートし、重複を除去した vector を返す。
 * @param r 変換対象の range
 * @note 元の range は変更しない。重複の判定には == を用いる。
 *       計算量: O(N log N)
 *
 * @code
 * unique_sorted(vector<int>{3, 1, 2, 3, 1});  // {1, 2, 3}
 * @endcode
 */
template <std::ranges::input_range R>
auto unique_sorted(R &&r) {
    auto res = to_vector(std::forward<R>(r));
    std::sort(res.begin(), res.end());
    res.erase(std::unique(res.begin(), res.end()), res.end());
    return res;
}

/**
 * @brief 要素の key が昇順になるように並べた添字列を返す。
 * @param r ランダムアクセス可能な range
 * @param key 比較基準を与える関数（省略時は要素自身）
 * @return 0-indexed の添字を並べた vector<ll>
 * @note 元の range は変更しない。同値なら元の添字順を維持する。
 *       計算量: 通常 O(N log N)、補助メモリ不足時 O(N log^2 N)
 *
 * @code
 * sorted_indices(vector<int>{40, 10, 30, 20});  // {1, 3, 2, 0}
 * @endcode
 */
template <std::ranges::random_access_range R, class Key = std::identity>
auto sorted_indices(R &&r, Key key = {}) {
    vector<ll> res(std::ranges::distance(r));
    std::iota(res.begin(), res.end(), 0LL);
    auto first = std::ranges::begin(r);
    std::stable_sort(res.begin(), res.end(), [&](ll i, ll j) {
        return std::invoke(key, *(first + i)) < std::invoke(key, *(first + j));
    });
    return res;
}

// ============================================================
// ビット操作
// ============================================================

namespace utility_detail {

template <class T> constexpr auto unsigned_abs(T x) {
    static_assert(std::is_integral_v<T>);
    static_assert(!std::is_same_v<std::remove_cv_t<T>, bool>);
    using U = std::make_unsigned_t<T>;
    U u = static_cast<U>(x);
    if constexpr (std::is_signed_v<T>) {
        if (x < 0) u = U(0) - u;
    }
    return u;
}

}  // namespace utility_detail

template <class T> constexpr int bit_count(T x) {
    return std::popcount(utility_detail::unsigned_abs(x));
}

template <class T> constexpr int bit_length(T x) {
    return std::bit_width(utility_detail::unsigned_abs(x));
}

// ============================================================
// 最小値・最大値の更新
// ============================================================

constexpr bool chmin(auto &a, const auto &b) {
    if (b < a) {
        a = b;
        return true;
    }
    return false;
}
constexpr bool chmax(auto &a, const auto &b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

// ============================================================
// vector
// ============================================================

namespace utility_detail {

template <class T, size_t D>
struct nested_vector {
    using type = vector<typename nested_vector<T, D - 1>::type>;
};

template <class T>
struct nested_vector<T, 0> {
    using type = T;
};

}  // namespace utility_detail

template <class T, size_t D = 1> requires (D >= 1)
using Vec = typename utility_detail::nested_vector<T, D>::type;

namespace utility_detail {

template <size_t I, class T, size_t D>
Vec<T, D - I> make_vec(const array<ll, D> &dims, const T &init) {
    if (dims[I] == 0) return {};
    if constexpr (I + 1 == D) {
        return vector<T>(dims[I], init);
    } else {
        auto in = make_vec<I + 1>(dims, init);
        return Vec<T, D - I>(dims[I], in);
    }
}

template <class T, class Seq>
struct vec_factory;
template <class T, size_t... I>
struct vec_factory<T, std::index_sequence<I...>> {
    static constexpr size_t D = sizeof...(I);
    using result_type = Vec<T, D>;

    template <size_t>
    using size_arg_t = ll;

    result_type operator()(size_arg_t<I>... sizes,
                           const T &init = T{}) const {
        return build({sizes...}, init);
    }
    template <class... Sizes>
        requires (sizeof...(Sizes) < D && (std::convertible_to<Sizes, ll> && ...))
    result_type operator()(Sizes... sizes) const {
        return build({static_cast<ll>(sizes)...}, T{});
    }

private:
    static result_type build(const array<ll, D> &dims, const T &init) {
        for (ll n : dims) {
            if (n < 0) throw std::invalid_argument("vec() size must not be negative");
        }
        return make_vec<0>(dims, init);
    }
};

// fill で再帰的に辿るコンテナは vector のみに限定する。
template <class T>
struct vector_traits {
    static constexpr bool is_vector = false;
    using leaf_type = T;
};
template <class T, class Alloc>
struct vector_traits<vector<T, Alloc>> {
    static constexpr bool is_vector = true;
    using leaf_type = typename vector_traits<T>::leaf_type;
};
template <class T, class V>
constexpr bool fillable() {
    if constexpr (std::is_assignable_v<T &, const V &>) return true;
    else if constexpr (vector_traits<T>::is_vector) {
        return fillable<typename T::value_type, V>();
    } else return false;
}
template <class T, class Alloc, class V>
void fill_vector(vector<T, Alloc> &a, const V &x) {
    if constexpr (std::is_assignable_v<T &, const V &>) {
        std::fill(a.begin(), a.end(), x);
    } else {
        for (auto &v : a) fill_vector(v, x);
    }
}

}  // namespace utility_detail

template <class T, size_t D = 1> requires (D >= 1)
inline constexpr utility_detail::vec_factory<T, std::make_index_sequence<D>> vec{};

/**
 * @brief vector の要素を指定した値で一括更新する。
 * @param a 更新対象の vector（多次元でもよい）
 * @param x 代入する値
 * @note 要素に x を代入できる最も外側の階層で std::fill を行う。
 *       代入できない場合は、内側の vector に限って再帰する。
 *       array, pair, string などの非 vector 要素は分解しない。
 *       vector 自体を要素として代入する場合は、内側の形状も変化し得る。
 *       波括弧初期化の型は、最も内側の非 vector 要素の型とする。
 *       std::fill(first, last, value) とは引数の個数が異なるため共存できる。
 *
 * @code
 * fill(dp, inf);
 * fill(seen, false);
 * fill(P, {-1, -1});        // P の要素が array<ll, 2> の場合
 * fill(G, vector<ll>{});    // 各頂点の隣接リストを空にする
 * @endcode
 */
template <class T, class Alloc, class V = typename utility_detail::vector_traits<T>::leaf_type>
    requires (utility_detail::fillable<T, V>())
void fill(vector<T, Alloc> &a, const V &x) {
    utility_detail::fill_vector(a, x);
}

#pragma once

#include <base.hpp>

// range

template <class T> auto range_arg(T x) {
    if constexpr (requires { x.val(); }) {
        return static_cast<int>(x.val());
    } else if constexpr (std::unsigned_integral<T> && !std::same_as<T, bool>) {
        return static_cast<std::make_signed_t<T>>(x);
    } else {
        return x;
    }
}

template <class T> struct Range {
    struct I {
        T x;
        T s;
        T operator*() const { return x; }
        bool operator!=(const I &r) const { return s > 0 ? x < r.x : x > r.x; }
        I &operator++() {
            x += s;
            return *this;
        }
    };
    T l;
    T r;
    T s;
    I begin() const { return {l, s}; }
    I end() const { return {r, s}; }
};
template <class A> auto range(A r) {
    auto rr = range_arg(r);
    using T = common_type_t<decltype(rr), int>;
    return Range<T>{0, rr, 1};
}
template <class A, class B> auto range(A l, B r) {
    auto left = range_arg(l);
    auto right = range_arg(r);
    using T = common_type_t<decltype(left), decltype(right), int>;
    return Range<T>{left, right, 1};
}
template <class A, class B, class C> auto range(A l, B r, C s) {
    auto left = range_arg(l);
    auto right = range_arg(r);
    auto ss = range_arg(s);
    using T = common_type_t<decltype(left), decltype(right), decltype(ss)>;
    assert(ss != 0);
    return Range<T>{left, right, ss};
}

template <class C> constexpr int len(const C &c) {
    return static_cast<int>(std::size(c));
}

// bisect
template <class T> int bisect_left(const vector<T> &a, const T &x) {
    return lower_bound(all(a), x) - a.begin();
}
template <class T> int bisect_right(const vector<T> &a, const T &x) {
    return upper_bound(all(a), x) - a.begin();
}

// max, min, sum
template <std::ranges::input_range R, class Key = std::identity>
auto amax(R &&r, Key key = {}) {
    using V = std::ranges::range_value_t<R>;
    auto it = std::ranges::begin(r);
    const auto last = std::ranges::end(r);
    if (it == last) {
        throw std::invalid_argument("amax() arg is an empty range");
    }
    V best = *it;
    using K = std::remove_cvref_t<std::invoke_result_t<Key &, decltype(*it)>>;
    K best_key = std::invoke(key, *it);
    for (++it; it != last; ++it) {
        K k = std::invoke(key, *it);

        if (best_key < k) {
            best = *it;
            best_key = std::move(k);
        }
    }
    return best;
}
template <std::ranges::input_range R, class Key = std::identity>
auto amin(R &&r, Key key = {}) {
    using V = std::ranges::range_value_t<R>;
    auto it = std::ranges::begin(r);
    const auto last = std::ranges::end(r);
    if (it == last) {
        throw std::invalid_argument("amin() arg is an empty range");
    }
    V best = *it;
    using K = std::remove_cvref_t<std::invoke_result_t<Key &, decltype(*it)>>;
    K best_key = std::invoke(key, *it);
    for (++it; it != last; ++it) {
        K k = std::invoke(key, *it);
        if (k < best_key) {
            best = *it;
            best_key = std::move(k);
        }
    }
    return best;
}
template <std::ranges::input_range R, class Init = int>
auto asum(R &&r, Init init = {}) {
    using V = std::ranges::range_value_t<R>;
    using T = std::common_type_t<V, Init>;
    T ans = static_cast<T>(init);
    for (auto &&x : r)
        ans += x;
    return ans;
}

template <class Container> auto to_vector(const Container &c) {
    using T = typename Container::value_type;
    return vector<T>(c.begin(), c.end());
}

// bit
template <class T> int bit_count(T x) {
    static_assert(std::is_integral_v<T>);
    static_assert(!std::is_same_v<std::remove_cv_t<T>, bool>);
    using U = std::make_unsigned_t<T>;
    U u;
    if constexpr (std::is_signed_v<T>) {
        u = (x < 0) ? U(0) - static_cast<U>(x) : static_cast<U>(x);
    } else {
        u = x;
    }
    return std::popcount(u);
}
template <class T> int bit_length(T x) {
    static_assert(std::is_integral_v<T>);
    using U = std::make_unsigned_t<T>;

    U u = static_cast<U>(x);
    if constexpr (std::is_signed_v<T>) {
        if (x < 0)
            u = U(0) - u;
    }

    int res = 0;
    while (u) {
        ++res;
        u >>= 1;
    }
    return res;
}

bool chmin(auto &a, const auto &b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}
bool chmax(auto &a, const auto &b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}

template<class T> using vec2 = vector<vector<T>>;
template<class T> using vec3 = vector<vec2<T>>;
template<class T> using vec4 = vector<vec3<T>>;

template<class T, class Head, class... Tail>
auto vec(Head n, Tail... rest) {
    if constexpr (sizeof...(Tail) == 0) return T(n);
    else {
        auto in = vec<T>(rest...);
        return vector<decltype(in)>(n, in);
    }
}

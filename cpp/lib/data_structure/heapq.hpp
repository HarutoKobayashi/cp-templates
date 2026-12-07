#pragma once

#include <base.hpp>

// heap
namespace heapq {
namespace detail {
template <class T> void siftdown(vector<T> &h, int start, int pos) {
    T x = std::move(h[pos]);

    while (pos > start) {
        int par = (pos - 1) / 2;

        if (!(x < h[par]))
            break;

        h[pos] = std::move(h[par]);
        pos = par;
    }

    h[pos] = std::move(x);
}

template <class T> void siftup(vector<T> &h, int pos) {
    int n = (int)h.size();
    int start = pos;

    T x = std::move(h[pos]);

    int child = 2 * pos + 1;

    while (child < n) {
        int right = child + 1;

        // 小さい方の子を選ぶ
        if (right < n && !(h[child] < h[right])) {
            child = right;
        }

        h[pos] = std::move(h[child]);
        pos = child;
        child = 2 * pos + 1;
    }

    h[pos] = std::move(x);
    siftdown(h, start, pos);
}

} // namespace detail
template <class T> void heapify(vector<T> &h) {
    for (int i = (int)h.size() / 2 - 1; i >= 0; --i) {
        detail::siftup(h, i);
    }
}
template <class T> void heappush(vector<T> &h, T x) {
    h.push_back(std::move(x));
    detail::siftdown(h, 0, (int)h.size() - 1);
}
template <class T> T heappop(vector<T> &h) {
    if (h.empty()) {
        throw out_of_range("heappop from empty heap");
    }
    T last = std::move(h.back());
    h.pop_back();
    if (h.empty()) {
        return last;
    }
    T res = std::move(h[0]);
    h[0] = std::move(last);
    detail::siftup(h, 0);
    return res;
}

} // namespace heapq
using namespace heapq;

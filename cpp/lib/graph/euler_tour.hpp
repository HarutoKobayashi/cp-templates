#pragma once

#include <base.hpp>

// tour
/** @brief 木の DFS 行きがけ順（preorder）と、各部分木に対応する区間を求める。
 * Returns:
 * order : 行きがけ順に並べた頂点番号
 * tin   : tin[v] は order 中での v の位置
 * tout  : v の部分木は order[tin[v]:tout[v]] に対応
 * par   : v の親。root の親は -1
 * dep   : root からの深さ
 * size  : v を根とする部分木の頂点数
 * Complexity: O(n)
 **/
tuple<vector<int>, vector<int>, vector<int>, vector<int>, vector<int>,
      vector<int>>
euler_tour(ll n, const vector<vector<ll>> &graph, int root = 0) {
    vector<int> par(n, -1);
    vector<int> dep(n, 0);
    vector<int> order;
    order.reserve(n);

    vector<int> st = {root};

    while (!st.empty()) {
        int v = st.back();
        st.pop_back();

        order.push_back(v);
        int p = par[v];

        for (int u : graph[v]) {
            if (u == p)
                continue;

            par[u] = v;
            dep[u] = dep[v] + 1;
            st.push_back(u);
        }
    }

    vector<int> tin(n);
    for (int i = 0; i < n; ++i) {
        tin[order[i]] = i;
    }

    vector<int> size(n, 1);
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int v = *it;
        if (par[v] >= 0) {
            size[par[v]] += size[v];
        }
    }

    vector<int> tout(n);
    for (int v = 0; v < n; ++v) {
        tout[v] = tin[v] + size[v];
    }

    return {order, tin, tout, par, dep, size};
}

/**
 * @brief LCA 用の長さ 2N-1 の Euler Tour を構築する。
 *
 * @return (tour, first, dep)
 * - tour : Euler Tour の頂点列
 * - first : 各頂点が tour に最初に現れる位置
 * - dep : 根からの深さ
 *
 * @note 時間・空間計算量 O(N)。
 */
template <class I>
tuple<vector<int>, vector<int>, vector<int>>
euler_tour_lca(int n, const vector<vector<I>> &graph, int root = 0) {
    assert(n > 0 && 0 <= root && root < n);
    assert(graph.size() == n);

    vector<int> par(n, -1);
    vector<int> dep(n, 0);
    vector<int> first(n);

    vector<int> tour;
    tour.reserve(2 * n - 1);

    vector<int> st = {root};

    while (!st.empty()) {
        int v = st.back();
        st.pop_back();

        if (v >= 0) {
            first[v] = (int)tour.size();
            tour.push_back(v);

            int p = par[v];

            for (auto it = graph[v].rbegin(); it != graph[v].rend(); ++it) {
                int u = *it;
                if (u == p)
                    continue;

                par[u] = v;
                dep[u] = dep[v] + 1;

                st.push_back(~v);
                st.push_back(u);
            }
        } else {
            tour.push_back(~v);
        }
    }

    return {tour, first, dep};
}

namespace euler_tour_detail {

struct index {
    int n, root;
    vector<int> order, tin, tout, par, dep, size;

    template <class I>
    index(const vector<vector<I>>& graph, int root)
        : n((int)graph.size()), root(root), tin(n, -1), tout(n),
          par(n, -1), dep(n), size(n, 1) {
        assert(n > 0 && 0 <= root && root < n);
        order.reserve(n);
        vector<int> st = {root};

        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            tin[v] = (int)order.size();
            order.push_back(v);

            for (auto it = graph[v].rbegin(); it != graph[v].rend(); ++it) {
                int u = (int)*it;
                assert(0 <= u && u < n);
                if (u == par[v]) continue;
                assert(u != root && par[u] == -1);

                par[u] = v;
                dep[u] = dep[v] + 1;
                st.push_back(u);
            }
        }
        assert((int)order.size() == n);

        for (int i = n - 1; i >= 0; --i) {
            int v = order[i];
            if (par[v] != -1) size[par[v]] += size[v];
        }
        for (int v = 0; v < n; ++v) {
            tout[v] = tin[v] + size[v];
        }
    }

    pair<int, int> subtree_range(int v) const {
        return {tin[v], tout[v]};
    }
};

template <class S>
vector<S> reorder(const vector<S>& a, const vector<int>& order) {
    assert(a.size() == order.size());
    vector<S> b;
    b.reserve(a.size());
    for (int v : order) b.push_back(a[v]);
    return b;
}

} // namespace euler_tour_detail

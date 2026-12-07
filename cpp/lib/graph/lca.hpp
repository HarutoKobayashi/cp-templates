#pragma once

#include <base.hpp>
#include <data_structure/sparse_table.hpp>
#include <graph/euler_tour.hpp>

/**
 * @brief Euler Tour と Sparse Table を用いた最小共通祖先 (LCA)。
 *
 * @details 連結な木を対象とする。頂点番号は 0-indexed。
 * @note 構築 O(N log N)、クエリ O(1)、空間 O(N log N)。
 *
 * @code
 * LCA lca(graph);        // 頂点 0 を根とする
 * LCA lca2(graph, root); // 根を指定する
 *
 * int p = lca.find(u, v);
 * @endcode
 */
class LCA {
  private:
    using P = pair<int, int>;

    static P op(P a, P b) {
        return min(a, b);
    }

    vector<int> first;
    SparseTable<P, op> st;

    static vector<P> make_data(const vector<int> &tour,
                               const vector<int> &dep) {
        vector<P> a;
        a.reserve(tour.size());
        for (int v : tour) {
            a.emplace_back(dep[v], v);
        }
        return a;
    }

    LCA(tuple<vector<int>, vector<int>, vector<int>> data)
        : first(move(get<1>(data))),
          st(make_data(get<0>(data), get<2>(data))) {}

  public:
    template <class I>
    LCA(const vector<vector<I>> &graph, int root = 0)
        : LCA(euler_tour_lca(graph.size(), graph, root)) {}

    int find(int u, int v) const {
        int l = first[u], r = first[v];
        if (l > r) swap(l, r);
        return st.query(l, r + 1).second;
    }
};

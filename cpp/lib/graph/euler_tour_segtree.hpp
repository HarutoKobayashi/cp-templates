#pragma once

#include <graph/euler_tour.hpp>

/**
 * @brief Euler Tour + Segment Tree
 *
 * 初期配列 a[v] は頂点番号順。
 * get/set は頂点番号を指定する。
 **/
template <class S, S (*op)(S, S), S (*e)()>
struct euler_tour_segtree : euler_tour_detail::index {
    atcoder::segtree<S, op, e> seg;

    template <class I>
    euler_tour_segtree(const vector<vector<I>>& graph, int N, int root)
        : euler_tour_detail::index(graph, root), seg(N) {
        assert(N == n);
    }

    template <class I>
    euler_tour_segtree(const vector<vector<I>>& graph, const vector<S>& a, int root)
        : euler_tour_detail::index(graph, root),
          seg(euler_tour_detail::reorder(a, order)) {}

    // 頂点操作
    void set(int v, S x) { seg.set(tin[v], x); }
    S get(int v) const { return seg.get(tin[v]); }

    // Euler Tour 上の区間操作
    S prod(int l, int r) const { return seg.prod(l, r); }
    S all_prod() const { return seg.all_prod(); }

    // 部分木操作
    S subtree_prod(int v) const {
        return seg.prod(tin[v], tout[v]);
    }

    template <bool (*g)(S)>
    int max_right(int l) const {
        return seg.template max_right<g>(l);
    }
    template <class G>
    int max_right(int l, G g) const {
        return seg.max_right(l, g);
    }

    template <bool (*g)(S)>
    int min_left(int r) const {
        return seg.template min_left<g>(r);
    }
    template <class G>
    int min_left(int r, G g) const {
        return seg.min_left(r, g);
    }
};

/**
 * @brief Euler Tour + Lazy Segment Tree
 *
 * 初期配列 a[v] は頂点番号順。
 * get/set/apply(v,f) は頂点番号を指定する。
 * prod(l,r)/apply(l,r,f) は Euler Tour 上の区間。
 **/
template <class S, S (*op)(S, S), S (*e)(),
          class F, S (*mapping)(F, S),
          F (*composition)(F, F), F (*id)()>
struct euler_tour_lazy_segtree : euler_tour_detail::index {
    atcoder::lazy_segtree<S, op, e, F, mapping, composition, id> seg;

    template <class I>
    euler_tour_lazy_segtree(const vector<vector<I>>& graph, int N, int root)
        : euler_tour_detail::index(graph, root), seg(N) {
        assert(N == n);
    }

    template <class I>
    euler_tour_lazy_segtree(const vector<vector<I>>& graph, const vector<S>& a, int root)
        : euler_tour_detail::index(graph, root),
          seg(euler_tour_detail::reorder(a, order)) {}

    // 頂点操作
    void set(int v, S x) { seg.set(tin[v], x); }
    S get(int v) { return seg.get(tin[v]); }

    // Euler Tour 上の区間操作
    S prod(int l, int r) { return seg.prod(l, r); }
    S all_prod() const { return seg.all_prod(); }

    void apply(int v, F f) {
        seg.apply(tin[v], f);
    }
    void apply(int l, int r, F f) {
        seg.apply(l, r, f);
    }

    // 部分木操作
    S subtree_prod(int v) {
        return seg.prod(tin[v], tout[v]);
    }
    void subtree_apply(int v, F f) {
        seg.apply(tin[v], tout[v], f);
    }

    template <bool (*g)(S)>
    int max_right(int l) {
        return seg.template max_right<g>(l);
    }
    template <class G>
    int max_right(int l, G g) {
        return seg.max_right(l, g);
    }

    template <bool (*g)(S)>
    int min_left(int r) {
        return seg.template min_left<g>(r);
    }
    template <class G>
    int min_left(int r, G g) {
        return seg.min_left(r, g);
    }
};

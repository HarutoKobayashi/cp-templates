#pragma once

#include <graph/hld_index.hpp>

/**
 * @brief HL 分解 + atcoder::segtree
 *
 * @tparam S 値の型
 * @tparam op 結合演算 S(S, S)
 * @tparam e 単位元 S()
 *
 * @note
 * - a[v] は頂点 v の初期値。
 * - edge=false は頂点、edge=true は辺を対象にする。
 * - 辺の値は根付き木の子頂点に対応させる。
 *
 * @par 計算量
 * - 構築: O(N)
 * - 頂点更新: O(log N)
 * - パス取得: O(log^2 N)
 * - 部分木取得: O(log N)
 * - 空間: O(N)
 */
template<class S, S(*op)(S, S), S(*e)()>
struct hld_segtree {
  hld_index hld;
  atcoder::segtree<S, op, e> st, rev;

  /**
   * @brief 木と初期値から構築する。
   * @param g 木の隣接リスト
   * @param a 頂点番号順の初期値配列
   * @param root 根の頂点番号
   * @par 計算量 O(N)
   */
  template<class G>
  hld_segtree(const G& g, const vector<S>& a, int root)
      : hld(g, root),
        st(hld.reorder(a, false)),
        rev(hld.reorder(a, true)) {}

  /**
   * @brief 木と頂点数 N から構築する（全頂点の初期値は e()）。
   * @param g 木の隣接リスト
   * @param N 頂点数（正の整数、g.size() と一致させる）
   * @param root 根の頂点番号
   * @par 計算量 O(N)
   */
  template<class G>
  hld_segtree(const G& g, int N, int root)
      : hld(g, root), st(N), rev(N) {
    assert(N > 0 && N == hld.n);
  }

  /**
   * @brief 頂点 v の値を x に変更する。
   * @par 計算量 O(log N)
   */
  void set(int v, S x) {
    st.set(hld.in[v], x);
    rev.set(hld.n - 1 - hld.in[v], x);
  }

  /**
   * @brief 頂点 v の値を取得する。
   * @par 計算量 O(1)
   */
  S get(int v) {
    return st.get(hld.in[v]);
  }

  /**
   * @brief u -> v のパスの積を求める。
   * @param edge true なら辺クエリ、false なら頂点クエリ
   * @return パス上の値を u -> v の順番に結合した結果
   * @note u == v かつ edge=true なら単位元を返す。
   * @par 計算量 O(log^2 N)
   */
  S prod_path(int u, int v, bool edge) {
    return hld_detail::prod_path<S, op, e>(
        hld, st, rev, u, v, edge);
  }

  /**
   * @brief v を根とする部分木の積を求める。
   * @param edge true なら v と親を結ぶ辺を除く。
   * @note 非可換演算では HLD の DFS 順で結合される。
   * @par 計算量 O(log N)
   */
  S prod_subtree(int v, bool edge) {
    auto [l, r] = hld.subtree_range(v, edge);
    return st.prod(l, r);
  }

  /** @brief 最近共通祖先を求める。O(log N) */
  int lca(int u, int v) const {
    return hld.lca(u, v);
  }

  /** @brief 頂点間の距離（辺数）を求める。O(log N) */
  int dist(int u, int v) const {
    return hld.dist(u, v);
  }
};

/**
 * @brief HL 分解 + atcoder::lazy_segtree
 *
 * @tparam S 値の型
 * @tparam op 結合演算 S(S, S)
 * @tparam e 単位元 S()
 * @tparam F 作用の型
 * @tparam mapping 作用の適用 S(F, S)
 * @tparam composition 作用の合成 F(F, F)
 * @tparam id 恒等作用 F()
 *
 * @note
 * - a[v] は頂点 v の初期値。
 * - composition の順序は ACL と同じ。
 * - 辺の値は子頂点に対応させる。root は e() に初期化すれば良い。
 *
 * @par 計算量
 * - 構築: O(N)
 * - 頂点操作: O(log N)
 * - パス操作: O(log^2 N)
 * - 部分木操作: O(log N)
 * - 空間: O(N)
 */
template<class S, S(*op)(S, S), S(*e)(),
         class F, S(*mapping)(F, S),
         F(*composition)(F, F), F(*id)()>
struct hld_lazy_segtree {
  hld_index hld;
  using seg_type =
      atcoder::lazy_segtree<S, op, e, F,
                            mapping, composition, id>;
  seg_type st, rev;

  /**
   * @brief 木と初期値から構築する。
   * @param g 木の隣接リスト
   * @param a 頂点番号順の初期値配列
   * @param root 根の頂点番号
   * @par 計算量 O(N)
   */
  template<class G>
  hld_lazy_segtree(const G& g, const vector<S>& a, int root)
      : hld(g, root),
        st(hld.reorder(a, false)),
        rev(hld.reorder(a, true)) {}

  /**
   * @brief 木と頂点数 N から構築する（全頂点の初期値は e()）。
   * @param g 木の隣接リスト
   * @param N 頂点数（正の整数、g.size() と一致させる）
   * @param root 根の頂点番号
   * @par 計算量 O(N)
   */
  template<class G>
  hld_lazy_segtree(const G& g, int N, int root)
      : hld(g, root), st(N), rev(N) {
    assert(N > 0 && N == hld.n);
  }

  /**
   * @brief 頂点 v の値を x に変更する。
   * @par 計算量 O(log N)
   */
  void set(int v, S x) {
    st.set(hld.in[v], x);
    rev.set(hld.n - 1 - hld.in[v], x);
  }

  /**
   * @brief 頂点 v の値を取得する。
   * @par 計算量 O(log N)
   */
  S get(int v) {
    return st.get(hld.in[v]);
  }

  /**
   * @brief 頂点 v に作用 f を適用する。
   * @par 計算量 O(log N)
   */
  void apply(int v, F f) {
    st.apply(hld.in[v], f);
    rev.apply(hld.n - 1 - hld.in[v], f);
  }

  /**
   * @brief u -> v のパスの積を求める。
   * @param edge true なら辺、false なら頂点を対象にする。
   * @note 非可換演算にも対応する。
   * @par 計算量 O(log^2 N)
   */
  S prod_path(int u, int v, bool edge) {
    return hld_detail::prod_path<S, op, e>(
        hld, st, rev, u, v, edge);
  }

  /**
   * @brief v を根とする部分木の積を求める。
   * @param edge true なら v と親を結ぶ辺を除く。
   * @par 計算量 O(log N)
   */
  S prod_subtree(int v, bool edge) {
    auto [l, r] = hld.subtree_range(v, edge);
    return st.prod(l, r);
  }

  /**
   * @brief u-v パス上の各頂点または辺に f を適用する。
   * @param edge true なら辺、false なら頂点を対象にする。
   * @par 計算量 O(log^2 N)
   */
  void apply_path(int u, int v, F f, bool edge) {
    hld.for_each_path(u, v, edge, [&](int l, int r) {
      st.apply(l, r, f);
      rev.apply(hld.n - r, hld.n - l, f);
    });
  }

  /**
   * @brief v を根とする部分木に f を適用する。
   * @param edge true なら v と親を結ぶ辺を除く。
   * @par 計算量 O(log N)
   */
  void apply_subtree(int v, F f, bool edge) {
    auto [l, r] = hld.subtree_range(v, edge);
    st.apply(l, r, f);
    rev.apply(hld.n - r, hld.n - l, f);
  }

  /** @brief 最近共通祖先を求める。O(log N) */
  int lca(int u, int v) const {
    return hld.lca(u, v);
  }

  /** @brief 頂点間の距離（辺数）を求める。O(log N) */
  int dist(int u, int v) const {
    return hld.dist(u, v);
  }
};

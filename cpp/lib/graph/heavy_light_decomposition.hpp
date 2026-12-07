#pragma once

#include <base.hpp>

template <typename G>
struct HeavyLightDecomposition {
 private:
  void dfs_sz(int v) {
    size[v] = 1;
    int heavy = -1;

    for (int i = 0; i < (int)g[v].size(); ++i) {
      int to = (int)g[v][i];
      if (to == par[v]) continue;
      par[to] = v;
      depth[to] = depth[v] + 1;

      dfs_sz(to);
      size[v] += size[to];

      if (heavy == -1 ||
          size[to] > size[(int)g[v][heavy]]) {
        heavy = i;
      }
    }

    if (heavy != -1) {
      swap(g[v][0], g[v][heavy]);
    }
  }

  void dfs_hld(int v) {
    down[v] = id++;

    for (int i = 0; i < (int)g[v].size(); ++i) {
      int to = (int)g[v][i];
      if (to == par[v]) continue;

      nxt[to] = (i == 0 ? nxt[v] : to);
      dfs_hld(to);
    }

    up[v] = id;
  }

  vector<pair<int, int>> ascend(int u, int v) const {
    vector<pair<int, int>> res;

    while (nxt[u] != nxt[v]) {
      res.emplace_back(down[u], down[nxt[u]]);
      u = par[nxt[u]];
    }

    if (u != v) {
      res.emplace_back(down[u], down[v] + 1);
    }

    return res;
  }

  vector<pair<int, int>> descend(int u, int v) const {
    vector<pair<int, int>> res;

    while (nxt[u] != nxt[v]) {
      res.emplace_back(down[nxt[v]], down[v]);
      v = par[nxt[v]];
    }

    if (u != v) {
      res.emplace_back(down[u] + 1, down[v]);
    }

    reverse(res.begin(), res.end());
    return res;
  }

 public:
  G& g;
  int root, id;
  vector<int> size, depth, down, up, nxt, par;

  explicit HeavyLightDecomposition(G& graph, int _root = 0)
      : g(graph),
        root(_root),
        id(0),
        size(g.size(), 0),
        depth(g.size(), 0),
        down(g.size(), -1),
        up(g.size(), -1),
        nxt(g.size(), root),
        par(g.size(), root) {
    dfs_sz(root);
    dfs_hld(root);
  }

  pair<int, int> idx(int v) const {
    return {down[v], up[v]};
  }

  template <typename F>
  void path_query(int u, int v, bool vertex,
                  const F& f) const {
    int w = lca(u, v);

    for (auto [a, b] : ascend(u, w)) {
      f(min(a + 1, b), max(a + 1, b));
    }

    if (vertex) {
      f(down[w], down[w] + 1);
    }

    for (auto [a, b] : descend(w, v)) {
      f(a, b + 1);
    }
  }

  template <typename F>
  void path_noncommutative_query(
      int u, int v, bool vertex, const F& f) const {
    int w = lca(u, v);

    for (auto [a, b] : ascend(u, w)) {
      f(a + 1, b);
    }

    if (vertex) {
      f(down[w], down[w] + 1);
    }

    for (auto [a, b] : descend(w, v)) {
      f(a, b + 1);
    }
  }

  template <typename F>
  void subtree_query(int v, bool vertex,
                     const F& f) const {
    f(down[v] + int(!vertex), up[v]);
  }

  int lca(int a, int b) const {
    while (nxt[a] != nxt[b]) {
      if (depth[nxt[a]] < depth[nxt[b]]) {
        swap(a, b);
      }
      a = par[nxt[a]];
    }

    return depth[a] < depth[b] ? a : b;
  }

  int dist(int a, int b) const {
    return depth[a] + depth[b] - 2 * depth[lca(a, b)];
  }
};

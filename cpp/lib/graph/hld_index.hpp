#pragma once

#include <base.hpp>

struct hld_index {
  int n, timer = 0;
  vector<int> parent, depth, sz, heavy, head, in, out;
  template<class G>
  hld_index(const G& g, int root)
      : n(static_cast<int>(g.size())), parent(n, -1), depth(n), sz(n),
        heavy(n, -1), head(n), in(n), out(n) {
    assert(0 <= root && root < n);
    dfs_size(g, root, -1);
    dfs_hld(g, root, root);
  }

 private:
  template<class G>
  void dfs_size(const G& g, int v, int p) {
    parent[v] = p;
    sz[v] = 1;
    for (const auto& to : g[v]) {
      const int u = static_cast<int>(to);
      if (u == p) continue;
      depth[u] = depth[v] + 1;
      dfs_size(g, u, v);
      sz[v] += sz[u];
      if (heavy[v] == -1 || sz[u] > sz[heavy[v]])
        heavy[v] = u;
    }
  }

  template<class G>
  void dfs_hld(const G& g, int v, int h) {
    head[v] = h;
    in[v] = timer++;
    if (heavy[v] != -1) dfs_hld(g, heavy[v], h);
    for (const auto& to : g[v]) {
      const int u = static_cast<int>(to);
      if (u != parent[v] && u != heavy[v])
        dfs_hld(g, u, u);
    }
    out[v] = timer;
  }

 public:
  template<class S>
  vector<S> reorder(const vector<S>& a,
                    bool reverse) const {
    assert((int)a.size() == n);
    vector<S> b = a;
    for (int v = 0; v < n; ++v)
      b[reverse ? n - 1 - in[v] : in[v]] = a[v];
    return b;
  }

  template<class Func>
  void for_each_path(int u, int v, bool edge, Func f) const {
    while (head[u] != head[v]) {
      if (depth[head[u]] < depth[head[v]]) swap(u, v);
      f(in[head[u]], in[u] + 1);
      u = parent[head[u]];
    }
    if (depth[u] > depth[v]) swap(u, v);
    int l = in[u] + int(edge), r = in[v] + 1;
    if (l < r) f(l, r);
  }

  pair<int, int> subtree_range(int v,
                                bool edge) const {
    return {in[v] + int(edge), out[v]};
  }

  int lca(int u, int v) const {
    while (head[u] != head[v]) {
      if (depth[head[u]] < depth[head[v]]) swap(u, v);
      u = parent[head[u]];
    }
    return depth[u] < depth[v] ? u : v;
  }

  int dist(int u, int v) const {
    return depth[u] + depth[v] - 2 * depth[lca(u, v)];
  }
};

namespace hld_detail {
template<class S, S(*op)(S, S), S(*e)(), class Seg>
S prod_path(const hld_index& h, Seg& st, Seg& rev,
            int u, int v, bool edge) {
  S left = e(), right = e();

  while (h.head[u] != h.head[v]) {
    if (h.depth[h.head[u]] >= h.depth[h.head[v]]) {
      int l = h.in[h.head[u]], r = h.in[u] + 1;
      left = op(left, rev.prod(h.n - r, h.n - l));
      u = h.parent[h.head[u]];
    } else {
      int l = h.in[h.head[v]], r = h.in[v] + 1;
      right = op(st.prod(l, r), right);
      v = h.parent[h.head[v]];
    }
  }

  if (h.depth[u] >= h.depth[v]) {
    int l = h.in[v] + int(edge), r = h.in[u] + 1;
    if (l < r)
      left = op(left, rev.prod(h.n - r, h.n - l));
  } else {
    int l = h.in[u] + int(edge), r = h.in[v] + 1;
    if (l < r)
      right = op(st.prod(l, r), right);
  }

  return op(left, right);
}

}  // namespace hld_detail

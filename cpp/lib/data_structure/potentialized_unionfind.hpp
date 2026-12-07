#pragma once

#include <base.hpp>

/** @brief potential付き union-find.
 * Args:
 * op: ポテンシャルを合成する関数。e.g., op(a,b) = a + b
 * inv: ポテンシャルの向きを反転する関数。e.g., inv(a) = -a
 * id: 単位元。e.g., id = 0;
 * **/
template <typename T> class potentialized_unionfind {
    // Copyright (c) 2024 0214sh7
    // https://github.com/0214sh7/library/
  private:
    std::vector<int> par, rank, size_;
    std::vector<T> pot;

    std::function<T(T, T)> op_;
    std::function<T(T)> inv_;
    T id_;

  public:
    void init(int N, std::function<T(T, T)> op, std::function<T(T)> inv, T id) {
        op_ = op;
        inv_ = inv;
        id_ = id;
        par.assign(N, 0);
        rank.assign(N, 0);
        size_.assign(N, 1);
        pot.assign(N, id);
        for (int i = 0; i < N; i++) {
            par[i] = i;
        }
    }

    potentialized_unionfind(int N, std::function<T(T, T)> op,
                            std::function<T(T)> inv, T id) {
        init(N, op, inv, id);
    }

    int leader(int k) {
        if (par[k] == k) {
            return k;
        }
        int r = leader(par[k]);
        pot[k] = op_(pot[par[k]], pot[k]);
        par[k] = r;
        return par[k];
    }

    bool same(int p, int q) { return leader(p) == leader(q); }

    int size(int k) { return size_[leader(k)]; }

    /** @brief pot(Q) - pot(P) = d
     * とできる（か、既になっている）のであれば merge し、true を返す
     **/
    bool merge(int p, int q, T d) {
        // pot(Q)-pot(P)=dを満たす
        d = op_(potential(p), d);
        d = op_(d, inv_(potential(q)));
        p = leader(p);
        q = leader(q);
        if (p == q) {
            T X = diff(p, q);
            return (d == X);
        }
        if (rank[p] < rank[q]) {
            std::swap(p, q);
            d = inv_(d);
        }
        par[q] = p;
        if (rank[p] == rank[q])
            rank[p]++;
        size_[p] += size_[q];
        size_[q] = 0;
        pot[q] = d;
        return true;
    }

    T potential(int k) {
        leader(k);
        return pot[k];
    }

    T diff(int p, int q) { return op_(inv_(potential(p)), potential(q)); }
};

#pragma once

#include <base.hpp>

// Copyright (c) 2024 0214sh7
// https://github.com/0214sh7/library/

/**
 * @brief ポテンシャル付き Union-Find（重み付き Union-Find）。
 * @tparam T ポテンシャルの型。
 * @tparam op 二項演算（例: op(a, b) = a + b）。
 * @tparam inv 逆元を返す関数（例: inv(a) = -a）。
 * @tparam e 単位元を返す関数（例: e() = 0）。
 * @note (T, op, inv, e) は群をなす必要がある。
 * @note op の可換性は必要ない。
 */
template <class T, auto op, auto inv, auto e>
class potentialized_unionfind {
  private:
    std::vector<int> par, rank, size_;
    std::vector<T> pot;

  public:
    /**
     * @brief N 頂点の Union-Find に初期化する。
     * @param N 頂点数。
     * @note 計算量: O(N)
     */
    void init(int N) {
        par.resize(N);
        std::iota(par.begin(), par.end(), 0);
        rank.assign(N, 0);
        size_.assign(N, 1);
        pot.assign(N, e());
    }

    /**
     * @brief N 頂点の Union-Find を構築する。
     * @param N 頂点数。
     * @note 計算量: O(N)
     */
    explicit potentialized_unionfind(int N) {
        init(N);
    }

    /**
     * @brief 頂点 k が属する連結成分の代表元を返す。
     * @param k 頂点番号。
     */
    int leader(int k) {
        if (par[k] == k) {
            return k;
        }
        int r = leader(par[k]);
        pot[k] = op(pot[par[k]], pot[k]);
        par[k] = r;
        return par[k];
    }

    /**
     * @brief 頂点 p, q が同じ連結成分に属するか判定する。
     */
    bool same(int p, int q) {
        return leader(p) == leader(q);
    }

    /**
     * @brief 頂点 k が属する連結成分の頂点数を返す。
     */
    int size(int k) {
        return size_[leader(k)];
    }

    /**
     * @brief diff(p, q) = d となるように連結成分を併合する。
     * @param p 基準となる頂点。
     * @param q 相対ポテンシャルを指定する頂点。
     * @param d p から q への相対ポテンシャル。
     * @return 矛盾なく制約を満たせる場合は true、そうでなければ false。
     * @note 既に同じ連結成分に属する場合は、制約の整合性のみを判定する。
     */
    bool merge(int p, int q, T d) {
        d = op(potential(p), d);
        d = op(d, inv(potential(q)));
        p = leader(p);
        q = leader(q);

        if (p == q) {
            return d == e();
        }
        if (rank[p] < rank[q]) {
            std::swap(p, q);
            d = inv(d);
        }

        par[q] = p;
        if (rank[p] == rank[q]) {
            rank[p]++;
        }
        size_[p] += size_[q];
        size_[q] = 0;
        pot[q] = d;
        return true;
    }

    /**
     * @brief 代表元から頂点 k への相対ポテンシャルを返す。
     * @param k 頂点番号。
     * @note 代表元のポテンシャルは e() である。
     */
    T potential(int k) {
        leader(k);
        return pot[k];
    }

    /**
     * @brief 頂点 p から頂点 q への相対ポテンシャルを返す。
     * @return op(inv(potential(p)), potential(q))
     * @pre same(p, q) == true
     */
    T diff(int p, int q) {
        return op(inv(potential(p)), potential(q));
    }
};

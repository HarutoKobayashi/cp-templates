#pragma once

#include <base.hpp>

/**
 * @brief カルテシアンツリー
 * @tparam T 値の型
 * @tparam Compare 優先順位を定める比較関数（デフォルトは less<T>）
 *
 * @param a 元の配列
 *
 * Members:
 * par[i] : 頂点 i の親
 * l[i]   : 頂点 i の左の子
 * r[i]   : 頂点 i の右の子
 * root   : 根の頂点番号
 *
 * 存在しない頂点番号は -1 とする。
 * 空配列の場合、root = -1 となる。
 * 同値の場合は添字の小さい頂点を優先する。
 *
 * @note 頂点番号は元の配列の添字に対応する。
 */
template <class T, class Compare = less<T>> struct CartesianTree {
    int n, root;
    vector<int> par, l, r;

    CartesianTree(const vector<T> &a)
        : n(a.size()), root(-1), par(n, -1), l(n, -1), r(n, -1) {

        Compare cmp;
        vector<int> st;

        for (int i = 0; i < n; i++) {
            int last = -1;

            while (!st.empty() && cmp(a[i], a[st.back()])) {
                last = st.back();
                st.pop_back();
            }

            if (!st.empty()) {
                par[i] = st.back();
                r[st.back()] = i;
            }

            if (last != -1) {
                par[last] = i;
                l[i] = last;
            }

            st.push_back(i);
        }

        if (!st.empty())
            root = st.front();
    }
};

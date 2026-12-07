#pragma once

#include <base.hpp>

template <class T, T (*op)(T, T)> struct SparseTable {
    int n;
    vector<int> lg;
    vector<vector<T>> st;

    SparseTable(const vector<T> &a) : n(a.size()) {
        lg.resize(n + 1);
        for (int i = 2; i <= n; ++i) {
            lg[i] = lg[i >> 1] + 1;
        }

        int K = lg[n] + 1;
        st.resize(K);
        st[0] = a;

        for (int k = 1; k < K; ++k) {
            st[k].resize(n - (1 << k) + 1);
            for (int i = 0; i + (1 << k) <= n; ++i) {
                st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    T query(int l, int r) const {
        int k = lg[r - l];
        return op(st[k][l], st[k][r - (1 << k)]);
    }
};

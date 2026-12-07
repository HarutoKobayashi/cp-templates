#pragma once

#include <base.hpp>

template <class T> struct CoordinateCompression {
    vector<T> xs;

    CoordinateCompression() {}

    CoordinateCompression(const vector<T> &a) {
        xs = a;
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
    }

    int encode(const T &x) const {
        return lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }

    T decode(int i) const { return xs[i]; }

    vector<int> encode(const vector<T> &a) const {
        vector<int> res(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            res[i] = encode(a[i]);
        }
        return res;
    }

    vector<T> decode(const vector<int> &a) const {
        vector<T> res(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            res[i] = decode(a[i]);
        }
        return res;
    }

    int size() const { return xs.size(); }
};

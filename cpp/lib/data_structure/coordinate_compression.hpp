#pragma once

#include <base.hpp>

/**
 * @brief 座標圧縮を行うクラス。
 * @tparam T 圧縮対象の要素の型。
 *
 * @details
 * 与えられた要素を昇順に並べ、重複を除いたうえで、
 * 各要素を 0-indexed の整数に対応させる。
 *
 * @code
 * vector<ll> a = {30, 10, 50, 10, 30};
 * CoordinateCompression<ll> cc(a);
 *
 * cc.encode(30);  // 1
 * cc.decode(2);   // 50
 * cc.encode(a);   // {1, 0, 2, 0, 1}
 * cc.encode(20);  // 1 (30 に切り上げてから圧縮)
 * cc.size();      // 3
 * @endcode
 */
template <class T> struct CoordinateCompression {
    vector<T> xs;
    CoordinateCompression() {}

    /**
     * @brief 与えられた要素を用いて座標圧縮を構築する。
     * @param a 圧縮対象の要素の列。
     * @note 計算量: O(N log N)（N = a.size()）
     */
    CoordinateCompression(const vector<T> &a) {
        xs = a;
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
    }

    /**
     * @brief 要素を圧縮後の座標に変換する。
     * @param x 変換する要素。
     * @return x 未満の相異なる登録済み要素の個数。
     * @note x が登録されていない場合は切り上げて圧縮する。
     * @note 計算量: O(log N)
     */
    int encode(const T &x) const {
        return lower_bound(xs.begin(), xs.end(), x) - xs.begin();
    }

    /**
     * @brief 圧縮後の座標を元の要素に変換する。
     * @param i 圧縮後の座標（0-indexed）。
     * @return 座標 i に対応する元の要素。
     * @pre 0 <= i < size()
     * @note 計算量: O(1)
     */
    T decode(int i) const { return xs[i]; }

    /**
     * @brief 要素の列を圧縮後の座標の列に変換する。
     * @param a 変換する要素の列。
     * @return 各要素を encode() で変換した列。
     * @note 計算量: O(M log N)（M = a.size()）
     */
    vector<int> encode(const vector<T> &a) const {
        vector<int> res(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            res[i] = encode(a[i]);
        }
        return res;
    }

    /**
     * @brief 圧縮後の座標の列を元の要素の列に変換する。
     * @param a 圧縮後の座標の列。
     * @return 各座標を decode() で変換した列。
     * @pre a のすべての要素 i について 0 <= i < size()
     * @note 計算量: O(M)（M = a.size()）
     */
    vector<T> decode(const vector<int> &a) const {
        vector<T> res(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            res[i] = decode(a[i]);
        }
        return res;
    }

    /**
     * @brief 登録されている相異なる要素の個数を取得する。
     * @return 圧縮後の座標の総数。
     * @note 計算量: O(1)
     */
    int size() const { return xs.size(); }
};

#pragma once

#include <base.hpp>

/**
 * @brief 矩形加算・矩形和取得（静的・オフライン）
 *
 * @tparam T 加算値および総和の型（ll, mint など）
 * @tparam Coord 座標の型（デフォルト：long long）
 *
 * @note 矩形は半開区間 [l, r) x [u, d) で指定する。
 * @note 負の座標も使用可能。事前の座標圧縮は不要。
 * @note 矩形加算とクエリの登録順序は結果に影響しない。
 *
 * @par 使用例
 * @code{.cpp}
 * StaticRectangleFillRectangleSum<ll> rs;
 * rs.reserve(2, 3); // 省略可能
 *
 * rs.add_rectangle(0, 4, 0, 3, 2);
 * rs.add_rectangle(2, 5, 1, 4, 3);
 *
 * int id0 = rs.add_query(0, 5, 0, 4);
 * int id1 = rs.add_query(0, 2, 0, 3);
 * int id2 = rs.add_query(2, 4, 1, 3);
 *
 * auto ans = rs.solve();
 *
 * cout << ans[id0] << endl; // 51
 * cout << ans[id1] << endl; // 12
 * cout << ans[id2] << endl; // 20
 * @endcode
 */
template <class T, class Coord = long long>
class StaticRectangleFillRectangleSum {
  private:
    struct Point {
        Coord x, y;
        T w;
    };

    struct PrefixQuery {
        Coord x, y;
        int id;
        int sign;
    };

    struct Query {
        Coord l, r, u, d;
    };

    vector<Point> points;
    vector<Query> queries;

    void add_point(Coord x, Coord y, const T &w) {
        points.push_back({x, y, w});
    }

  public:
    /**
     * @brief 空のデータ構造を構築する。
     * @par 計算量 O(1)
     */
    StaticRectangleFillRectangleSum() = default;

    /**
     * @brief 矩形加算およびクエリの格納領域を事前に確保する。
     * @param n 矩形加算の予定個数
     * @param q クエリの予定個数
     * @note 呼び出しは任意。登録可能な個数を制限するものではない。
     */
    void reserve(int n, int q) {
        points.reserve(4 * n);
        queries.reserve(q);
    }

    /**
     * @brief 矩形 [l, r) x [u, d) の各要素に w を加算する。
     * @param l x 座標の下限（含む）
     * @param r x 座標の上限（含まない）
     * @param u y 座標の下限（含む）
     * @param d y 座標の上限（含まない）
     * @param w 加算する値
     * @pre l <= r, u <= d
     * @par 計算量 償却 O(1)
     */
    void add_rectangle(Coord l, Coord r, Coord u, Coord d, const T &w) {
        add_point(l, u, w);
        add_point(r, u, -w);
        add_point(l, d, -w);
        add_point(r, d, w);
    }

    /**
     * @brief 矩形 [l, r) x [u, d) 内の総和を求めるクエリを登録する。
     * @param l x 座標の下限（含む）
     * @param r x 座標の上限（含まない）
     * @param u y 座標の下限（含む）
     * @param d y 座標の上限（含まない）
     * @return クエリの ID（0-indexed）
     * @pre l <= r, u <= d
     * @par 計算量 償却 O(1)
     */
    int add_query(Coord l, Coord r, Coord u, Coord d) {
        int id = (int)queries.size();
        queries.push_back({l, r, u, d});
        return id;
    }

    /**
     * @brief 登録されたすべてのクエリに一括で回答する。
     * @return 各クエリの回答を登録順に格納した vector
     * @note 戻り値の添字は add_query() の戻り値に対応する。
     * @note 内部状態を変更しないため、複数回呼び出し可能。
     * @par 計算量 O((N + Q) log(N + Q))
     */
    vector<T> solve() const {
        int Q = (int)queries.size();

        vector<PrefixQuery> pq;
        pq.reserve(4 * Q);

        for (int i = 0; i < Q; ++i) {
            auto [l, r, u, d] = queries[i];

            pq.push_back({r, d, i, +1});
            pq.push_back({l, d, i, -1});
            pq.push_back({r, u, i, -1});
            pq.push_back({l, u, i, +1});
        }

        vector<Point> ps = points;

        sort(ps.begin(), ps.end(),
             [](const Point &a, const Point &b) { return a.x < b.x; });

        sort(pq.begin(), pq.end(),
             [](const PrefixQuery &a, const PrefixQuery &b) {
                 return a.x < b.x;
             });

        vector<Coord> ys;
        ys.reserve(ps.size());

        for (const auto &p : ps) {
            ys.push_back(p.y);
        }

        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        int M = (int)ys.size();

        atcoder::fenwick_tree<T> fw00(M);
        atcoder::fenwick_tree<T> fw10(M);
        atcoder::fenwick_tree<T> fw01(M);
        atcoder::fenwick_tree<T> fw11(M);

        vector<T> ans(Q);

        int pi = 0;

        for (const auto &q : pq) {
            while (pi < (int)ps.size() && ps[pi].x < q.x) {
                const auto &p = ps[pi];

                int yid = lower_bound(ys.begin(), ys.end(), p.y) - ys.begin();

                T a = T(p.x);
                T b = T(p.y);
                T c = p.w;

                fw00.add(yid, c);
                fw10.add(yid, c * a);
                fw01.add(yid, c * b);
                fw11.add(yid, c * a * b);

                ++pi;
            }

            int yr = lower_bound(ys.begin(), ys.end(), q.y) - ys.begin();

            T s00 = fw00.sum(0, yr);
            T s10 = fw10.sum(0, yr);
            T s01 = fw01.sum(0, yr);
            T s11 = fw11.sum(0, yr);

            T X = T(q.x);
            T Y = T(q.y);

            T val = s00 * X * Y - s10 * Y - s01 * X + s11;

            if (q.sign == +1) {
                ans[q.id] += val;
            } else {
                ans[q.id] -= val;
            }
        }

        return ans;
    }
};

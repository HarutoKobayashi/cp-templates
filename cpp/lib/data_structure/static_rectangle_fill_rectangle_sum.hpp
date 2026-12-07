#pragma once

#include <base.hpp>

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
    StaticRectangleFillRectangleSum() = default;

    void reserve(int n, int q) {
        points.reserve(4 * n);
        queries.reserve(q);
    }

    // [l, r) x [u, d) に w を加算
    // l <= r, u <= d
    void add_rectangle(Coord l, Coord r, Coord u, Coord d, const T &w) {
        add_point(l, u, w);
        add_point(r, u, -w);
        add_point(l, d, -w);
        add_point(r, d, w);
    }

    // [l, r) x [u, d) の和を求めるクエリを追加
    int add_query(Coord l, Coord r, Coord u, Coord d) {
        int id = (int)queries.size();
        queries.push_back({l, r, u, d});
        return id;
    }

    vector<T> solve() const {
        int Q = (int)queries.size();

        vector<PrefixQuery> pq;
        pq.reserve(4 * Q);

        for (int i = 0; i < Q; ++i) {
            auto [l, r, u, d] = queries[i];

            // F(r,d) - F(l,d) - F(r,u) + F(l,u)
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

        atcoder::fenwick_tree<T> fw00(M); // c
        atcoder::fenwick_tree<T> fw10(M); // c*a
        atcoder::fenwick_tree<T> fw01(M); // c*b
        atcoder::fenwick_tree<T> fw11(M); // c*a*b

        vector<T> ans(Q);

        int pi = 0;

        for (const auto &q : pq) {
            // a < q.x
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

            // b < q.y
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

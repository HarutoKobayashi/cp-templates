#pragma once

#include <utility.hpp>

vector<vector<ll>> warshall_floyd(ll N,
                                  const vector<vector<array<ll, 2>>> &graph) {
    vector<vector<ll>> dist(N, vector<ll>(N, inf));

    for (int i : range(N))
        dist[i][i] = 0;
    for (int u : range(N))
        for (auto [v, cost] : graph[u])
            if (cost < dist[u][v])
                dist[u][v] = cost;

    for (int k : range(N))
        for (int i : range(N)) {
            auto dik = dist[i][k];
            if (dik == inf)
                continue;
            for (int j : range(N)) {
                if (dist[k][j] < inf) {
                    auto nd = dik + dist[k][j];
                    if (nd < dist[i][j])
                        dist[i][j] = nd;
                }
            }
        }
    return dist;
}

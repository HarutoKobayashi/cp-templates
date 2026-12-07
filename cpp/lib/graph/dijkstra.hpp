#pragma once

#include <data_structure/heapq.hpp>

// dijkstra
vector<ll> dijkstra(ll start, const vector<vector<array<ll, 2>>> &graph) {
    vector<ll> dist(graph.size(), inf);
    dist[start] = 0;
    vector<bool> finished(graph.size(), false);

    vector<array<ll, 2>> q;
    heappush(q, {0, start});
    while (not q.empty()) {
        auto [_, cur] = heappop(q);
        if (finished[cur]) {
            continue;
        }

        finished[cur] = true;
        for (auto [nex, cost] : graph[cur]) {
            if (dist[cur] + cost < dist[nex]) {
                dist[nex] = dist[cur] + cost;
                heappush(q, {dist[nex], nex});
            }
        }
    }

    return dist;
}

#pragma once

#include <base.hpp>

template <class T, class U>
pair<vector<int>, vector<vector<int>>>
scc_id_and_dag(const vector<vector<T>> &graph, const vector<vector<U>> &sccs) {
    int n = graph.size();
    int k = sccs.size();

    // 頂点 -> SCC id
    vector<int> comp_id(n, -1);

    for (int cid = 0; cid < k; cid++) {
        for (int v : sccs[cid]) {
            if (!(0 <= v && v < n)) {
                throw invalid_argument("vertex in sccs is out of range");
            }
            if (comp_id[v] != -1) {
                throw invalid_argument("vertex appears in multiple SCCs");
            }

            comp_id[v] = cid;
        }
    }

    for (int v = 0; v < n; v++) {
        if (comp_id[v] == -1) {
            throw invalid_argument("some vertices are missing from sccs");
        }
    }

    // SCC を縮約した DAG
    vector<set<int>> dag_set(k);

    for (int v = 0; v < n; v++) {
        int cv = comp_id[v];

        for (int to : graph[v]) {
            int cu = comp_id[to];

            if (cv != cu) {
                dag_set[cv].insert(cu);
            }
        }
    }

    vector<vector<int>> dag(k);

    for (int i = 0; i < k; i++) {
        dag[i] = vector<int>(all(dag_set[i]));
    }

    return {comp_id, dag};
}

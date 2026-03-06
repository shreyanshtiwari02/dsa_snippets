#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

template <class T>
vector<T> dijkstra(int src, const vector<vector<pair<int, T>>>& g) {
    const T INF = numeric_limits<T>::max() / 4;
    vector<T> dist((int)g.size(), INF);
    priority_queue<pair<T, int>, vector<pair<T, int>>, greater<pair<T, int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du != dist[u]) continue;

        for (auto [v, w] : g[u]) {
            if (dist[v] > du + w) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

#include <bits/stdc++.h>
using namespace std;

using Graph = vector<vector<pair<int, long long>>>;
const long long MAX_TIME = numeric_limits<long long>::max();

vector<long long> dijkstra(const Graph& graph, int source) {
    // -1 表示当前还没有找到到达该城堡的路线。
    vector<long long> dist(graph.size(), -1);
    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> que;
    dist[source] = 0;
    que.push({0, source});

    while (!que.empty()) {
        auto [time, u] = que.top();
        que.pop();
        if (time != dist[u]) continue;

        for (auto [v, weight] : graph[u]) {
            if (weight > MAX_TIME - time) continue;
            long long nextTime = time + weight;
            if (dist[v] == -1 || nextTime < dist[v]) {
                dist[v] = nextTime;
                que.push({nextTime, v});
            }
        }
    }
    return dist;
}

int main() {
    int n, s, t, m;
    cin >> n >> s >> t >> m;
    Graph graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        graph[a].push_back({b, c});
        graph[b].push_back({a, c});
    }

    // 道路是双向的，从 t 出发算出的距离就是各城堡到 t 的距离。
    auto fromStart = dijkstra(graph, s);
    auto toTarget = dijkstra(graph, t);

    // pair 先比较总时间，时间相同再比较施法地点的编号。
    pair<long long, int> best = {MAX_TIME, n + 1};
    for (int u = 1; u <= n; ++u) {
        if (fromStart[u] == -1) continue;
        for (const auto& road : graph[u]) {
            int v = road.first;
            if (toTarget[v] == -1 || toTarget[v] > MAX_TIME - fromStart[u]) continue;
            // 在 u 施法，免费通过 u -> v，只支付两端的用时。
            best = min(best, {fromStart[u] + toTarget[v], u});
        }
    }
    cout << best.first << ' ' << best.second << '\n';
    return 0;
}

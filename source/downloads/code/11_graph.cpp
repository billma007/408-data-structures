#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <vector>
const int MaxVertexNum = 100;
const long long INF = (1LL << 60);
struct MGraph {
    char Vex[MaxVertexNum]{};
    long long Edge[MaxVertexNum][MaxVertexNum];
    int vexnum, arcnum;
};
MGraph MakeGraph(int n) {
    assert(n >= 0 && n <= MaxVertexNum);
    MGraph G{};
    G.vexnum = n; G.arcnum = 0;
    // 按存储课件：无边为 INF，包括无自环的对角线。
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) G.Edge[i][j] = INF;
    return G;
}
void AddEdge(MGraph &G, int u, int v, int w = 1, bool directed = false) {
    assert(u >= 0 && u < G.vexnum && v >= 0 && v < G.vexnum && u != v);
    if (G.Edge[u][v] == INF) ++G.arcnum;
    G.Edge[u][v] = w;
    if (!directed) G.Edge[v][u] = w;
}
int FirstNeighbor(const MGraph &G, int v) {
    for (int w = 0; w < G.vexnum; ++w) if (G.Edge[v][w] != INF) return w;
    return -1;
}
int NextNeighbor(const MGraph &G, int v, int w) {
    for (++w; w < G.vexnum; ++w) if (G.Edge[v][w] != INF) return w;
    return -1;
}
bool visited[MaxVertexNum];
std::vector<int> order;
void visit(int v) { order.push_back(v); }
void BFS(const MGraph &G, int v) {
    std::queue<int> Q;
    visit(v); visited[v] = true; Q.push(v);
    while (!Q.empty()) {
        v = Q.front(); Q.pop();
        for (int w = FirstNeighbor(G, v); w >= 0; w = NextNeighbor(G, v, w)) {
            if (!visited[w]) { visit(w); visited[w] = true; Q.push(w); }
        }
    }
}
std::vector<int> BFSTraverse(const MGraph &G) {
    order.clear(); std::fill(visited, visited + G.vexnum, false);
    for (int i = 0; i < G.vexnum; ++i) if (!visited[i]) BFS(G, i);
    return order;
}
void DFS(const MGraph &G, int v) {
    visit(v); visited[v] = true;
    for (int w = FirstNeighbor(G, v); w >= 0; w = NextNeighbor(G, v, w))
        if (!visited[w]) DFS(G, w);
}
std::vector<int> DFSTraverse(const MGraph &G) {
    order.clear(); std::fill(visited, visited + G.vexnum, false);
    for (int v = 0; v < G.vexnum; ++v) if (!visited[v]) DFS(G, v);
    return order;
}
struct ArcNode { int adjvex; ArcNode *next; long long weight; };
struct VNode { char data; ArcNode *first; };
struct ALGraph { VNode vertices[MaxVertexNum]{}; int vexnum = 0, arcnum = 0; };
ALGraph ToAdjList(const MGraph &G) {
    ALGraph A; A.vexnum = G.vexnum; A.arcnum = G.arcnum;
    // 倒序头插，得到按邻接顶点编号递增的链。
    for (int v = 0; v < G.vexnum; ++v)
        for (int w = G.vexnum - 1; w >= 0; --w)
            if (G.Edge[v][w] != INF)
                A.vertices[v].first = new ArcNode{w, A.vertices[v].first, G.Edge[v][w]};
    return A;
}
std::vector<int> BFSTraverse(const ALGraph &G) {
    std::vector<int> ans; bool seen[MaxVertexNum]{};
    std::queue<int> Q;
    for (int s = 0; s < G.vexnum; ++s) {
        if (seen[s]) continue;
        seen[s] = true; ans.push_back(s); Q.push(s);
        while (!Q.empty()) {
            int v = Q.front(); Q.pop();
            for (ArcNode *p = G.vertices[v].first; p; p = p->next) {
                int w = p->adjvex;
                if (!seen[w]) { seen[w] = true; ans.push_back(w); Q.push(w); }
            }
        }
    }
    return ans;
}
std::vector<int> DFSTraverse(const ALGraph &G) {
    std::vector<int> ans; bool seen[MaxVertexNum]{};
    std::function<void(int)> dfs = [&](int v) {
        seen[v] = true; ans.push_back(v);
        for (auto p = G.vertices[v].first; p; p = p->next)
            if (!seen[p->adjvex]) dfs(p->adjvex);
    };
    for (int s = 0; s < G.vexnum; ++s) if (!seen[s]) dfs(s);
    return ans;
}
void Destroy(ALGraph &G) {
    for (int v = 0; v < G.vexnum; ++v) {
        auto &p = G.vertices[v].first;
        while (p) { auto q = p; p = p->next; delete q; }
    }
}
struct EdgeInfo { int u, v; long long weight; };
struct MSTResult { bool connected; long long total; std::vector<EdgeInfo> edges; };
MSTResult Prim(const MGraph &G, int s = 0) {
    if (G.vexnum == 0) return {true, 0, {}};
    assert(s >= 0 && s < G.vexnum);
    bool isJoin[MaxVertexNum]{};
    long long lowCost[MaxVertexNum]; int parent[MaxVertexNum];
    for (int v = 0; v < G.vexnum; ++v) { lowCost[v] = G.Edge[s][v]; parent[v] = s; }
    isJoin[s] = true;
    MSTResult ans{true, 0, {}};
    for (int i = 1; i < G.vexnum; ++i) {
        int u = -1;
        for (int v = 0; v < G.vexnum; ++v)
            if (!isJoin[v] && (u == -1 || lowCost[v] < lowCost[u])) u = v;
        if (u == -1 || lowCost[u] == INF) { ans.connected = false; return ans; }
        isJoin[u] = true;
        ans.edges.push_back({parent[u], u, lowCost[u]}); ans.total += lowCost[u];
        for (int v = 0; v < G.vexnum; ++v)
            if (!isJoin[v] && G.Edge[u][v] < lowCost[v]) {
                lowCost[v] = G.Edge[u][v]; parent[v] = u;
            }
    }
    return ans;
}
int Find(int S[], int x) {
    int root = x;
    while (S[root] >= 0) root = S[root];
    while (x != root) { int t = S[x]; S[x] = root; x = t; }
    return root;
}
MSTResult Kruskal(const MGraph &G) {
    std::vector<EdgeInfo> E;
    for (int u = 0; u < G.vexnum; ++u)
        for (int v = u + 1; v < G.vexnum; ++v)
            if (G.Edge[u][v] != INF) E.push_back({u, v, G.Edge[u][v]});
    std::sort(E.begin(), E.end(), [](EdgeInfo a, EdgeInfo b) { return a.weight < b.weight; });
    int S[MaxVertexNum]; std::fill(S, S + G.vexnum, -1);
    MSTResult ans{G.vexnum <= 1, 0, {}};
    for (auto e : E) {
        int a = Find(S, e.u), b = Find(S, e.v);
        if (a == b) continue;
        if (S[a] > S[b]) std::swap(a, b);
        S[a] += S[b]; S[b] = a;
        ans.edges.push_back(e); ans.total += e.weight;
        if ((int)ans.edges.size() == G.vexnum - 1) { ans.connected = true; break; }
    }
    return ans;
}
void BFS_MIN_Distance(const MGraph &G, int s, long long d[], int path[]) {
    std::fill(d, d + G.vexnum, INF); std::fill(path, path + G.vexnum, -1);
    std::queue<int> Q; d[s] = 0; Q.push(s);
    while (!Q.empty()) {
        int u = Q.front(); Q.pop();
        for (int w = FirstNeighbor(G, u); w >= 0; w = NextNeighbor(G, u, w)) {
            if (d[w] == INF) { d[w] = d[u] + 1; path[w] = u; Q.push(w); }
        }
    }
}
bool Dijkstra(const MGraph &G, int s, long long dist[], int path[]) {
    for (int i = 0; i < G.vexnum; ++i)
        for (int j = 0; j < G.vexnum; ++j) if (G.Edge[i][j] < 0) return false;
    bool final[MaxVertexNum]{};
    for (int v = 0; v < G.vexnum; ++v) {
        dist[v] = G.Edge[s][v]; path[v] = dist[v] == INF ? -1 : s;
    }
    final[s] = true; dist[s] = 0; path[s] = -1;
    for (int i = 1; i < G.vexnum; ++i) {
        int u = -1;
        for (int v = 0; v < G.vexnum; ++v)
            if (!final[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (u == -1 || dist[u] == INF) break;
        final[u] = true;
        for (int v = 0; v < G.vexnum; ++v)
            if (!final[v] && G.Edge[u][v] != INF && dist[u] + G.Edge[u][v] < dist[v]) {
                dist[v] = dist[u] + G.Edge[u][v]; path[v] = u;
            }
    }
    return true;
}
bool Floyd(const MGraph &G, long long A[][MaxVertexNum], int path[][MaxVertexNum]) {
    for (int i = 0; i < G.vexnum; ++i)
        for (int j = 0; j < G.vexnum; ++j) {
            A[i][j] = i == j ? 0 : G.Edge[i][j]; path[i][j] = -1;
        }
    for (int k = 0; k < G.vexnum; ++k)
        for (int i = 0; i < G.vexnum; ++i)
            for (int j = 0; j < G.vexnum; ++j)
                if (A[i][k] != INF && A[k][j] != INF && A[i][j] > A[i][k] + A[k][j]) {
                    A[i][j] = A[i][k] + A[k][j]; path[i][j] = k;
                }
    for (int i = 0; i < G.vexnum; ++i) if (A[i][i] < 0) return false;
    return true;
}
bool TopologicalSort(const ALGraph &G, std::vector<int> &print) {
    int indegree[MaxVertexNum]{}; std::stack<int> S; print.clear();
    for (int u = 0; u < G.vexnum; ++u)
        for (auto p = G.vertices[u].first; p; p = p->next) ++indegree[p->adjvex];
    for (int i = 0; i < G.vexnum; ++i) if (indegree[i] == 0) S.push(i);
    while (!S.empty()) {
        int i = S.top(); S.pop(); print.push_back(i);
        for (auto p = G.vertices[i].first; p; p = p->next)
            if (--indegree[p->adjvex] == 0) S.push(p->adjvex);
    }
    return (int)print.size() == G.vexnum;
}
struct CriticalResult { long long duration; std::vector<EdgeInfo> activities; };
bool CriticalPath(const ALGraph &G, CriticalResult &ans) {
    std::vector<int> topo;
    if (!TopologicalSort(G, topo)) return false;
    long long ve[MaxVertexNum]{}, vl[MaxVertexNum];
    for (int u : topo)
        for (auto p = G.vertices[u].first; p; p = p->next) {
            if (p->weight < 0) return false;
            ve[p->adjvex] = std::max(ve[p->adjvex], ve[u] + p->weight);
        }
    ans.duration = 0; ans.activities.clear();
    for (int u = 0; u < G.vexnum; ++u) ans.duration = std::max(ans.duration, ve[u]);
    // 多汇点视为连接到同一虚拟汇点，边权 0。
    std::fill(vl, vl + G.vexnum, ans.duration);
    for (auto it = topo.rbegin(); it != topo.rend(); ++it)
        for (auto p = G.vertices[*it].first; p; p = p->next)
            vl[*it] = std::min(vl[*it], vl[p->adjvex] - p->weight);
    for (int u = 0; u < G.vexnum; ++u)
        for (auto p = G.vertices[u].first; p; p = p->next)
            if (ve[u] == vl[p->adjvex] - p->weight) ans.activities.push_back({u, p->adjvex, p->weight});
    return true;
}
int main() {
    auto G = MakeGraph(5);
    AddEdge(G, 0, 1, 1); AddEdge(G, 0, 2, 4); AddEdge(G, 1, 2, 2); AddEdge(G, 2, 3, 0);
    assert((BFSTraverse(G) == std::vector<int>{0, 1, 2, 3, 4}));
    auto L = ToAdjList(G);
    assert(BFSTraverse(L) == BFSTraverse(G) && DFSTraverse(L) == DFSTraverse(G)); Destroy(L);
    assert(!Prim(G).connected && !Kruskal(G).connected);
    AddEdge(G, 3, 4, 3);
    assert(Prim(G).total == 6 && Kruskal(G).total == 6 && Prim(G).connected);
    long long d[MaxVertexNum]; int p[MaxVertexNum];
    BFS_MIN_Distance(G, 0, d, p); assert(d[4] == 3);
    assert(Dijkstra(G, 0, d, p) && d[4] == 6);
    static long long A[MaxVertexNum][MaxVertexNum]; static int path[MaxVertexNum][MaxVertexNum];
    assert(Floyd(G, A, path) && A[0][4] == 6);
    auto D = MakeGraph(4);
    AddEdge(D, 0, 1, 2, true); AddEdge(D, 0, 2, 1, true);
    AddEdge(D, 1, 3, 3, true); AddEdge(D, 2, 3, 2, true);
    L = ToAdjList(D); std::vector<int> topo; CriticalResult cp;
    assert(TopologicalSort(L, topo) && CriticalPath(L, cp) && cp.duration == 5 && cp.activities.size() == 2);
    Destroy(L); AddEdge(D, 3, 0, 1, true); L = ToAdjList(D);
    assert(!TopologicalSort(L, topo)); Destroy(L);
    auto N = MakeGraph(3); AddEdge(N, 0, 1, -2, true); AddEdge(N, 1, 2, 1, true);
    assert(!Dijkstra(N, 0, d, p) && Floyd(N, A, path) && A[0][2] == -1);
    AddEdge(N, 2, 0, 0, true); assert(!Floyd(N, A, path));
    std::cout << "graph: OK\n";
}

# 11 图存储遍历与图算法

## [用户材料] 本章课件与代码来源

《6.2.1 邻接矩阵法.pdf》，PDF 第 3、6 页。

《6.2.2 邻接表法.pdf》，PDF 第 3 页。

《6.3.1 图的广度优先遍历.pdf》，PDF 第 19-20 页。

《6.3.2 图的深度优先遍历.pdf》，PDF 第 49 页。

《6.4.1 最小生成树.pdf》，PDF 第 53、73、75、86 页。

《6.4.2_1 最短路径问题_BFS算法.pdf》，PDF 第 12 页。

《6.4.2_2 最短路径问题_Dijkstra算法.pdf》，PDF 第 30 页。

《6.4.2_3 最短路径问题_Floyd算法.pdf》，PDF 第 12 页。

《6.4.4 拓扑排序.pdf》，PDF 第 27 页。

《6.4.5 关键路径.pdf》，PDF 第 41 页。

## 模型讲解

### 本章所需知识与代码边界

图由顶点和边组成。有向边 u→v 只说明从 u 能直接到 v，无向边 u-v 能双向走。边权是边上的数值，可以表示费用或距离。先学数组与链表，再学栈队列、递归和并查集，才能自然写出本章。

本章按讲义顺序：**存储 → BFS → DFS → 最小生成树 → 最短路径 → 拓扑排序 → 关键路径**。存储定义、BFS/DFS 和拓扑排序有讲义代码；最小生成树、Dijkstra、关键路径主要按讲义步骤补全程序，Floyd 保留课件核心三重循环并补初始化和无穷保护。

完整文件放在章末。第一次学时每次只读一个函数，不需要一次背完整个文件。

### 1. 邻接矩阵：行是起点，列是终点

[用户材料] 本节依据：《6.2.1 邻接矩阵法.pdf》，PDF 第 3、6 页。

讲义 `MGraph` 由顶点表 Vex、边表 Edge、顶点数 vexnum、边数 arcnum 组成。数组下标是顶点编号0..vexnum-1；Vex 中的字母标签可以另存，代码算法处理的是编号。

无权图常用0/1；带权图按本章采用 **无边为 INF**。不能用“非零就是有边”，因为权值0也可能是一条合法边。无自环时矩阵存储的对角线也为 INF；Floyd 初始化距离时再把自身到自身改为0。

补充示意，行列都按0,1,2递增：

```text
0 --5-- 1       Edge = [ INF   5    2  ]
 \              行0    [  5   INF  INF ] 行1
  2                    [  2   INF  INF ] 行2
   \
    2(顶点编号)
```

`AddEdge(G,u,v,w,false)` 同时写 `[u][v]` 和 `[v][u]`；directed=true 只写一个方向。本示例是无自环、同一对顶点只留一个权值的图，重复添加会覆盖原权值，不是平行边实现。

写邻居函数：FirstNeighbor 从0扫描，返回第一个有边的位置；NextNeighbor 从旧邻居 w+1 接着扫描。同一行保持 v 不变，所以接口是 `NextNeighbor(G,v,w)`。课件 BFS/DFS 部分页少传了 v，本程序补齐这一参数。

### 2. 邻接表：每个顶点挂一条边链

[用户材料] 本节依据：《6.2.2 邻接表法.pdf》，PDF 第 3 页。

`vertices[v].first` 指向 v 第一条出边；ArcNode 存 `adjvex`（终点编号）、next（下一条同起点边）、weight。

```text
顶点0：[first] → [终点1,权5] → [终点2,权2] → 空
顶点1：[first] → [终点0,权5] → 空
顶点2：[first] → [终点0,权2] → 空
```

无向边在两条链各出现一次；arcnum 仍是实际边数，不因此翻倍。ToAdjList 是补充转换：每行按邻居编号倒序扫描并头插，使链上的顺序最终递增。遍历结果与邻接排列有关，不是所有合法存储都必须产生同一序列。

矩阵空间 O(V²)，查一条指定边 O(1)，枚举一个顶点的邻居 O(V)。邻接表空间 O(V+E)，枚举 v 的邻居按这条链走，O(出度(v))。

十字链表、邻接多重表是讲义的其他存储专题；本教程的可运行图算法采用上述两种，避免把结构性术语误认为每个算法都要再实现一套存储。

### 3. BFS 广度优先：发现一个就登记，再排队

[用户材料] 本节依据：《6.3.1 图的广度优先遍历.pdf》，PDF 第 19-20 页。

课件第6.3.1节的核心是：visit(v) → visited[v]=true → v入队；循环取队首，再枚举所有尚未访问邻居，重复这三步。

为什么在入队时标记？图有环，同一个邻居可能被多个顶点发现；若等出队才标记，重复副本已经排进队列。登记表示“已被发现”，不是“所有邻居都已经处理完”。

补充图：边 0-1、0-2、1-3、2-3。邻居按编号递增，表内队列从队首到队尾排列。

| 出队的顶点 | 新发现的邻居 | 处理后队列 | 访问序列 |
| --- | --- | --- | --- |
| 初始发现0 | 0 | 0 | 0 |
| 0 | 1,2 | 1,2 | 0,1,2 |
| 1 | 3 | 2,3 | 0,1,2,3 |
| 2 | 无，3已登记 | 3 | 不变 |
| 3 | 无 | 空 | 不变 |

外层 BFSTraverse 先把全部 visited 清为false，再按编号检查每一个顶点，未访问才调用 BFS。这处理了非连通图；不能只从0启动一次就称遍历全图。无向图的启动次数等于连通分量数；有向图不能照搬这个结论。

矩阵版本 O(V²)，邻接表版本 O(V+E)，辅助队列 O(V)。两个版本流程相同；链表版直接沿边链枚举，避免反复扫描找下一邻居。

### 4. DFS 深度优先：先深入，走不动再返回

[用户材料] 本节依据：《6.3.2 图的深度优先遍历.pdf》，PDF 第 49 页。

先 visit(v) 并标记，然后枚举邻居；每遇未访问 w 就 DFS(G,w)。递归结束后，继续当前顶点的下一条边，**不清除 visited**。

同一补充图得到一次合法顺序0→1→3→2。调用路径0、1、3向下深入；3发现2后再深入；没有新邻居便逐层返回。若回溯时把 visited 清零，那是另一种“枚举路径”的操作，会导致遍历重复。

DFSTraverse 同样有处理全体顶点的外层循环。矩阵 O(V²)，邻接表 O(V+E)，调用栈最坏 O(V)。普通树遍历常不需要 visited，但图中有环，需要它来阻止绕圈。

### 5. Prim 最小生成树：每次把一个新顶点接入当前树

[用户材料] 本节依据：《6.4.1 最小生成树.pdf》，PDF 第 53、73 页。

适用本章的带权无向图；连通时构造覆盖全部顶点、含 V-1 条边且总边权最小的树。不是求“从起点到每个点都最短”。

先写三个状态：isJoin[v] 是否已经加入树；lowCost[v] 是**当前树接到 v 的最便宜一条边权**；parent[v] 记录那条边在树内的一端。

1. 选起点 s，令 isJoin[s]=true；其余 lowCost[v]=Edge[s][v]，parent[v]=s。
2. 扫所有未加入顶点，选 lowCost 最小的 u。
3. 若最小仍为 INF，就有顶点无法接入，报告不连通。
4. 选中边(parent[u],u)，累计边权，标记 u 加入。
5. 扫未加入 v：若 Edge[u][v] 比现有 lowCost[v] 小，就同时改 lowCost 和 parent。
6. 重复，直到新增 V-1 个顶点。

补充图：边 0-1:1，0-2:4，1-2:2，2-3:0，3-4:3。起点0后依次选1(边权1)、2(边权2)、3(边权0)、4(边权3)，总权6。选边权并不递增，因为加入2以后才暴露出权0的边。

判已加入必须用 isJoin，不能把 lowCost=0 当作已加入标志，否则合法零权边被混淆。时间 O(V²)，附加状态 O(V)；源图矩阵空间另算。

### 6. Kruskal 最小生成树：每次检查全图最便宜的剩余边

[用户材料] 本节依据：《6.4.1 最小生成树.pdf》，PDF 第 75、86 页。

先将实际边按权排序；矩阵提取无向边只取 u<v，避免把同一条边算两次。

1. 每个顶点独立成一个并查集。
2. 按边权从小到大拿(u,v)。
3. Find(u)、Find(v) 相同，说明已有选边把它们连通，这条会成环，跳过。
4. 不同则选边、累计权值、合并两个集合。
5. 选到 V-1 条边结束；扫描完仍不足，原图不连通。

补充三角形边权1、2、3：前两条把三个顶点连通，第三条两端已同集合，不能再选。Kruskal 是给“全部已选边形成的森林”判环，不要求新边必须接到某一棵指定树上。

若输入本来是边表，排序为主要开销 O(Elog E)，并查集另有近线性摊还开销。本程序从矩阵提取，额外有 O(V²)，因此准确写为 O(V²+Elog E)。完整程序的 std::sort 仅负责预排序边，没有代替判环和选边逻辑。

### 7. BFS 求无权单源最短路径

[用户材料] 本节依据：《6.4.2_1 最短路径问题_BFS算法.pdf》，PDF 第 12 页。

在 BFS 上增加 d 和 path：d[v] 是从源点 s 到 v 最少经过的边数；path[v] 是路径上 v 的前驱。初始化 d 全为 INF、path全为-1，d[s]=0。

第一次发现邻居 w 时，`d[w]=d[u]+1;path[w]=u`，然后入队。队列按层处理，第一次发现必然来自更前一层，因此是最少边数。本程序用 `d[w]==INF` 兼作未发现标记，每次调用重新初始化。

按 path 还原目的点 t 的路径：t→path[t]→…→s，反转得到从 s 出发的方向。先检查 d[t] 是否INF，不可达时不能把孤立的 t 误当成完整路径。

只有所有边代价相同，最少边数才对应最短权值路径。带不同权值时，BFS 不看这些数，会算错距离。复杂度与对应存储上的 BFS 相同。

### 8. Dijkstra：选择当前最小的累计距离

[用户材料] 本节依据：《6.4.2_2 最短路径问题_Dijkstra算法.pdf》，PDF 第 30 页。

课件用 final/dist/path。final[v] 表示 v 的最短距离已经确定；dist[v] 是从源点到 v 的当前最小累计长度；path 是前驱。要求边权非负，本程序先检查，发现负权返回 false。

1. 源点确定，dist[s]=0；其他点先用源点直达边的权值，没有就INF。
2. 在尚未 final 的点中选 dist 最小的 u。
3. 若没有可达候选就停止，其余点保持INF；否则将 u 标为确定。
4. 对未确定的 v 比较 `dist[u]+Edge[u][v]` 与 dist[v]，更短就更新 dist[v] 和 path[v]=u。

补充有向图：0→1为2，0→2为5，1→2为1。初态 dist=[0,2,5]；先定1，发现经1到2只需2+1=3，更新为3；再定2。

| 容易混的状态 | 问的是哪一个数 | 更新比较 |
| --- | --- | --- |
| Prim 的 lowCost[v] | 当前生成树接到 v 的单条最便宜边 | Edge[u][v] |
| Dijkstra 的 dist[v] | 源点到 v 的累计最短距离 | dist[u]+Edge[u][v] |

矩阵实现 O(V²)，状态 O(V)。INF 不是普通可相加的边权，必须先排除无边；代码使用较大的 long long 哨兵，当前顶点数和 int 输入边权下路径和留有范围余量。

### 9. Floyd：依次允许哪个中转点

[用户材料] 本节依据：《6.4.2_3 最短路径问题_Floyd算法.pdf》，PDF 第 12 页。

本算法求各对顶点之间的最短距离。A 初始为边权，自身到自身为0；path[i][j]=-1 表示当前没有记录中转点。

三重循环顺序必须先 k，再 i，再 j：当这一阶段允许顶点 k 作中转，比较原来 i→j 与 i→k→j。更短就 `A[i][j]=A[i][k]+A[k][j];path[i][j]=k`。

补充上例，在 k=1 阶段用 A[0][1]+A[1][2]=2+1=3，替代原来的 A[0][2]=5。path记录的是**中转点**，与 Dijkstra 的“直接前驱”不是同一种数组含义。

若要还原路径，有中转 k 就递归拆 i→k 和 k→j；没有中转且距离有限才是直接段。适用前提是不含负权回路；本程序允许负边，并在结束检查 A[i][i]<0 来报告负环。发现负环后不能继续把结果当作正常有限最短路径。

时间 O(V³)，A/path 空间 O(V²)。不能随意把 k 放进最内层，因为阶段依赖被改变。

### 10. 拓扑排序：把先修条件数降到0

[用户材料] 本节依据：《6.4.4 拓扑排序.pdf》，PDF 第 27 页。

用于有向无环图。AOV 网用顶点表示活动，边 u→v 表示 u 要先于 v。拓扑序不是按顶点编号排序，而是每条边都满足起点排在终点前。

课件使用栈保存当前入度0顶点，本程序保留：

1. 扫全部边统计 indegree；所有入度0顶点入栈。
2. 弹出 i，输出到 print。
3. 遍历 i 每条出边，把终点 v 入度减一，减到0就入栈。
4. 栈空时，若输出数=V则成功，否则有环。

入度数组是此次算法的工作副本；源图的边链没有真的被删除。若有多个0入度，选择栈还是队列会改变合法输出次序；不能认为只有一种答案。邻接表 O(V+E)，辅助数组和栈 O(V)。

### 11. 关键路径：先正推，再倒推

[用户材料] 本节依据：《6.4.5 关键路径.pdf》，PDF 第 41 页。

AOE 网与前节不同：**顶点是事件，边是活动**，权值是活动耗时。先确认是无环、耗时非负的网络；关键路径决定工程最短完成时间，是最长工期约束，不用 Dijkstra 求。

按讲义第41页的顺序写：

1. 拓扑排序，失败则无合法 AOE 推导。
2. 正序求事件最早时间 ve：对边 u→v，`ve[v]=max(ve[v],ve[u]+w)`；一个事件要等所有前驱完成，所以取 max。
3. 工期为汇点完成时间。代码对多个汇点采用共同虚拟汇点、零耗时边的补充约定，工期等于所有 ve 的最大值。
4. vl 全初始化为工期，按逆拓扑序求 `vl[u]=min(vl[u],vl[v]-w)`。为了不拖后续，必须满足所有后继的最晚限制，所以取 min。
5. 边活动最早开始 e=ve[u]，最迟开始 l=vl[v]-w；余量 l-e=0 的边是关键活动。

补充网络：0→1耗时2、0→2耗时1、1→3耗时3、2→3耗时2。

| 事件编号 | ve | vl | 含义 |
| --- | --- | --- | --- |
| 0 | 0 | 0 | 开始 |
| 1 | 2 | 2 | 必须及时完成这支 |
| 2 | 1 | 3 | 这一支有2单位事件余量 |
| 3 | 5 | 5 | 工期5 |

因此0→1和1→3为关键活动，组成一条关键路径。程序返回工期和**关键活动边集合**；若有多条关键路径，返回值不会把所有完整路径分别枚举，这与“每一条路径字符串”是不同输出需求。

邻接表实现 O(V+E)，辅助状态 O(V)，输出关键边最多O(E)。不要把事件余量与某条活动的余量混成同一个数组。

### 12. 写图算法前的最后一次自检

先声明有向/无向、无权/带权、无边标志、编号范围、邻居顺序；再声明“访问过/加入树/距离已确定”各标记含义。BFS/DFS、MST、最短路径各有不同目标，不能共用一个含糊的 visited 模板来解释全部。

本章程序检查了非连通图、零权边、邻接表/矩阵遍历对照、Prim/Kruskal结果、Dijkstra/Floyd距离、拓扑有环判定、负边及负环、关键活动。空图的 MST 约定为空树结果；需要源点的最短路调用要求图非空且源点有效。

## 完整代码与运行入口

独立源码：[11_graph.cpp](../code/11_graph.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```

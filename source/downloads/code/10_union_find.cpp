#include <cassert>
#include <iostream>
const int SIZE = 13;
void Initial(int S[]) {
    for (int i = 0; i < SIZE; ++i) S[i] = -1;
}
int FindBasic(int S[], int x) {
    while (S[x] >= 0) x = S[x];
    return x;
}
void UnionBasic(int S[], int Root1, int Root2) {
    // 参数必须已是不同集合的根；此版本负值只作根标记。
    if (Root1 != Root2) S[Root2] = Root1;
}
int Find(int S[], int x) {
    int root = x;
    while (S[root] >= 0) root = S[root];
    while (x != root) {
        int t = S[x];
        S[x] = root;
        x = t;
    }
    return root;
}
void Union(int S[], int Root1, int Root2) {
    // 优化版：根的负值绝对值表示集合大小。
    if (Root1 == Root2) return;
    if (S[Root2] > S[Root1]) {
        S[Root1] += S[Root2];
        S[Root2] = Root1;
    } else {
        S[Root2] += S[Root1];
        S[Root1] = Root2;
    }
}
bool Merge(int S[], int x, int y) {
    int a = Find(S, x), b = Find(S, y);
    if (a == b) return false;
    Union(S, a, b);
    return true;
}
int main() {
    int S[SIZE]; Initial(S);
    assert(Merge(S, 0, 1) && Merge(S, 2, 3) && Merge(S, 0, 2));
    assert(Find(S, 0) == Find(S, 3));
    assert(!Merge(S, 1, 3) && S[Find(S, 1)] == -4);
    assert(Find(S, 4) != Find(S, 0));
    int P[SIZE]; Initial(P);
    UnionBasic(P, 0, 1); UnionBasic(P, 2, 0);
    assert(FindBasic(P, 1) == 2);
    assert(Find(P, 1) == 2 && P[1] == 2);
    std::cout << "union-find: OK\n";
}

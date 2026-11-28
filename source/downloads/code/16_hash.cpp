#include <cassert>
#include <iostream>
#include <random>
#include <set>
const int M = 13;
int H(int key) { return (key % M + M) % M; } // 补充：负关键字也映射到合法地址。
struct HashNode { int key; HashNode *next; };
struct ChainHash { HashNode *bucket[M]{}; };
bool Search(const ChainHash &T, int key) {
    for (auto p = T.bucket[H(key)]; p; p = p->next) if (p->key == key) return true;
    return false;
}
bool Insert(ChainHash &T, int key) {
    if (Search(T, key)) return false;
    int h = H(key); T.bucket[h] = new HashNode{key, T.bucket[h]}; return true;
}
bool Erase(ChainHash &T, int key) {
    int h = H(key); HashNode *p = T.bucket[h], *pre = nullptr;
    while (p && p->key != key) { pre = p; p = p->next; }
    if (!p) return false;
    if (pre) pre->next = p->next;
    else T.bucket[h] = p->next;
    delete p; return true;
}
void Destroy(ChainHash &T) {
    for (auto &p : T.bucket) while (p) { auto q = p; p = p->next; delete q; }
}
enum State { EMPTY, OCCUPIED, DELETED };
struct Cell { int key = 0; State state = EMPTY; };
struct OpenHash { Cell data[M]; };
int Search(const OpenHash &T, int key) {
    for (int i = 0; i < M; ++i) {
        int p = (H(key) + i) % M;
        if (T.data[p].state == EMPTY) return -1;
        if (T.data[p].state == OCCUPIED && T.data[p].key == key) return p;
    }
    return -1;
}
bool Insert(OpenHash &T, int key) {
    int firstDeleted = -1;
    for (int i = 0; i < M; ++i) {
        int p = (H(key) + i) % M;
        if (T.data[p].state == OCCUPIED && T.data[p].key == key) return false;
        if (T.data[p].state == DELETED && firstDeleted == -1) firstDeleted = p;
        if (T.data[p].state == EMPTY) {
            if (firstDeleted != -1) p = firstDeleted;
            T.data[p] = {key, OCCUPIED}; return true;
        }
    }
    if (firstDeleted == -1) return false;
    T.data[firstDeleted] = {key, OCCUPIED}; return true;
}
bool Erase(OpenHash &T, int key) {
    int p = Search(T, key);
    if (p == -1) return false;
    T.data[p].state = DELETED;
    return true;
}
int main() {
    ChainHash C; OpenHash O;
    for (int x : {1, 14, 27}) { assert(Insert(C, x)); assert(Insert(O, x)); }
    assert(Erase(O, 14) && Search(O, 27) >= 0);
    assert(!Insert(O, 27)); // 越过墓碑仍须查重。
    assert(Insert(O, 40));
    std::set<int> ref{1, 27, 40}; std::mt19937 rng(408);
    for (int t = 0; t < 3000; ++t) {
        int x = (int)(rng() % 30) - 15;
        if (rng() % 2) {
            bool expected = !ref.count(x) && ref.size() < M;
            assert(Insert(O, x) == expected); if (expected) ref.insert(x);
        } else assert(Erase(O, x) == (ref.erase(x) != 0));
        for (int k = -15; k < 45; ++k) assert((Search(O, k) >= 0) == (ref.count(k) != 0));
    }
    assert(Search(C, 27) && Erase(C, 1) && Search(C, 14)); Destroy(C);
    std::cout << "hash: OK\n";
}

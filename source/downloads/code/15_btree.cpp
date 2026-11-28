#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include <vector>
// 按讲义自底向上分裂/修复下溢；M 是“最大孩子数”，不是最小度数。
template<int M> class BTree {
    static_assert(M >= 3);
    static constexpr int MIN = (M + 1) / 2 - 1;
    struct Node {
        int n = 0;
        int key[M + 1]{};       // key[1..n]，额外留溢出位置。
        Node *child[M + 1]{};   // child[0..n]。
    };
    struct Split { bool yes = false; int up = 0; Node *right = nullptr; };
    Node *root = nullptr;

    static void InsertAt(Node *x, int pos, int key, Node *right) {
        for (int j = x->n; j >= pos; --j) {
            x->key[j + 1] = x->key[j]; x->child[j + 1] = x->child[j];
        }
        x->key[pos] = key; x->child[pos] = right; ++x->n;
    }
    static Split InsertRec(Node *x, int key) {
        int i = 0;
        while (i < x->n && x->key[i + 1] < key) ++i;
        if (!x->child[0]) InsertAt(x, i + 1, key, nullptr);
        else {
            Split s = InsertRec(x->child[i], key);
            if (s.yes) InsertAt(x, i + 1, s.up, s.right);
        }
        if (x->n < M) return {};
        int mid = (M + 1) / 2; // 第 ceil(M/2) 个关键字上移。
        Node *r = new Node;
        r->n = x->n - mid; r->child[0] = x->child[mid];
        for (int j = 1; j <= r->n; ++j) {
            r->key[j] = x->key[mid + j]; r->child[j] = x->child[mid + j];
        }
        int up = x->key[mid]; x->n = mid - 1;
        return {true, up, r};
    }
    static void BorrowLeft(Node *p, int i) {
        Node *x = p->child[i], *left = p->child[i - 1];
        for (int j = x->n; j >= 1; --j) x->key[j + 1] = x->key[j];
        for (int j = x->n; j >= 0; --j) x->child[j + 1] = x->child[j];
        x->key[1] = p->key[i]; x->child[0] = left->child[left->n];
        p->key[i] = left->key[left->n];
        --left->n; ++x->n;
    }
    static void BorrowRight(Node *p, int i) {
        Node *x = p->child[i], *right = p->child[i + 1];
        ++x->n;
        x->key[x->n] = p->key[i + 1]; x->child[x->n] = right->child[0];
        p->key[i + 1] = right->key[1];
        for (int j = 1; j < right->n; ++j) right->key[j] = right->key[j + 1];
        for (int j = 0; j < right->n; ++j) right->child[j] = right->child[j + 1];
        --right->n;
    }
    static void MergeAt(Node *p, int i) {
        // 合并 child[i]、key[i+1]、child[i+1]。
        Node *left = p->child[i], *right = p->child[i + 1];
        int base = left->n;
        left->key[base + 1] = p->key[i + 1]; left->child[base + 1] = right->child[0];
        for (int j = 1; j <= right->n; ++j) {
            left->key[base + 1 + j] = right->key[j];
            left->child[base + 1 + j] = right->child[j];
        }
        left->n += right->n + 1;
        delete right;
        for (int j = i + 1; j < p->n; ++j) {
            p->key[j] = p->key[j + 1]; p->child[j] = p->child[j + 1];
        }
        --p->n;
    }
    static void Repair(Node *p, int i) {
        if (p->child[i]->n >= MIN) return;
        if (i > 0 && p->child[i - 1]->n > MIN) BorrowLeft(p, i);
        else if (i < p->n && p->child[i + 1]->n > MIN) BorrowRight(p, i);
        else if (i > 0) MergeAt(p, i - 1);
        else MergeAt(p, 0);
    }
    static bool EraseRec(Node *x, int key) {
        int i = 0;
        while (i < x->n && x->key[i + 1] < key) ++i;
        if (i < x->n && x->key[i + 1] == key) {
            if (!x->child[0]) {
                for (int j = i + 1; j < x->n; ++j) x->key[j] = x->key[j + 1];
                --x->n;
            } else {
                Node *pred = x->child[i];
                while (pred->child[0]) pred = pred->child[pred->n];
                x->key[i + 1] = pred->key[pred->n];
                EraseRec(x->child[i], x->key[i + 1]);
                Repair(x, i);
            }
            return true;
        }
        if (!x->child[0]) return false;
        bool found = EraseRec(x->child[i], key);
        if (found) Repair(x, i);
        return found;
    }
    static void Destroy(Node *x) {
        if (!x) return;
        for (int i = 0; i <= x->n; ++i) Destroy(x->child[i]);
        delete x;
    }
    static void Check(Node *x, bool isRoot, long long lo, long long hi,
                      int depth, int &leafDepth, std::vector<int> &out) {
        assert(x && x->n >= (isRoot ? 1 : MIN) && x->n <= M - 1);
        for (int i = 1; i <= x->n; ++i)
            assert(x->key[i] > (i == 1 ? lo : x->key[i - 1]) && x->key[i] < hi);
        bool leaf = !x->child[0];
        if (leaf) { if (leafDepth == -1) leafDepth = depth; assert(leafDepth == depth); }
        for (int i = 0; i <= x->n; ++i) {
            if (!leaf) Check(x->child[i], false, i == 0 ? lo : x->key[i],
                              i == x->n ? hi : x->key[i + 1], depth + 1, leafDepth, out);
            else assert(!x->child[i]);
            if (i < x->n) out.push_back(x->key[i + 1]);
        }
    }
public:
    BTree() = default;
    BTree(const BTree &) = delete;
    BTree &operator=(const BTree &) = delete;
    ~BTree() { Destroy(root); }
    bool contains(int key) const {
        Node *x = root;
        while (x) {
            int i = 0;
            while (i < x->n && x->key[i + 1] < key) ++i;
            if (i < x->n && x->key[i + 1] == key) return true;
            x = x->child[i];
        }
        return false;
    }
    bool insert(int key) {
        if (contains(key)) return false;
        if (!root) { root = new Node; root->n = 1; root->key[1] = key; return true; }
        Split s = InsertRec(root, key);
        if (s.yes) {
            Node *r = new Node; r->n = 1; r->key[1] = s.up;
            r->child[0] = root; r->child[1] = s.right; root = r;
        }
        return true;
    }
    bool erase(int key) {
        if (!root) return false;
        bool found = EraseRec(root, key);
        if (root->n == 0) { Node *p = root; root = root->child[0]; delete p; }
        return found;
    }
    std::vector<int> validate() const {
        std::vector<int> out; int leafDepth = -1;
        if (root) Check(root, true, (long long)INT_MIN - 1, (long long)INT_MAX + 1, 0, leafDepth, out);
        return out;
    }
};
template<int M> void Test() {
    BTree<M> T; std::set<int> ref; std::mt19937 rng(408 + M);
    for (int i = 0; i < 5000; ++i) {
        int x = (int)(rng() % 200) - 100;
        if (rng() % 2) assert(T.insert(x) == ref.insert(x).second);
        else assert(T.erase(x) == (ref.erase(x) != 0));
        assert(T.contains(x) == (ref.count(x) != 0));
        assert(T.validate() == std::vector<int>(ref.begin(), ref.end()));
    }
    std::vector<int> rest(ref.begin(), ref.end()); std::shuffle(rest.begin(), rest.end(), rng);
    for (int x : rest) { assert(T.erase(x)); T.validate(); }
    assert(T.validate().empty());
}
int main() {
    Test<3>(); Test<4>(); Test<5>(); Test<6>();
    std::cout << "B-tree: OK\n";
}

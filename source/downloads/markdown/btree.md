# 15 B树

## [用户材料] 本章课件与代码来源

《7.4.1_1 B树.pdf》，PDF 第 13、18 页。

《7.4.1_2 B树的插入删除.pdf》，PDF 第 9、23、44、49、54 页。

## 模型讲解

### 1. 先把阶、关键字、孩子的数量关系钉住

本章B树是多路平衡查找树；不是二叉树，也不是B+树。讲义以 m 表示阶数，即**一个结点最多有m个孩子**。

| 项目 | m阶B树的约束 |
| --- | --- |
| 每结点最多关键字 | m-1 |
| 非根结点最少关键字 | ceil(m/2)-1 |
| 非根内部结点最少孩子 | ceil(m/2) |
| 含n个关键字的内部结点 | n+1个孩子 |
| 非空根 | 至少1个关键字；内部根至少2个孩子 |
| 各终端结点 | 位于同一层 |

“终端结点”是存关键字的最底层结点；课件还画了不存数据的失败叶子结点，程序用空孩子指针表示它们，不为这些失败叶子分配Node。

以5阶为例：普通非根结点存2..4个关键字。代码模板 `BTree<5>` 的5就是这个m；**不是另一套资料中的最小度数t**。本章全为依据讲义补充的实现，没有把补充函数称作课件原码。

### 2. 结点布局完全按关键字分区间

沿用讲义 `P0,K1,P1,K2,P2,...,Kn,Pn` 的编号关系：key[1..n]，child[0..n]。key从小到大，child[i]中所有关键字介于key[i]和key[i+1]之间，左右端各只有一个界限。

```text
         [10 | 30]
        /    |    \
      <10  10..30  >30
```

数组额外留临时溢出位置：允许先出现m个关键字，再进行分裂。n是**本结点**关键字数，不是全树关键字总数。

### 3. 查找 contains：先在结点内定位，再下探

从根x开始，令i=0；只要下一个关键字key[i+1]仍小于目标就i++。此时：若key[i+1]等于目标则命中，否则目标应落在child[i]中。指针为空表示失败。

补充根[20,40]查35：先越过20，停在40前，进入child[1]，而不是去第2个孩子下标2。i描述的是“左侧已有多少个关键字”，所以它天然也是孩子编号。

### 4. 插入的第一层：到终端结点按序插入

按课件先查位置，数据插到最底层存关键字结点，不是随便往某个内部结点塞。InsertRec沿child[i]递归；终端结点直接InsertAt；返回上层时，若孩子分裂，则把上移的关键字和新右孩子插入当前结点。

InsertAt中pos是**关键字位置**，从1开始。先从后向前移key及相应右孩子位置，再放新key和right，最后n++。原child[pos-1]是这对分裂子树的左半，已经在原位，不要覆盖。

### 5. 插入的第二层：溢出后上移中间关键字

如果n<m，不超上限m-1，无需分裂。达到m时，以第ceil(m/2)个关键字为中间：左边留在原结点，中间上移父结点，右边放新结点。

补充5阶终端结点插入前为[10,20,30,40]，新插50后暂为五个关键字：

```text
暂时溢出：[10 20 30 40 50]
                    ↓ 中间第3个上移
                 [30]
                /    \
            [10 20] [40 50]
```

这里图示的“中间”是关键字30；对应key[3]。分裂内部结点时，还要把中间右侧的孩子分给右半：right.child[0]=old.child[mid]，后续孩子一起搬。只搬关键字不搬孩子会丢掉整片数据。

若父结点也溢出，继续向上分裂；根分裂时新建根，树高+1。Split返回yes/up/right；主调用用它连接新根。这是课件的**先插入、再自底向上分裂**，没有改成预先分裂的另一套算法。

### 6. 删除的第一层：转换为删终端关键字

如果目标位于终端结点，移走它并把右侧关键字前移，n--。如果目标在内部结点，找它左边子树中最右侧的关键字（前驱），复制上来，再递归删除前驱。也可按讲义改选后继，这里固定选前驱，便于对照。

删完后检查孩子是否低于MIN；不是直接无条件向全树借。MIN=`ceil(m/2)-1`。

### 7. 删除的第二层：兄弟够借，经父结点旋转

**不能直接把兄弟的关键字横搬过来**，因为父分隔关键字也必须更新。

补充5阶状态：根[30]，左孩子[10,20]，右孩子[40,50,60]。删除10后左边只剩[20]，不足2个，右兄弟有3个，能借。

```text
借前：          [30]             借后：         [40]
               /  \                          /    \
             [20] [40 50 60]               [20 30] [50 60]
```

右借步骤：父分隔30下放到左结点末尾 → 右兄弟最小40上移父结点 → 若有子树，把右兄弟最左孩子移到左结点的最右位置 → 右兄弟数组前移。

左借对称：先把不足结点的关键字和孩子后移，父分隔下放到开头，左兄弟最大值上移父结点，左兄弟最右孩子交到当前最左。代码先尝试左借，再右借；两边都合法时选择可以不同。

### 8. 删除的第三层：兄弟不够借，连父关键字合并

若相邻兄弟都仅有MIN个，不可再借。把“当前不足结点+父分隔关键字+一个兄弟”合成一个结点，父删去那个分隔和多余孩子入口。

补充根[30]、左[10,20]、右[40,50]；删10后左仅[20]，右也只能维持2个，合成 `[20,30,40,50]`。原根不再有关键字，用唯一孩子替代，树高-1。

MergeAt(p,i)合并child[i]、key[i+1]、child[i+1]。合并后父也可能不足，递归返回时继续Repair；这就是课件所说的向上传导。只有根可以按特殊规则缩短树高，不能让普通非根结点长期少于下限。

### 9. 怎么读懂较长的完整程序

不必从main向上猜。按 `Node约定 → contains → InsertAt → InsertRec/根分裂 → 终端删除 → BorrowLeft/Right → MergeAt → Repair → EraseRec/根缩短` 阅读。

`template<int M>` 只是让同一套规则用于不同阶数；学习时先把M固定为5。class把根和函数封装起来；public是外部调用入口，其他是内部助手。被禁用的复制操作用于防止两棵对象误共享同一批裸指针并重复释放。

本程序采用结点内顺序扫描与数组移动：每层O(m)，树高O(log_m n)，所以单次查找/插删O(m log_m n)；m固定时可写O(log n)。递归辅助空间O(log_m n)，整树存储O(n)。

检验不仅比较中序关键字，还检查每个结点上下限、孩子分区范围、全部终端同深。程序对3/4/5/6阶分别运行5000次混合操作，再把剩余元素逐个删空；这比只看一次分裂示意更能检验实现。

## 完整代码与运行入口

独立源码：[15_btree.cpp](../code/15_btree.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```

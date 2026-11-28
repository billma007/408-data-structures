# 09 哈夫曼树

## [用户材料] 本章课件与代码来源

《5.5.1 哈夫曼树.pdf》，PDF 第 3-6、11 页。

## 模型讲解

### 1. 先理解权与 WPL

权可以表示字符出现频率。一个叶子的带权路径长度是“权×根到叶子经过的边数”；所有叶子相加，得到 WPL。给定叶子权值，WPL 最小的二叉树是哈夫曼树。

课件先讲定义和带权路径长度，再给构造四步，最后讲前缀编码；本章按此顺序。课件未附完整构造函数，**本章完整程序均为按四步法补充的数组实现**。

### 2. 为什么用 parent/lchild/rchild 数组

HT[i] 表示第 i 个结点，先存 n 个叶子，再存 n-1 个合并产生的新结点，总共 2n-1 个。下标 0 不使用，parent=0 表示当前还没有被合并到其他树中，即森林中的一个根。

这些 child/parent 是**数组下标**，不是指针地址。结构字段 weight 使用 long long，减少多次相加造成的整数范围问题。

### 3. 第一步：把每个权值当成独立树

申请 2n 个数组位置（含不用的0号），让 1..n 的 weight 等于给定值，其余链接默认0。此时所有叶子都是根，符合课件“构成森林”。

### 4. 第二步：Select 找两个最小的根

扫描 1..end，只考虑 parent=0 的结点。维护 s1 最小、s2 次小：若新值比 s1 小，旧 s1 退到 s2；否则看是否比 s2 小。要比较的是 weight，不是结点编号。

同权时有多种合法选择，本实现先遇到的优先。哈夫曼树和编码可能不同，但最优 WPL 相同。

### 5. 第三、四步：合并，再重复

创建编号 i 的新结点，`weight=w[s1]+w[s2]`，左右孩子分别为 s1/s2；把两个旧根的 parent 都设成 i。它们不必从数组删除，parent 非0自然让下一轮 Select 忽略它们。

补充例子沿用课件的五个权值 1,3,2,7,2；每行按**本轮选出的权值**列示，不是固定数组槽位：

| 轮次 | 合并两棵树的根权 | 新根权 | 合并后尚待选择的根权 |
| --- | --- | --- | --- |
| 1 | 1 与 2 | 3 | 2,3,3,7 |
| 2 | 2 与 3 | 5 | 3,5,7 |
| 3 | 3 与 5 | 8 | 7,8 |
| 4 | 7 与 8 | 15 | 15 |

```text
           15
          /  \
       7(叶)  8
             / \
            3   5
           / \ / \
          1  2 2  3    底层数字是叶子权
```

最后只剩一个根。每次合并会让被合并子树里所有叶子的深度加一，因此 **WPL 也等于各轮新根权之和**：3+5+8+15=31。这是代码外的一条独立检查方法。

### 6. 怎样从树写出编码

约定左边0、右边1。从某叶子沿 parent 向上：当前是父亲左孩子就记0，否则记1；一直到 parent=0。读到的顺序是叶到根，需要反转后才是根到叶的编码。

叶子是各字符的终点，不会把某个叶子编码当成另一个叶子路径的开头，因此是前缀编码。左右互换会改变编码位串，不改变 WPL。

空权值集合返回空结构。只一个叶子时根到叶子的边数为0，数学 WPL=0，函数返回空编码；若实际编码协议要求至少一位，可单独约定用0，但不能据此把数学树深度偷偷改为1。

### 7. 复杂度和复写顺序

初始化 → Select → 合并循环 → 从叶子回溯编码 → WPL 检查。这里每轮线性选根，总构造 O(n²)，结构空间 O(n)；所有编码的总输出长度最坏可达 O(n²)。不用优先队列把课件的直观过程藏起来。

## 完整代码与运行入口

独立源码：[09_huffman.cpp](../code/09_huffman.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <algorithm>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
// 整个文件为按讲义“四步构造法”补充的数组实现。
struct HTNode {
    long long weight = 0;
    int parent = 0, lchild = 0, rchild = 0;
};
using HuffmanTree = std::vector<HTNode>;
void Select(const HuffmanTree &HT, int end, int &s1, int &s2) {
    s1 = s2 = 0;
    for (int j = 1; j <= end; ++j) {
        if (HT[j].parent != 0) continue;
        if (s1 == 0 || HT[j].weight < HT[s1].weight) {
            s2 = s1; s1 = j;
        } else if (s2 == 0 || HT[j].weight < HT[s2].weight) s2 = j;
    }
    assert(s1 && s2);
}
HuffmanTree CreateHuffman(const std::vector<int> &w) {
    int n = (int)w.size();
    if (n == 0) return {};
    HuffmanTree HT(2 * n); // 下标 0 不用，结点为 1..2n-1。
    for (int i = 1; i <= n; ++i) {
        if (w[i - 1] < 0) throw std::invalid_argument("negative weight");
        HT[i].weight = w[i - 1];
    }
    for (int i = n + 1; i <= 2 * n - 1; ++i) {
        int s1, s2;
        Select(HT, i - 1, s1, s2);
        HT[s1].parent = HT[s2].parent = i;
        HT[i].lchild = s1; HT[i].rchild = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
    return HT;
}
std::string Code(const HuffmanTree &HT, int leaf) {
    std::string code;
    int c = leaf;
    for (int p = HT[c].parent; p != 0; c = p, p = HT[p].parent)
        code += HT[p].lchild == c ? '0' : '1';
    std::reverse(code.begin(), code.end());
    return code; // 单叶树得到空编码，数学 WPL 为 0。
}
long long WPL(const HuffmanTree &HT, int n) {
    long long ans = 0;
    for (int i = 1; i <= n; ++i) ans += HT[i].weight * (long long)Code(HT, i).size();
    return ans;
}
int main() {
    auto HT = CreateHuffman({1, 3, 2, 7, 2});
    assert(WPL(HT, 5) == 31);
    long long merges = 0;
    for (int i = 6; i <= 9; ++i) merges += HT[i].weight;
    assert(merges == WPL(HT, 5));
    for (int i = 1; i <= 5; ++i)
        for (int j = 1; j <= 5; ++j)
            if (i != j) assert(Code(HT, j).find(Code(HT, i)) != 0);
    assert(CreateHuffman({}).empty());
    auto one = CreateHuffman({7}); assert(WPL(one, 1) == 0);
    for (int i = 1; i <= 5; ++i) std::cout << i << ": " << Code(HT, i) << '\n';
    std::cout << "Huffman: OK\n";
}
```

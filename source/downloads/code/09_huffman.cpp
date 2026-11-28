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

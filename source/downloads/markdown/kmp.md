# 06 朴素匹配与KMP

## [用户材料] 本章课件与代码来源

《4.1.2_串的存储结构.pdf》，PDF 第 3 页。

《4.2.2_1_KMP算法.pdf》，PDF 第 94-95 页。

《4.2.2_2_求next数组.pdf》，PDF 第 64 页。

《4.2.3_KMP算法的进一步优化.pdf》，PDF 第 26 页。

## 模型讲解

### 1. 先统一字符编号

主串 S 是“在哪里找”，模式串 T 是“找什么”。沿用讲义算法的 **字符从 1 开始** 约定：有效范围 `S.ch[1..n]` 和 `T.ch[1..m]`，返回首次匹配的起始位序，找不到返回 0。

课件存储定义写 `ch[MAXLEN]`，但算法会用到从 1 开始的下标；为了允许 MAXLEN 个有效字符，可运行代码分配 `ch[MAXLEN+1]`。第 0 格不存有效字符。不要把标准库 string 的 0 下标前缀函数模板混进这套 next。

### 2. 朴素匹配 Index：先理解回退

维护 i 指 S 当前字符，j 指 T 当前字符。相等就两者一起前进；不等时，从主串原起点的下一位置重新试，j 回到 1。

当前尝试起点是 `i-j+1`，下一起点就是 `i-j+2`，所以失配写 `i=i-j+2; j=1`。这是公式的来源。匹配成功时 j=m+1，i 已经越过匹配片段，起点为 `i-m`。

### 3. KMP 多记住了什么

朴素法放弃了刚才匹配成功的信息。KMP 利用 T 自己已有的重复结构，**i 不回退，失配时只修改 j**。已匹配部分的末尾若等于 T 的开头，这部分就无需重比。

例如 T=`abaabc`，在 j=6 处失配，前面已匹配 `abaab`；其最长相同真前缀/真后缀是 `ab`，长度 2。它们可以继续对齐，所以新 j=3，即 next[6]=3。

“真前缀/真后缀”都不包括整个字符串自己。next[j] 针对 **T[1..j-1] 已匹配部分**，不是把 T[j] 也算进去。

### 4. 先手算 next，再写生成代码

对 j>=2，若 T[1..j-1] 最长相同真前后缀长度为 k，则 `next[j]=k+1`。j=1 单独约定 next[1]=0，表示连第一个字符也对不上，需要主串前进一步。

| j | T[j] | 已匹配部分 | 最长相同真前后缀 | next[j] |
| --- | --- | --- | --- | --- |
| 1 | a | 空 | 特殊约定 | 0 |
| 2 | b | a | 空，长度0 | 1 |
| 3 | a | ab | 空，长度0 | 1 |
| 4 | a | aba | a，长度1 | 2 |
| 5 | b | abaa | a，长度1 | 2 |
| 6 | c | abaab | ab，长度2 | 3 |

课件这里给手算规则，生成函数 `get_next` 是按该规则补充的代码：

1. 写 `next[1]=0,i=1,j=0`，i 是正在扩展的前缀末端，j 是待比较的前缀位置。
2. 当 j=0 或 `T[i]==T[j]` 时，可以把相等结构扩长，`++i;++j;next[i]=j`。
3. 否则当前前缀不合适，让 `j=next[j]` 尝试更短前缀；i 不回退。
4. `i<m` 才扩展，因此不会写到 m+1。

不要把此处生成 next 的 i/j 与匹配主串时的 i/j 混为一组运行状态；它们属于两个不同函数。

### 5. 把 Index 改成 Index_KMP

保留初始化、while 条件和成功返回式，只改两处：比较分支增加 `j==0`；失配分支换成 `j=next[j]`。

补充推演：S=`ababaabc`，T=`abaabc`。下表的 i/j 是比较前的位置，编号从 1 开始。

| i,j | 字符比较 | 执行后 |
| --- | --- | --- |
| 1,1 → 3,3 | a=a、b=b、a=a | i=4,j=4 |
| 4,4 | b≠a | i=4,j=next[4]=2 |
| 4,2 | b=b | i=5,j=3 |
| 5,3 → 8,6 | a=a、a=a、b=b、c=c | i=9,j=7 |

模式串耗尽，所以起点 `9-6=3`。关键不是主串“跳着读”，而是主串位置仍在 4 时，用模式串第 2 个字符继续比较。

### 6. nextval 为什么能再跳过一层

若 T[j] 已经与当前 S[i] 不同，而 T[next[j]] 恰好等于 T[j]，退到它仍必然失配，就可以继续退。

按讲义先求 next 再优化：nextval[1]=0；j 从 2 开始，k=next[j]；若 T[j]==T[k]，写 nextval[j]=nextval[k]，否则写 nextval[j]=k。这里 j>=2 时 k>=1，才能安全读取 T[k]。

T=`abaabc` 的 nextval 是 `0,1,0,2,1,3`。匹配函数无需另写，只把 nextval 数组传给 `Index_KMP`。不要用已经优化的 nextval 再套普通 next 的含义手算。

### 7. 边界、复杂度与复写顺序

先写朴素法 → 手算 next → 写 KMP 匹配 → 写 next 生成 → 写 nextval。空模式本教程约定匹配在位置 1；模式长于主串、空主串、全部同字符、末尾才失配，都有检查意义。

朴素法最坏 O(nm)；next 生成 O(m)，KMP 匹配 O(n)，合计 O(n+m)，next 空间 O(m)。完整程序已用 3000 组生成的测试串对照 `std::string::find`，包括普通 next 和 nextval 两版。

## 完整代码与运行入口

独立源码：[06_kmp.cpp](../code/06_kmp.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstring>
#include <iostream>
#include <random>
#include <string>
const int MAXLEN = 255;
struct SString {
    char ch[MAXLEN + 1]; // 补充一个单元：字符存 1..length。
    int length;
};
SString MakeString(const char *s) {
    SString T{};
    T.length = (int)std::strlen(s);
    assert(T.length <= MAXLEN);
    for (int i = 1; i <= T.length; ++i) T.ch[i] = s[i - 1];
    return T;
}
int Index(SString S, SString T) {
    int i = 1, j = 1;
    while (i <= S.length && j <= T.length) {
        if (S.ch[i] == T.ch[j]) { ++i; ++j; }
        else { i = i - j + 2; j = 1; }
    }
    return j > T.length ? i - T.length : 0;
}
// 补充：把讲义手算 next 的递推规则写成函数。
void get_next(SString T, int next[]) {
    next[1] = 0;
    int i = 1, j = 0;
    while (i < T.length) {
        if (j == 0 || T.ch[i] == T.ch[j]) {
            ++i; ++j;
            next[i] = j;
        } else j = next[j];
    }
}
void get_nextval(SString T, const int next[], int nextval[]) {
    nextval[1] = 0;
    for (int j = 2; j <= T.length; ++j) {
        int k = next[j];
        nextval[j] = T.ch[j] == T.ch[k] ? nextval[k] : k;
    }
}
int Index_KMP(SString S, SString T, const int next[]) {
    int i = 1, j = 1;
    while (i <= S.length && j <= T.length) {
        if (j == 0 || S.ch[i] == T.ch[j]) { ++i; ++j; }
        else j = next[j];
    }
    return j > T.length ? i - T.length : 0;
}
int main() {
    SString T = MakeString("abaabc");
    int next[MAXLEN + 1]{}, nextval[MAXLEN + 1]{};
    get_next(T, next); get_nextval(T, next, nextval);
    int want[] = {0, 0, 1, 1, 2, 2, 3};
    int wantval[] = {0, 0, 1, 0, 2, 1, 3};
    for (int j = 1; j <= 6; ++j) {
        assert(next[j] == want[j] && nextval[j] == wantval[j]);
    }
    // 独立对照：随机串与标准库 find 比较，包含空串和重复字符。
    std::mt19937 rng(408);
    for (int t = 0; t < 3000; ++t) {
        std::string s, p;
        int n = rng() % 40, m = rng() % 12;
        for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
        for (int i = 0; i < m; ++i) p += char('a' + rng() % 3);
        auto S = MakeString(s.c_str()); T = MakeString(p.c_str());
        get_next(T, next); get_nextval(T, next, nextval);
        auto pos = s.find(p);
        int answer = pos == std::string::npos ? 0 : (int)pos + 1;
        assert(Index(S, T) == answer);
        assert(Index_KMP(S, T, next) == answer);
        assert(Index_KMP(S, T, nextval) == answer);
    }
    std::cout << "KMP: OK\n";
}
```

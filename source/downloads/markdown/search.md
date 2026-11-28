# 12 顺序折半与分块查找

## [用户材料] 本章课件与代码来源

《7.2.1 顺序查找.pdf》，PDF 第 5、10 页。

《7.2.2 折半查找.pdf》，PDF 第 18 页。

《7.2.3 分块查找.pdf》，PDF 第 3、10 页。

## 模型讲解

### 1. 查找函数先写清“找到后返回什么”

关键字是用来比较目标的值。顺序表第2章的 LocateElem 返回位序/0；本章课件普通 Search_Seq 和 Binary_Search 返回**数组下标/-1**，哨兵版返回**1起下标/0**。不要只看函数名字就默认返回约定相同。

### 2. 普通顺序查找：从头挨个比较

SSTable 的 elem 指向数据区，TableLen 是实际元素个数，普通版有效下标0..TableLen-1。写 i=0；当 i 未越界且 elem[i]!=key，i++；停止后，若 i==TableLen 返回-1，否则返回 i。

先判断边界，再读元素，是依靠 && 的短路规则。补充 `[8,3,9]` 查3：比较下标0失败，比较下标1成功，返回1；查4时 i走到3，停止且不再读 elem[3]。

### 3. 哨兵顺序查找：把终止条件放进数组

此版必须多留 elem[0]，有效数据变成1..TableLen。先 `elem[0]=key`，i从TableLen向前比较。即使原数据没有key，也一定在0位置停下，所以循环内部不用再检查 i>=1。

补充 `[哨兵,8,3,9]` 查4：比较9、3、8，最后遇哨兵4，返回0表示失败。原来的下标0不能存有效数据，否则设置哨兵会覆盖它。

两版都最坏O(n)，空间O(1)（存储本身除外）。哨兵减少边界比较，不会把算法变成O(1)。

### 4. 折半查找：先保证递增有序

适用有序顺序表，当前候选范围是闭区间 `[low,high]`。初始化0和n-1；只要 low<=high，取中点 mid，比较目标。

- 相等返回mid。
- elem[mid]>key：mid已经确定过大，候选移到左边，`high=mid-1`。
- elem[mid]<key：候选移到右边，`low=mid+1`。

补充 `[2,5,8,11,14]` 查11：low0/high4/mid2，8<11，low=3；mid3，11命中。查10：第一轮low=3；mid3为11过大，high=2；low>high表示没有候选，返回-1。

只写 `high=mid` 或 `low=mid` 可能在单点区间反复比较同一个位置。循环若用 low<high，又可能漏最后一个候选。代码沿用讲义 `(low+high)/2`，大规模泛化可换 `low+(high-low)/2` 防相加溢出。

时间O(log n)，迭代辅助空间O(1)。有重复值时本接口返回某一个命中位置，不保证第一个或最后一个；链表没有O(1)跳中点能力，不能原样套出同一效率。

### 5. 分块查找：索引锁定块，再块内查

讲义强调“块内无序、块间有序”。索引记录每块最大关键字 maxValue 及在主表中的闭区间 low/high。后面每块的所有元素都比前面块的元素大，不是只保证几个最大值递增就足够。

讲义给了索引结构和查找图，没有完整函数；Block_Search 为补充实现：

1. 在最大值递增的索引表上折半，找**第一个 maxValue>=key** 的块。
2. 若所有最大值都<key，直接失败。
3. 在这个块的 `[low,high]` 内顺序比较，找到返回主表下标，否则失败。

为什么不能直接调用“精确等于”的 Binary_Search？目标18可能在最大值20的块中，索引根本没有18。此处做的是找界限，不是找相同关键字。

补充分块主表：`[7,10] | [19,13,20,16] | [27,22,30]`，最大值10、20、30。找22，首个最大值>=22的是30这一块，再比较27、22，返回主表下标7。找18虽然锁定20块，块内仍可能不存在，必须继续比较确认。

若有 b 块，每块最多s项，本代码时间O(log b+s)，索引额外O(b)，单次查找临时O(1)。索引的最大值、起止边界必须与主表一致；修改数据后不维护索引会造成漏查。

### 6. 复写顺序

普通顺序 → 哨兵版并重画编号 → 折半闭区间 → 分块的“首个>=”索引查找。边界要试：空表、首尾命中、不存在、目标小于最小/大于最大、分块内部无序但块间合法。

## 完整代码与运行入口

独立源码：[12_search.cpp](../code/12_search.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <iostream>
using ElemType = int;
struct SSTable { ElemType *elem; int TableLen; };
int Search_Seq(SSTable ST, ElemType key) {
    int i;
    for (i = 0; i < ST.TableLen && ST.elem[i] != key; ++i) {}
    return i == ST.TableLen ? -1 : i;
}
int Search_Seq_Sentinel(SSTable ST, ElemType key) {
    // 本接口中 elem[1..TableLen] 才是实际数据。
    ST.elem[0] = key;
    int i;
    for (i = ST.TableLen; ST.elem[i] != key; --i) {}
    return i;
}
int Binary_Search(SSTable L, ElemType key) {
    int low = 0, high = L.TableLen - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (L.elem[mid] == key) return mid;
        else if (L.elem[mid] > key) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}
struct Index { ElemType maxValue; int low, high; };
int Block_Search(const int List[], const Index index[], int blocks, int key) {
    // 补充：找首个 maxValue >= key 的块，再块内顺序查找。
    int low = 0, high = blocks - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (index[mid].maxValue >= key) high = mid - 1;
        else low = mid + 1;
    }
    if (low == blocks) return -1;
    for (int j = index[low].low; j <= index[low].high; ++j)
        if (List[j] == key) return j;
    return -1;
}
int main() {
    int a[] = {7, 10, 13, 16, 19}; SSTable T{a, 5};
    assert(Search_Seq(T, 13) == 2 && Binary_Search(T, 19) == 4);
    assert(Binary_Search(T, 7) == 0 && Binary_Search(T, 12) == -1);
    SSTable E{nullptr, 0}; assert(Binary_Search(E, 1) == -1);
    int b[] = {0, 8, 3, 9};
    assert(Search_Seq_Sentinel({b, 3}, 3) == 2);
    assert(Search_Seq_Sentinel({b, 3}, 4) == 0);
    int c[] = {7, 10, 19, 13, 20, 16, 27, 22, 30};
    Index idx[] = {{10, 0, 1}, {20, 2, 5}, {30, 6, 8}};
    assert(Block_Search(c, idx, 3, 22) == 7);
    assert(Block_Search(c, idx, 3, 18) == -1 && Block_Search(c, idx, 3, 31) == -1);
    std::cout << "search: OK\n";
}
```

# 17 各种内部排序

## [用户材料] 本章课件与代码来源

《8.2.1+8.2.2 插入排序.pdf》，PDF 第 28、32、66 页。

《8.2.3 希尔排序.pdf》，PDF 第 27 页。

《8.3.1 冒泡排序.pdf》，PDF 第 50 页。

《8.3.2 快速排序.pdf》，PDF 第 40、54 页。

《8.4.1 简单选择排序.pdf》，PDF 第 26 页。

《8.4.2_1 堆排序.pdf》，PDF 第 20、62 页。

《8.4.2_2 堆的插入删除.pdf》，PDF 第 3、12 页。

《8.5.1 归并排序.pdf》，PDF 第 31、41 页。

《8.5.2 基数排序.pdf》，PDF 第 65、68-71 页。

《8.5.3 计数排序.pdf》，PDF 第 16、20 页。

《8.5.3 计数排序代码附件.pdf》，PDF 第 1-2 页。

## 模型讲解

### 1. 写排序前先声明四件事

本章顺序与课件一致：插入类 → 交换类 → 选择类 → 归并 → 基数 → 计数。内部排序表示整个待排序数据可放在内存中，不涉及外部排序的磁盘归并与败者树。

先说明：升序还是降序；有效下标范围；这一趟的有序区在哪；相等关键字是否交换/越过。**稳定性**指原来相同关键字的记录，排序后先后关系是否保持。例如2甲在2乙之前，稳定排序后仍应如此；只看两个普通整数2无法观察身份。

下面除特别注明的基数排序，均得到递增序列。

| 函数 | 有效数据范围 | 0号位置用途 |
| --- | --- | --- |
| InsertSort、BubbleSort、SelectSort、计数、归并 | 0..n-1 | 普通数据 |
| QuickSort(A,low,high) | 闭区间low..high | 由所传区间决定 |
| InsertSortSentinel、BinaryInsertSort、ShellSort | 1..n | 暂存；仅直接插入的哨兵版还用来终止比较 |
| HeapSort | 1..n | 暂存，堆根在1 |
| RadixSort | 链表数据结点 | 没有数组0号语义 |

这份表要在写代码之前看。`n` 在1起数组版表示有效数据个数，数组实际至少申请n+1格。

### 2. 直接插入排序 InsertSort

[用户材料] 本节依据：《8.2.1+8.2.2 插入排序.pdf》，PDF 第 28 页。

是什么：把一个新元素插入前面已经有序的部分，类似整理手中扑克牌。初始 A[0]单独有序，从i=1开始。

按课件写：

1. 外层i从1到n-1，当前A[0..i-1]有序。
2. 若A[i]>=A[i-1]，它已在正确位置，这一趟不用移。
3. 否则temp=A[i]，先保存待插入值，避免挪动时覆盖。
4. j从i-1向左，只要未越界且A[j]>temp，就把A[j]移到j+1。
5. 停止时j要么为-1，要么A[j]<=temp，空位在j+1，写temp。

补充 `[5,2,4]`：i=1暂存2，5右移，2放0，成为[2,5,4]；i=2暂存4，5右移，遇2停止，4放1，成为[2,4,5]。

比较用严格大于：已有相等记录不右移，所以稳定。不要每次交换到最前面后才停止，那是另一种实现过程，不是本讲义的暂存挪位代码。

### 3. 带哨兵直接插入 InsertSortSentinel

[用户材料] 本节依据：《8.2.1+8.2.2 插入排序.pdf》，PDF 第 32 页。

数据改放1..n，已知第1个有序，因此从i=2开始。把待插值存A[0]，向左比较 `A[0]<A[j]`，到j=0时双方相同，自动停止，不必再判断j>=1。

这里A[0]是被主动设置的哨兵，真正的第一个记录在A[1]。如果拿原来的0起数组直接调用，就会用哨兵覆盖首元素。其思想仍是直接插入，时间量级没有改变。

### 4. 折半插入 BinaryInsertSort

[用户材料] 本节依据：《8.2.1+8.2.2 插入排序.pdf》，PDF 第 66 页。

前面已经有序，可以先折半定位，再统一搬动。沿用课件1起下标：A[0]=A[i]，low=1,high=i-1，闭区间折半。

1. 若A[mid]>A[0]，位置在左侧，high=mid-1。
2. 否则low=mid+1，**相等时也去右边**，把新记录放在已有相等记录之后，保证稳定。
3. low>high时，插入位置=low=high+1。
4. 从i-1向后搬到high+1，把A[0]放入high+1。

补充有序部分[2,4甲,4乙,7]插入4丙，最终位置在4乙后面，不是任意找到一个4就停止。折半减少比较次数，但移动仍可能O(n)一趟，总时间通常仍O(n²)。

### 5. 希尔排序 ShellSort

[用户材料] 本节依据：《8.2.3 希尔排序.pdf》，PDF 第 27 页。

讲义先把下标相隔d的元素视为一组，再对每组插入排序，逐步缩小d，最后d=1。

补充n=8,d=4时，组是(1,5)、(2,6)、(3,7)、(4,8)，不是连续的前四个和后四个。d=2变为(1,3,5,7)、(2,4,6,8)。

照直接插入改三个位置：i从d+1开始；比较前驱是i-d；内层j每次减d，后移到j+d。A[0]暂存待插值，但**不是终止哨兵**，因为间隔跳跃未必正好跳到0，必须检查j>0。

外层 `d=n/2;d>=1;d/=2`。为什么最后必须d=1？只有这时所有元素属于同一个普通插入序列，才能保证整体有序。跨组远距离移动可能改变相同记录次序，所以不稳定。

### 6. 冒泡排序 BubbleSort

[用户材料] 本节依据：《8.3.1 冒泡排序.pdf》，PDF 第 50 页。

本讲义每一趟**从右向左**比较相邻元素，让未排序部分的最小值到左端i。不要换成从左向右让最大值到右端后，还照抄原来的趟状态。

1. 外层i=0..n-2，A[0..i-1]已经就位。
2. flag=false，记录本趟有没有交换。
3. j从n-1到i+1，若A[j-1]>A[j]，交换它们，flag=true。
4. 一趟结束若没交换，整个表已有序，提前返回。

补充[3,2,1]第一趟：比较2/1得[3,1,2]；比较3/1得[1,3,2]。第一趟就位的是1，不是3。第二趟得到[1,2,3]。

只在严格逆序时交换，相等记录不跨过对方，因此稳定。flag每趟都要重新置false，不能只在函数最开始置一次。

### 7. 快速排序 Partition 与 QuickSort

[用户材料] 本节依据：《8.3.2 快速排序.pdf》，PDF 第 40、54 页。

本讲义用第一个元素作pivot，并采用交替填空：先把pivot存入变量，此时把low位置看作“可填的洞”。

1. high从右向左找第一个<pivot的值，放到low的洞里；洞转移到high。
2. low从左向右找第一个>pivot的值，放到high的洞里；洞转回low。
3. 两端相遇时，把暂存的pivot放回相遇位置，返回pivotpos。
4. QuickSort只递归左区间[low,pivotpos-1]和右区间[pivotpos+1,high]，枢轴不再参加。

补充[4,1,6,3]：暂存4；右端3填左洞→[3,1,6,3]；左扫描越过3、1，在6停，把6填右洞→[3,1,6,6]；右扫描回到相遇处，放回4→[3,1,4,6]。这只是一次划分，左边[3,1]还要排序。

两次扫描都要有low<high保护；相等时分别使用>=和<=向前推进。若递归包含pivotpos本身，可能区间不缩小。输入已经有序且取首元素为pivot时可能退化，不能承诺所有情况O(nlog n)。

不稳定：远距离填洞可能让相等记录颠倒。平均/较均衡划分O(nlog n)，最坏O(n²)；递归空间平均O(log n)、最坏O(n)。

### 8. 简单选择 SelectSort

[用户材料] 本节依据：《8.4.1 简单选择排序.pdf》，PDF 第 26 页。

每趟在未排序区A[i..n-1]找到最小值下标min，与A[i]交换；外层i=0..n-2。min存**位置**，不是最小关键字本身。

先写min=i，再j=i+1..n-1，发现A[j]<A[min]就min=j；扫描完全结束再交换，不能看到一个较小值就马上当成“已经选完最小”。

补充[2甲,2乙,1]：第一趟min=2，与A[0]交换，得到[1,2乙,2甲]，两个2倒序，所以不稳定。即便已经有序，仍扫描全部未排序区，比较次数为n(n-1)/2，时间O(n²)，辅助空间O(1)。

### 9. 堆排序：先会筛，再建堆，最后反复取最大

[用户材料] 本节依据：《8.4.2_1 堆排序.pdf》，PDF 第 20、62 页。

堆是按完全二叉树位置编号的结构。1起下标时，i的左右孩子是2i、2i+1，父亲是i/2。大根堆要求父>=孩子，**并不要求左右孩子彼此有序，也不要求数组整体有序**。

**先写HeadAdjust(A,k,len)**：假设k下面两棵子树已经是大根堆，只可能k不合适。

1. A[0]=A[k]，暂存要下沉的值。
2. i=2k，先看左孩子；若右孩子存在且更大，i++选右孩子。
3. 若暂存值>=较大孩子，位置合适，停止。
4. 否则把较大孩子提到父位置，令k=i，继续向下筛。
5. 最后把暂存值放到k。

为什么必须选较大孩子？如果只提较小的，父位置可能仍小于另一个孩子，堆性质没有修好。

**再写BuildMaxHeap**：最后一个非终端结点是len/2，向前一直筛到1。这保证处理某父结点时下面子树已是堆。课件代码第20/62页循环写到了i>=0；0只是暂存位，不属于树，应为i>=1，本教程明确修正。

**最后HeapSort**：交换A[1]与A[i]，最大值就位在右端；堆范围缩为1..i-1；仅根可能失衡，再筛根。每趟固定的是右侧最大的一个元素，因此大根堆得到递增序列，小根堆同样操作得到递减序列。

建堆O(n)，不是把每个结点最坏log n机械相乘为最紧结论；整体堆排序O(nlog n)，额外空间O(1)，不稳定。

### 10. 堆的插入删除：把讲义图也落实成代码

[用户材料] 本节依据：《8.4.2_2 堆的插入删除.pdf》，PDF 第 3、12 页。

课件这一节以小根堆演示。插入时新值先占数组末尾i=++n；比父亲小就把父亲下移，i退到父亲位置，直到不再更小或到根，再填新值。每次向上走一层，O(log n)。

删除时用最后元素x填补被删位置k，再恢复堆。本教程的补充函数允许删除任意k：若x比新父亲小，应上浮；否则与较小孩子比较并下沉。删除末尾直接缩短即可。

不能把“任何删除都只下沉”当成通用规则。补充小根堆[1,10,2,11,12,3,4]删除下标4的11，用末尾4填入后，4<父10，需要上浮。课件图的具体下沉示例有其条件，完整函数必须覆盖这个反方向边界。

### 11. 归并排序 MergeSort 与 Merge

[用户材料] 本节依据：《8.5.1 归并排序.pdf》，PDF 第 31、41 页。

归并是把**两段已经有序**的区间合成一段。课件先演示合并，再递归拆分，代码同样分两层看。

Merge(A,B,low,mid,high)：

1. 把A[low..high]复制到辅助B，避免写A时覆盖还没读取的元素。
2. i=low指左段，j=mid+1指右段，k=low指目标。
3. 两段都未耗尽时，选较小的填A[k]，对应指针和k加一。
4. 一段耗尽后，把另一段剩余元素全部复制过去。

补充左[2,5]、右[1,4]：依次选1(右)、2(左)、4(右)，再补5(左)。相等时取左侧，即比较<=，保留原来左段记录在先的顺序。

MergeSort递归左半、右半，之后才Merge。长度0/1无需操作。辅助数组只分配一次，递归共享；课件的全局B申请用了示意变量n，本代码改成包装函数明确按n分配并传参。

时间O(nlog n)，辅助数组O(n)，递归栈O(log n)，整体额外O(n)，稳定。先划分不等于已经排序，不能在递归前就把两段当有序直接合并。

### 12. 基数排序：先个位，桶内保序，再十位

[用户材料] 本节依据：《8.5.2 基数排序.pdf》，PDF 第 65、68-71 页。

讲义使用低位优先LSD，按个位、十位、百位分配；**每轮从9号桶到0号桶收集，所以结果递减**。课件第65/68页可核对方向，本代码保留这一点。

每个桶是一条FIFO队列，本程序用头尾指针连接原有链表结点：

1. 初始化10个桶头尾为空。
2. 按现有链顺序取p，先保存后续入口，再把p.next置空。
3. digit=(key/exp)%10，放入对应桶尾，不能头插。
4. 按9..0把各桶整段接起来。
5. exp依次1、10、100，重复足够位数。

补充[21,13,12]：按个位分桶1:[21]、2:[12]、3:[13]，收集得到[13,12,21]；按十位分桶1:[13,12]、2:[21]，收集为[21,13,12]。十位相同的13/12保留上轮个位已建立的降序，所以全部有序。

若改成0..9收集，得到递增版，这是明确可改的位置；不要再对每个桶内部倒序，否则破坏低位已排好的关系。这里仅支持非负整数，位数要覆盖最大值；不足位按前导0处理。

d轮、r个桶，时间O(d(n+r))。直接对已有链表重新接线，额外桶指针O(r)；本程序的数组包装函数为了演示先建n个结点，因此包装总额外空间还包括O(n)，不能把这部分隐去。

### 13. 计数排序 CountSort：次数变成位置

[用户材料] 本节依据：《8.5.3 计数排序.pdf》，PDF 第 16、20 页。

先看讲义教学版：关键字限定为0..k-1，A为输入、B为输出，不能让A/B指同一片存储。

1. C[0..k-1]全清0。
2. 扫A，C[A[i]]++，得到各值出现次数。
3. C从左到右累加，变成“小于等于这个值的记录共有多少个”。
4. 从A末尾向前读x，让C[x]减一，把x放到B[C[x]]。

补充A=[2甲,0,2乙,1]：频次C=[1,1,2]，前缀和[1,2,4]。先放1到B[1]；2乙到B[3]；0到B[0]；2甲到B[2]，输出0,1,2甲,2乙。倒序读取是为了让后来的同值记录先占后面位置，保留稳定性。

为什么减一？C[x]是数量，例如4个元素对应最后下标3；把数量换成0起下标要先减一。若改为从前往后使用同一套“递减C”逻辑，相同记录就会倒序。

课件写 `int C[k]` 是C语言变长数组，标准C++不支持；这里改为 `std::vector<int>C(k,0)`，统计和放置逻辑保持不变。

附件的实战版允许负数：先求min/max，让x对应计数下标x-min，长度=max-min+1。`counting_sort`保留这一流程，补空数组保护，并将范围计算转成long long。本教学程序额外限制范围不超过1000000，超出会抛异常，防止示例意外申请极大数组；这个数不是算法本身规定。

时间O(n+k)，辅助空间O(n+k)，稳定。k非常大时即使n很小也不划算；不能只写“O(n)”而不说明关键字范围。

### 14. 性质对照表：记原因再记结论

下表是当前实现的性质，n为记录数；时间“最好/平均/最坏”不是只看某一次演示数据。

| 算法 | 最好 | 平均 | 最坏 | 额外空间 | 稳定 |
| --- | --- | --- | --- | --- | --- |
| 直接插入（含哨兵版） | O(n) | O(n²) | O(n²) | O(1) | 是 |
| 折半插入 | O(nlog n)比较；移动可少 | O(n²) | O(n²) | O(1) | 是 |
| 希尔，按本例减半增量 | 依增量与数据而定 | 依增量而定 | O(n²)界 | O(1) | 否 |
| 冒泡，带flag | O(n) | O(n²) | O(n²) | O(1) | 是 |
| 快速，首元素枢轴 | O(nlog n) | O(nlog n) | O(n²) | 平均O(log n)，最坏O(n) | 否 |
| 简单选择 | O(n²) | O(n²) | O(n²) | O(1) | 否 |
| 堆排序 | O(nlog n) | O(nlog n) | O(nlog n) | O(1) | 否 |
| 归并排序 | O(nlog n) | O(nlog n) | O(nlog n) | O(n) | 是 |
| 基数，已有链表 | O(d(n+r)) | 同左 | 同左 | O(r)桶指针 | 是 |
| 计数 | O(n+k) | 同左 | 同左 | O(n+k) | 是 |

希尔排序的性能依赖增量序列，不给一个脱离增量的统一平均指数。稳定性的依据是“相等时如何处理及是否有远距越过”，本章整数随机测试验证排序结果，未用整数相等来冒充稳定性身份测试。

### 15. 真正动笔时一次只写一个

先直接插入与冒泡，用3个数画每次改变；再选择和折半插入；之后希尔、快速；会画完全二叉树编号后再写堆；最后归并、基数、计数。章末完整程序是所有函数和验证放在一个文件，供独立编译。手写某个算法时只取该函数及其明确依赖，不必抄所有验证代码。

## 完整代码与运行入口

独立源码：[17_internal_sort.cpp](../code/17_internal_sort.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
void swap(int &a, int &b) { int temp = a; a = b; b = temp; }
void InsertSort(int A[], int n) { // 0..n-1
    int i, j, temp;
    for (i = 1; i < n; ++i)
        if (A[i] < A[i - 1]) {
            temp = A[i];
            for (j = i - 1; j >= 0 && A[j] > temp; --j) A[j + 1] = A[j];
            A[j + 1] = temp;
        }
}
void InsertSortSentinel(int A[], int n) { // 1..n，A[0] 哨兵。
    int i, j;
    for (i = 2; i <= n; ++i)
        if (A[i] < A[i - 1]) {
            A[0] = A[i];
            for (j = i - 1; A[0] < A[j]; --j) A[j + 1] = A[j];
            A[j + 1] = A[0];
        }
}
void BinaryInsertSort(int A[], int n) { // 1..n
    for (int i = 2; i <= n; ++i) {
        A[0] = A[i]; int low = 1, high = i - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (A[mid] > A[0]) high = mid - 1;
            else low = mid + 1;
        }
        for (int j = i - 1; j >= high + 1; --j) A[j + 1] = A[j];
        A[high + 1] = A[0];
    }
}
void ShellSort(int A[], int n) { // 1..n，A[0] 仅作暂存，不是哨兵。
    for (int d = n / 2; d >= 1; d /= 2)
        for (int i = d + 1; i <= n; ++i)
            if (A[i] < A[i - d]) {
                A[0] = A[i]; int j;
                for (j = i - d; j > 0 && A[0] < A[j]; j -= d) A[j + d] = A[j];
                A[j + d] = A[0];
            }
}
void BubbleSort(int A[], int n) { // 0..n-1，每趟把最小值往左冒。
    for (int i = 0; i < n - 1; ++i) {
        bool flag = false;
        for (int j = n - 1; j > i; --j)
            if (A[j - 1] > A[j]) { swap(A[j - 1], A[j]); flag = true; }
        if (!flag) return;
    }
}
int Partition(int A[], int low, int high) {
    int pivot = A[low];
    while (low < high) {
        while (low < high && A[high] >= pivot) --high;
        A[low] = A[high];
        while (low < high && A[low] <= pivot) ++low;
        A[high] = A[low];
    }
    A[low] = pivot;
    return low;
}
void QuickSort(int A[], int low, int high) {
    if (low < high) {
        int pivotpos = Partition(A, low, high);
        QuickSort(A, low, pivotpos - 1);
        QuickSort(A, pivotpos + 1, high);
    }
}
void SelectSort(int A[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int min = i;
        for (int j = i + 1; j < n; ++j) if (A[j] < A[min]) min = j;
        if (min != i) swap(A[i], A[min]);
    }
}
void HeadAdjust(int A[], int k, int len) { // 1..len 的大根堆。
    A[0] = A[k];
    for (int i = 2 * k; i <= len; i *= 2) {
        if (i < len && A[i] < A[i + 1]) ++i;
        if (A[0] >= A[i]) break;
        A[k] = A[i]; k = i;
    }
    A[k] = A[0];
}
void BuildMaxHeap(int A[], int len) {
    // 修正课件 i>=0 为 i>=1，0 号位置只暂存。
    for (int i = len / 2; i >= 1; --i) HeadAdjust(A, i, len);
}
void HeapSort(int A[], int len) {
    BuildMaxHeap(A, len);
    for (int i = len; i > 1; --i) { swap(A[i], A[1]); HeadAdjust(A, 1, i - 1); }
}
void Merge(int A[], int B[], int low, int mid, int high) {
    for (int k = low; k <= high; ++k) B[k] = A[k];
    int i = low, j = mid + 1, k = low;
    while (i <= mid && j <= high) A[k++] = B[i] <= B[j] ? B[i++] : B[j++];
    while (i <= mid) A[k++] = B[i++];
    while (j <= high) A[k++] = B[j++];
}
void MergeSortRec(int A[], int B[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        MergeSortRec(A, B, low, mid); MergeSortRec(A, B, mid + 1, high);
        Merge(A, B, low, mid, high);
    }
}
void MergeSort(int A[], int n) {
    if (n < 2) return;
    std::vector<int> B(n); // 补充：显式分配并传递 B，解决课件全局 n 未定义。
    MergeSortRec(A, B.data(), 0, n - 1);
}
void CountSort(int A[], int B[], int n, int k) {
    if (n == 0) return;
    assert(k > 0);
    std::vector<int> C(k, 0); // 替代课件的变长数组 int C[k]，符合标准 C++。
    for (int i = 0; i < n; ++i) { assert(A[i] >= 0 && A[i] < k); ++C[A[i]]; }
    for (int i = 1; i < k; ++i) C[i] += C[i - 1];
    for (int i = n - 1; i >= 0; --i) { --C[A[i]]; B[C[A[i]]] = A[i]; }
}
void counting_sort(int A[], int n) {
    if (n < 2) return;
    int max = A[0], min = A[0];
    for (int i = 1; i < n; ++i) { if (A[i] > max) max = A[i]; if (A[i] < min) min = A[i]; }
    long long range = (long long)max - min + 1;
    if (range > 1000000) throw std::length_error("teaching limit: key range too large");
    std::vector<int> C((std::size_t)range, 0), B(n);
    for (int i = 0; i < n; ++i) ++C[A[i] - min];
    for (std::size_t i = 1; i < C.size(); ++i) C[i] += C[i - 1];
    for (int i = n - 1; i >= 0; --i) B[--C[A[i] - min]] = A[i];
    for (int i = 0; i < n; ++i) A[i] = B[i];
}
struct RadixNode { int key; RadixNode *next; };
void RadixSort(RadixNode *&L, int digits) {
    // 按讲义：非负整数，低位优先，每轮按 9..0 收集，得到递减序列。
    long long exp = 1;
    for (int d = 0; d < digits; ++d, exp *= 10) {
        RadixNode *head[10]{}, *tail[10]{};
        while (L) {
            RadixNode *p = L; L = L->next; p->next = nullptr;
            int b = (int)(p->key / exp % 10);
            if (!head[b]) head[b] = tail[b] = p;
            else { tail[b]->next = p; tail[b] = p; }
        }
        RadixNode *last = nullptr; L = nullptr;
        for (int b = 9; b >= 0; --b) if (head[b]) {
            if (!L) L = head[b]; else last->next = head[b];
            last = tail[b];
        }
    }
}
void RadixSortDescending(int A[], int n) {
    RadixNode *L = nullptr, *tail = nullptr; int max = 0;
    for (int i = 0; i < n; ++i) {
        if (A[i] < 0) throw std::invalid_argument("radix: nonnegative keys required");
        max = std::max(max, A[i]);
    }
    for (int i = 0; i < n; ++i) {
        auto p = new RadixNode{A[i], nullptr};
        if (!L) L = p; else tail->next = p; tail = p;
    }
    int digits = 1; for (int x = max; x >= 10; x /= 10) ++digits;
    RadixSort(L, digits);
    int i = 0;
    while (L) { A[i++] = L->key; auto p = L; L = L->next; delete p; }
}
bool MinHeapInsert(int A[], int &n, int capacity, int x) {
    if (n == capacity) return false;
    int i = ++n;
    while (i > 1 && x < A[i / 2]) { A[i] = A[i / 2]; i /= 2; }
    A[i] = x;
    return true;
}
bool MinHeapDelete(int A[], int &n, int k, int &removed) {
    if (k < 1 || k > n) return false;
    removed = A[k]; int x = A[n--];
    if (k > n) return true;
    if (k > 1 && x < A[k / 2]) {
        while (k > 1 && x < A[k / 2]) { A[k] = A[k / 2]; k /= 2; }
    } else {
        for (int i = 2 * k; i <= n; i = 2 * k) {
            if (i < n && A[i + 1] < A[i]) ++i;
            if (x <= A[i]) break;
            A[k] = A[i]; k = i;
        }
    }
    A[k] = x; return true;
}
int main() {
    std::mt19937 rng(408);
    for (int t = 0; t < 400; ++t) {
        int n = t < 4 ? t : (int)(rng() % 80);
        std::vector<int> a(n); for (int &x : a) x = (int)(rng() % 61) - 30;
        auto want = a; std::sort(want.begin(), want.end());
        for (auto f : {InsertSort, BubbleSort, SelectSort, MergeSort, counting_sort}) {
            auto b = a; f(b.data(), n); assert(b == want);
        }
        auto b = a; QuickSort(b.data(), 0, n - 1); assert(b == want);
        for (auto f : {InsertSortSentinel, BinaryInsertSort, ShellSort, HeapSort}) {
            std::vector<int> c(n + 1); std::copy(a.begin(), a.end(), c.begin() + 1);
            f(c.data(), n); assert(std::equal(want.begin(), want.end(), c.begin() + 1));
        }
        for (int &x : a) x += 30;
        std::vector<int> out(n); CountSort(a.data(), out.data(), n, 61);
        want = a; std::sort(want.begin(), want.end()); assert(out == want);
        RadixSortDescending(a.data(), n); std::reverse(want.begin(), want.end()); assert(a == want);
    }
    int heap[30]{}, n = 0, e;
    for (int x : {9, 17, 65, 32, 45, 78, 87, 53, 13}) assert(MinHeapInsert(heap, n, 29, x));
    assert(MinHeapDelete(heap, n, 4, e));
    for (int i = 2; i <= n; ++i) assert(heap[i / 2] <= heap[i]);
    int previous = INT_MIN;
    while (n) { assert(MinHeapDelete(heap, n, 1, e)); assert(e >= previous); previous = e; }
    std::cout << "internal sorts: OK\n";
}
```

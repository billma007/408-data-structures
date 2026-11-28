# 数据结构 C++：按讲义从零写算法

## 本册目录

- [先学会读讲义里的 C++](#chapter-00)
- [顺序表](#chapter-01)
- [单链表](#chapter-02)
- [双链表、循环链表与静态链表](#chapter-03)
- [栈](#chapter-04)
- [队列](#chapter-05)
- [朴素匹配与 KMP](#chapter-06)
- [二叉树](#chapter-07)
- [线索二叉树](#chapter-08)
- [哈夫曼树](#chapter-09)
- [并查集](#chapter-10)
- [图的存储、遍历与应用](#chapter-11)
- [顺序、折半与分块查找](#chapter-12)
- [二叉排序树 BST](#chapter-13)
- [平衡二叉树 AVL](#chapter-14)
- [B 树](#chapter-15)
- [散列表 Hash](#chapter-16)
- [各种内部排序](#chapter-17)
- [讲义对照与验证](#chapter-18)

---

<a id="chapter-00"></a>

# 00 先学会读讲义里的C++

## 模型讲解

这套教程属于数据结构的第二至八章。目标是把“我知道算法名字”变成“我能根据变量含义自己写出函数”。先理解存储结构，再写操作；先用小数据推演，再看完整程序。

### 所需知识与学习路线

| 对应讲义章节 | 要先理解什么 | 写代码时解决什么问题 |
| --- | --- | --- |
| 第二章线性表 | 元素、位序、数组下标、结点、指针 | 数据放在哪里，插入删除要移动什么 |
| 第三章栈与队列 | 受限的插入删除位置 | `top/front/rear` 各指哪里 |
| 第四章串 | 字符比较、模式串、已匹配前后缀 | 失配时该让哪个变量退到哪里 |
| 第五章树 | 根、左右孩子、递归、双亲数组 | 怎样访问、合并和追踪结点 |
| 第六章图 | 顶点、边、邻接、访问标记、集合 | 避免重复，选择下一顶点或边 |
| 第七章查找 | 关键字、区间、不变条件 | 排除不可能的范围，维护查找结构 |
| 第八章排序 | 有序区与无序区、稳定性 | 这一趟确定谁，下一趟处理哪里 |

### 本教程怎样“按讲义写”

全部页码使用 **PDF 页序，从 1 开始计数**。来源放在相应章节或算法附近。

- **讲义代码整理**：保留已经核对的函数核心、变量含义、下标和循环方向；统一缩进、注释、头文件及 `nullptr`。
- **配套补全**：增加类型实例、建结构、销毁、空结构保护、内存申请失败处理、`main` 和验证。发生接口变化时就地说明。
- **按讲义思想补充实现**：讲义只有图、规则或伪代码时，把相同过程写成完整 C++，明确标出；不把它冒称讲义原码。

因此，“思想和步骤严格对应讲义”不等于把课件中的编译缺项和明显笔误一并照搬。所有实质差异见各章及末尾《讲义对照与验证》。讲义原页仍是逐字核对的依据。

### 1. 一个 C++ 程序先看哪几部分

```cpp
#include <iostream>              // 声明输入输出工具
bool IsPositive(int x) {         // bool：返回 true 或 false
    return x > 0;
}
int main() {                    // 程序从这里开始
    int x = 3;                  // 申请一个整数变量，初值为 3
    std::cout << IsPositive(x);  // 输出 1，表示 true
    return 0;
}
```

`int` 表示整数，`char` 表示单个字符，`bool` 表示真假，`void` 表示函数不返回一个值。函数名后的括号是参数表，花括号内是执行内容。`return` 结束当前函数；`return false` 也可以表示某个操作失败。

讲义中 `ElemType` 是“元素类型”的占位名。为了真正编译，顺序表等程序写 `using ElemType = int;`。二叉树示例存字母，所以用 `char`。不要把它当成 C++ 内置类型。

### 2. 数组下标与位序要分开

补充例子：逻辑上的第 1、2、3 个元素是 10、20、30。

```text
位序       1     2     3
下标       0     1     2
数组      [10]  [20]  [30]
```

所以线性表的 `GetElem(L, i)` 通常访问 `data[i-1]`。但 KMP、哨兵排序、堆的课件有自己的下标规则：后续章节会重新声明，不能把“都减一”当成通用口诀。

`A[i]` 是第 i 个下标位置的内容，`i` 自身只是编号。`A[i] = A[j]` 复制内容，不是让两个数组单元变成同一个单元。

### 3. 结构体就是“把几项信息装在一起”

```cpp
typedef struct {
    int data[10];
    int length;
} SqList;
```

`SqList` 是类型，`SqList L;` 才创建变量。`L.data` 是其中的数组，`L.length` 是其中的长度。分号不能漏。`typedef` 给类型起别名，现代 C++ 的 `using` 也能起别名。

### 4. 指针的值是地址，箭头读取地址处的成员

```cpp
struct Node { int data; Node *next; };
Node a{10, nullptr};
Node *p = &a;
```

| 写法 | 白话含义 |
| --- | --- |
| `Node *p` | p 是能保存 Node 结点地址的变量 |
| `&a` | 取得 a 的地址；这里的 `&` 是取地址运算 |
| `*p` | p 指向的整个结点 |
| `p->data` | 该结点的数据，相当于 `(*p).data` |
| `p->next` | 该结点保存的“下一结点地址” |
| `p = p->next` | 让 p 改为指向下一结点；不会移动任何结点 |
| `p->next = s` | 修改链上的连接，让 p 的后继变成 s |
| `nullptr` | 空指针；讲义常写 `NULL`，这里统一写 `nullptr` |

```text
p 变量 ──保存地址──> [ data=10 | next ] ──> 下一个结点
```

这里最早容易写错的是：`p = s` 只改自己的指针，`p->next = s` 才改链。空指针没有结点，不能对它写 `p->data`。

### 5. 参数中的 & 是“修改调用者的变量”

```cpp
void Bad(int x) { x = 5; }     // 改副本
void Good(int &x) { x = 5; }   // 改调用者
```

`ListDelete(L, i, e)` 的 `e` 用来把删除值带出去，所以参数写 `int &e`。如果写成普通 `int e`，函数里赋值成功，调用者也看不到结果。

指针也可能需要引用：`LinkList &L` 等价于给“头指针变量”起别名。当空链表建出头结点、删除不带头链表的第一个结点时，必须能改变调用者手里的 L。

普通指针参数 `LNode *p` 复制了地址，但两份地址仍指向同一结点。因此 `p->data=5` 能修改结点，`p=另一个地址` 却不能改变调用者的指针。这两件事要分别判断。

### 6. malloc/free 与 new/delete 怎么读

```cpp
LNode *s = (LNode *)std::malloc(sizeof(LNode));
if (s == nullptr) return false;
s->data = 10;
s->next = nullptr;
// 不再使用时：std::free(s);
```

第一行申请一个结点大小的空间；`sizeof(LNode)` 是所需字节数。申请得到的空间内容不能当成已初始化数据，必须赋值。`free(s)` 释放结点空间，不会自动把其他指向它的指针变成空指针。

讲义本来用 `malloc/free` 的代码保留这一组。补充实现中也会使用 `new Node{...}` 和 `delete`，此时申请和释放必须配对。`new[]` 配 `delete[]`。不要交叉混用。含 `std::vector` 等需要构造的对象不要用 `malloc` 直接创建。

### 7. 循环、短路与自增

`for (初始; 条件; 每轮更新)`：先初始；条件真才执行循环体；执行后更新，再检查条件。`while (条件)` 每次先检查条件。

`p != nullptr && p->data != e` 必须先检查指针，`&&` 左边为假就不读取右边。KMP 的 `j==0 || S.ch[i]==T.ch[j]` 也是利用短路，j 为 0 时直接进入处理分支。

- `++top`：先加一，再使用新值。
- `top++`：先使用旧值，再加一。
- `=` 是赋值，`==` 是比较；条件里写错后会改变变量。
- `i < n` 不包括 n，`i <= n` 包括 n；数组是否有效取决于本章的存储约定。

### 8. 递归先只接受一个小约定

“函数接到一棵子树，就完成同样的任务”。写递归分三步：空结构怎么结束；当前结点做什么；对子结构调用自己。调用返回后，会接着执行下一行，不是从程序头重新开始。

补充例子：`Depth(T)` 在空树返回 0；其他情况分别问左右子树有多高，再把较大值加一。写代码时不需要手工展开整棵树，但学习时要亲自展开三结点小树。

### 9. 怎样使用后面的完整程序

每个 `.cpp` 都独立，有自己的 `main`。**一次编译一个文件**，不要把 17 个文件一起链接成一个程序，也不要把同名结构体和函数乱粘到一起。

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic .\code\01_sequence_list.cpp -o .\demo.exe
.\demo.exe
```

命令在本教程目录执行。`code` 是该目录内的配套源码文件夹；若用 IDE，就新建 C++ 源文件，放入对应完整代码并编译运行。测试入口用 `assert` 检查预期结果；保留默认断言，不要开启 `NDEBUG`。部分测试调用放在断言中，关闭断言会跳过这些操作。

验证代码用到的 `vector/set/mt19937` 主要帮助自动检查，不要求初学时背诵。先看 `main` 上方的算法，再用 `main` 知道怎样调用。`std::queue/std::stack` 出现在树和图的辅助容器处，作用相当于前面已亲手实现过的入队出队、进栈出栈。

每个算法按这个顺序练：**画存储图 → 说清参数与返回值 → 写空/满/越界判断 → 写一次核心操作 → 加循环或递归 → 用小例子追变量 → 检查边界**。先能解释每行，再尝试遮住代码独立写。

### 10. 后半本补充代码的语法小字典

这些属于模型补充的程序组织或验证语法，不是新的数据结构原理。

| 写法 | 怎么读 |
| --- | --- |
| `std::vector<int> v(n,0)` | 可以按下标访问的动态数组，初始n个0；`push_back(x)`在末尾加一个值 |
| `v.size()/v.empty()` | 当前元素数/是否为空；begin和end描述遍历范围，end不指实际元素 |
| `std::string s; s += c;` | 字符串末尾追加字符；s[i]从下标0开始 |
| `auto p = ...` | 编译器按右侧推断p的类型，不改变算法执行步骤 |
| `for(int x : v)` | 按v中顺序逐个取值给x；`int &x`表示直接修改其中的元素 |
| `condition ? a : b` | 条件真取a，否则取b |
| `const MGraph &G` | 通过引用读取G，避免复制整个矩阵，并禁止此接口直接改G |
| `Node{key,1,nullptr,nullptr}` | 按成员声明次序设置初值；空花括号通常把数值/指针成员初始化为0/空 |
| `class BTree`、`public:` | 把根和相关函数装进一个类型，public下面是可从外部调用的入口 |
| `template<int M>` | 让整数M成为编译时配置；`BTree<5>`创建5阶这一版类型 |
| `static_assert(M>=3)` | 编译时检查M合法；与运行时assert不同 |
| `~BTree()` | 对象结束使用时自动调用的清理函数，负责释放树 |
| `throw` 与 `try/catch` | 发现不满足接口条件时报告异常；catch处理后可重新抛出 |
| `[&](int v){...}` | 能使用外层变量的匿名函数；图的邻接表DFS用它简化局部递归，普通矩阵DFS仍是常规函数 |

`std::queue` 的push/front/pop对应入队、读队首、移除队首；`std::stack` 的push/top/pop对应进栈、读栈顶、移除栈顶。它们的pop不返回元素，先读取再pop。

---

<a id="chapter-01"></a>

# 01 顺序表

## [用户材料] 本章课件与代码来源

《2.2.1_顺序表的定义.pdf》，PDF 第 4、8-10 页。

《2.2.2_1_顺序表的插入删除.pdf》，PDF 第 5、8 页。

《2.2.2_2_顺序表的查找.pdf》，PDF 第 3、11 页。

## 模型讲解

### 1. 先定义，再初始化

本章先学数组、结构体和引用。顺序表把元素连续存放；`data` 放内容，`length` 记录已使用的元素数。**容量**是最多能放几个，**长度**是现在放了几个。

讲义先讲静态分配 `SqList`，再讲动态分配 `SeqList`，最后说明随机访问、扩容和插删的代价；本章沿用这个顺序。静态表的初始化只要 `L.length=0`。不必把数组清零：`length` 之外的单元不是有效元素，但也不能把那些未初始化内容拿来读取。

### 2. 按位序插入 ListInsert：先腾地方

函数要完成：在第 i 个位置放 e，原来的第 i 个及以后元素后移，返回是否成功。

1. 写合法位序 `1 <= i <= length+1`。空表也可以插入第 1 个，尾插允许 `length+1`。
2. 写容量检查 `length < MaxSize`。否则没有腾挪后的落脚位置。
3. 从后向前移动。最后一个有效下标是 `length-1`，先复制到 `data[length]`，再继续前一个，避免覆盖尚未搬走的内容。
4. 将 `e` 写入 `data[i-1]`，长度加一，返回 true。

补充例子：`[10,20,30]`，在第 2 位插 15。图和表都按下标从小到大排列；`_` 表示尚未使用位置。

| 执行步骤 | data[0..3] | 为什么 |
| --- | --- | --- |
| 初态 length=3 | 10,20,30,_ | 有 3 个有效元素 |
| j=3：data[3]=data[2] | 10,20,30,30 | 先保住末尾 30 |
| j=2：data[2]=data[1] | 10,20,20,30 | 再搬走 20 |
| data[1]=15，length=4 | 10,15,20,30 | 空位填入新值 |

`j` 在这里是**目标下标**，从 `length` 到 `i`，所以循环写 `j>=i`。如果从前往后搬，第一个被覆盖的值会被重复复制到后面，原数据丢失。

### 3. 按位序删除 ListDelete：先保存，再填洞

1. 有效范围改为 `1 <= i <= length`。删除不能指向表尾后的空位置。
2. `e=data[i-1]`，先保存被删值。
3. 从前向后，把下标 i 到 `length-1` 的元素依次复制到前一格：`data[j-1]=data[j]`。
4. 长度减一。数组末尾可能残留旧值，但它已不属于有效表。

补充例子：从 `[10,15,20,30]` 删除第 2 位：先 `e=15`，再 `20→下标1`，再 `30→下标2`，最后长度从 4 变 3。若先减长度再照原循环搬，会少搬一个元素。

### 4. 两种查找不是同一个返回值

- `GetElem(L,i)`：已经知道位序，直接返回 `data[i-1]` 的内容；课件接口预设位序有效。程序用断言提醒这个前提。
- `LocateElem(L,e)`：知道内容 e，从头比较，遇到相等的 `data[i]` 就返回**位序 i+1**；找不到返回 0。

写按值查找时，循环下标 i 从 0 开始，到 `i<length` 停止。不能把返回的 i+1 当数组下标再次直接访问。

### 5. 动态表扩容 IncreaseSize：换房子，搬数据

动态表的 `data` 是地址变量，数组空间另行申请。讲义的过程是：保存旧地址 p → 申请更大的连续空间 → 复制有效元素 → 更新容量 → 释放旧空间。

```text
扩容前：L.data ──> [10][20][30]...[容量10]
扩容后：L.data ──> [10][20][30]........[容量15]
           p   ──> 旧空间，复制完成后释放
```

实现中先用 q 接新地址，成功后才改 `L.data`；这项补充保证申请失败时旧数据仍可使用。`length` 不变，因为扩容没有新增逻辑元素。`IncreaseSize(D,5)` 是增加 5 个位置，不是把总容量设为 5。

### 6. 自己复写时的检查与复杂度

先写定义和初始化；只实现尾插跑通，再推广任意位序；接着实现删除、查找，最后扩容。插删最坏 O(n)，直接取元素 O(1)，按值查找 O(n)，扩容复制有效元素 O(n)。这些循环只用常数个辅助变量；扩容时额外申请的新数组为 O(n) 量级空间，不能把它算作 O(1)。

检查空表第 1 位插入、尾插、满表、删除首尾、非法位序、找不到元素。不要把第七章顺序查找的“下标/-1”返回约定移到这里。

## 完整代码与运行入口

独立源码：[01_sequence_list.cpp](../code/01_sequence_list.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
const int MaxSize = 10;
const int InitSize = 10;

typedef struct {
    ElemType data[MaxSize];
    int length;
} SqList;

void InitList(SqList &L) { L.length = 0; }

bool ListInsert(SqList &L, int i, ElemType e) {
    if (i < 1 || i > L.length + 1) return false;
    if (L.length >= MaxSize) return false;
    for (int j = L.length; j >= i; --j)
        L.data[j] = L.data[j - 1];
    L.data[i - 1] = e;
    ++L.length;
    return true;
}

bool ListDelete(SqList &L, int i, ElemType &e) {
    if (i < 1 || i > L.length) return false;
    e = L.data[i - 1];
    for (int j = i; j < L.length; ++j)
        L.data[j - 1] = L.data[j];
    --L.length;
    return true;
}

ElemType GetElem(SqList L, int i) {
    // 讲义接口：调用者保证 1 <= i <= length。
    assert(i >= 1 && i <= L.length);
    return L.data[i - 1];
}

int LocateElem(SqList L, ElemType e) {
    for (int i = 0; i < L.length; ++i)
        if (L.data[i] == e) return i + 1;
    return 0;
}

typedef struct {
    ElemType *data;
    int MaxSize;
    int length;
} SeqList;

bool InitList(SeqList &L) {
    L.data = (ElemType *)std::malloc(InitSize * sizeof(ElemType));
    L.length = 0;
    L.MaxSize = L.data ? InitSize : 0;
    return L.data != nullptr;
}

bool IncreaseSize(SeqList &L, int len) {
    if (len <= 0) return false;
    ElemType *p = L.data;
    ElemType *q = (ElemType *)std::malloc((L.MaxSize + len) * sizeof(ElemType));
    if (!q) return false; // 补充：失败时保留原表。
    for (int i = 0; i < L.length; ++i) q[i] = p[i];
    L.data = q;
    L.MaxSize += len;
    std::free(p);
    return true;
}

void DestroyList(SeqList &L) {
    std::free(L.data);
    L.data = nullptr;
    L.length = L.MaxSize = 0;
}

int main() {
    SqList L;
    InitList(L);
    assert(ListInsert(L, 1, 10));
    assert(ListInsert(L, 2, 30));
    assert(ListInsert(L, 2, 20));
    assert(GetElem(L, 2) == 20 && LocateElem(L, 30) == 3);
    int e;
    assert(!ListDelete(L, 0, e));
    assert(ListDelete(L, 2, e) && e == 20);
    assert(!ListInsert(L, 4, 99));
    for (int i = L.length; i < MaxSize; ++i) assert(ListInsert(L, L.length + 1, i));
    assert(!ListInsert(L, 1, 99));
    SeqList D;
    assert(InitList(D));
    D.data[0] = 42;
    D.length = 1;
    assert(IncreaseSize(D, 5) && D.MaxSize == 15 && D.data[0] == 42);
    DestroyList(D);
    std::cout << "sequence list: OK\n";
}
```

---

<a id="chapter-02"></a>

# 02 单链表

## [用户材料] 本章课件与代码来源

《2.3.1_单链表的定义.pdf》，PDF 第 5、7 页。

《2.3.2_1_单链表的插入删除.pdf》，PDF 第 9、12、15、18、20、22 页。

《2.3.2_2_单链表的查找.pdf》，PDF 第 3、9 页。

《2.3.2_3_单链表的建立.pdf》，PDF 第 3、6、8 页。

## 模型讲解

### 1. 先把三个对象分清

`LNode` 是一个结点，包含 `data` 和 `next`；`LinkList` 是 `LNode*` 的别名；变量 L 是入口地址。带头链表有一个不存有效元素的头结点，编号为 0，`L->next` 才是第 1 个数据结点。

```text
L → [头|next] → [10|next] → [20|nullptr]
       编号0       位序1          位序2
```

不带头链表中 `L` 直接指第 1 个数据结点。这里两套代码分别命名，不能把一种初始化与另一种插删混用。

### 2. 初始化与查找：先会走，再会改

初始化申请头结点，判断申请是否成功，把 `L->next` 设为空。空表不是 L 为空，而是 L 后面没有数据结点。

`GetElem(L,i)` 的写法按“当前位置 p、当前编号 j”推出来：从 `p=L,j=0` 开始；只要 p 非空且 `j<i`，就走到 `p->next` 并把 j 加一。结束时 p 可能是第 i 个结点，也可能为空。i=0 返回头结点，这是实现插删很有用的约定。

`LocateElem(L,e)` 从 `L->next` 开始，只在 p 非空且数据不等于 e 时继续走；返回地址。`Length` 同样走一遍，但每遇一个数据结点就计数。三者都不是数组的 O(1) 跳转，最坏 O(n)。

### 3. 在 p 后插入：两条指针赋值顺序从图推

先申请 s 并写入 e。接线顺序如下，图中的横向顺序表示链的逻辑顺序，不是内存地址顺序。

```text
原来：p → q → ...
第一步：s->next = p->next     s → q
第二步：p->next = s          p → s → q
```

先保存旧后继，才可以覆盖 p 的后继。反过来会得到 `s->next=s`，q 后面的链也失去入口。这就是 `InsertNextNode` 的两行核心；p 为空必须拒绝。

按位序插入第 i 个：先用 `GetElem(L,i-1)` 找前驱，再调用后插。第 1 位的前驱正好是头结点，所以带头写法不需要额外处理第 1 位。合法插入范围最终由“前驱是否能找到”判断，尾部也能插。

### 4. 不带头时，第 1 位为什么单独写

没有“第 0 个头结点”，第 1 位插入要 `s->next=L; L=s;`。这改变入口 L，所以参数必须让调用者看到变化。i>1 时，从第 1 个结点开始找 i-1，再做后插。

删除第 1 位也类似：保存旧入口 q → 用 L 指向下一结点 → 取走 q 的内容 → 释放 q。完整代码中的 `InsertNoHead/DeleteNoHead` 是分开命名的补充接口。

### 5. 在给定 p 前插入：讲义的数据交换法

如果只给 p，不给前驱，就不能直接改“前驱的 next”。讲义的办法：把新结点 s 接到 p 后面，再交换 p 与 s 的数据。逻辑序列上新数据就在旧数据前面了。

```text
原来：p:[10] → [20]
后插：p:[10] → s:[7] → [20]
交换：p:[7]  → s:[10] → [20]
```

这保持的是**数据顺序**，没有保持“原来 10 一直住在 p 地址”这个身份。若其他地方把地址当成固定对象身份，就不能直接套此技巧。传入的 s 必须是尚未入链的新结点，不能把链上已有结点再接进来。

### 6. 按位序删除：要改的是前驱的连接

1. 找第 i-1 个结点 p；p 不存在则失败。
2. 检查 `p->next`，不存在表示没有第 i 个元素。
3. 令 `q=p->next`，保存 `e=q->data`。
4. `p->next=q->next` 让链跳过 q。
5. `free(q)`，之后不再读取 q。

```text
删除前：p → q → r
删除后：p ───→ r     q 的空间释放
```

只给 p 的 `DeleteNode(p)` 又是覆盖技巧：复制后继数据进 p，再删除后继。**p 是尾结点时不能这么删**。讲义第 22 页只检查了 p，补全程序还检查 `p->next`，防止对空后继解引用。它同样不保持结点身份。

### 7. 尾插建表与头插建表，逐轮追入口

讲义用输入值 9999 表示结束；9999 不入表。完整程序把 `scanf` 换为 `std::cin`，并补了输入结束处理，算法步骤不变。这两个建表函数用于**创建新表**，不要直接覆盖一个尚未销毁的旧表。

尾插：初始化头结点 → `r=L` → 每次把 x 接在 r 后面 → `r=r->next`。r 始终是当前尾结点；这让每次插入 O(1)，建 n 个结点总 O(n)。

头插：每次都插在 L 后面。补充输入 `10 16 27 9999` 的结果：

| 已处理输入 | 尾插得到的数据顺序 | 头插得到的数据顺序 |
| --- | --- | --- |
| 10 | 10 | 10 |
| 16 | 10→16 | 16→10 |
| 27 | 10→16→27 | 27→16→10 |

头插不是把 L 改成新数据结点，带头模式中 L 一直指向头结点。它与逆置相通，但“新建逆序表”和“在原结点上原地逆置”不是同一个接口。

### 8. 从零复写顺序与检查

先定义结点 → 初始化 → 按位查找 → 后插 → 按位插 → 按位删 → 两种建表；再理解前插/指定结点删除的技巧。销毁时每次先保存下一入口，再释放当前结点；不得释放后再读 `p->next`。

已知前驱的接线 O(1)；按位序插删需要找前驱，最坏 O(n)。空链、仅一个元素、插删第一个和最后一个、越界、指定尾结点删除，都要检查。

## 完整代码与运行入口

独立源码：[02_linked_list.cpp](../code/02_linked_list.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

bool InitList(LinkList &L) {
    L = (LNode *)std::malloc(sizeof(LNode));
    if (!L) return false;
    L->next = nullptr;
    return true;
}

LNode *GetElem(LinkList L, int i) {
    if (i < 0) return nullptr;
    LNode *p = L;
    int j = 0; // 头结点编号 0。
    while (p != nullptr && j < i) {
        p = p->next;
        ++j;
    }
    return p;
}

LNode *LocateElem(LinkList L, ElemType e) {
    LNode *p = L->next;
    while (p != nullptr && p->data != e) p = p->next;
    return p;
}

int Length(LinkList L) {
    int len = 0;
    for (LNode *p = L->next; p != nullptr; p = p->next) ++len;
    return len;
}

bool InsertNextNode(LNode *p, ElemType e) {
    if (!p) return false;
    LNode *s = (LNode *)std::malloc(sizeof(LNode));
    if (!s) return false;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

bool ListInsert(LinkList &L, int i, ElemType e) {
    if (i < 1) return false;
    LNode *p = GetElem(L, i - 1);
    return InsertNextNode(p, e);
}

bool InsertPriorNode(LNode *p, LNode *s) {
    // s 是新申请且尚未入链的结点；p 必须是数据结点。
    if (!p || !s || p == s) return false;
    s->next = p->next;
    p->next = s;
    ElemType temp = p->data;
    p->data = s->data;
    s->data = temp;
    return true;
}

bool ListDelete(LinkList &L, int i, ElemType &e) {
    if (i < 1) return false;
    LNode *p = GetElem(L, i - 1);
    if (!p || !p->next) return false;
    LNode *q = p->next;
    e = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

bool DeleteNode(LNode *p) {
    // 数据覆盖法：不能处理尾结点，也不保持结点身份。
    if (!p || !p->next) return false;
    LNode *q = p->next;
    p->data = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

LinkList List_TailInsert(LinkList &L) {
    if (!InitList(L)) return nullptr;
    LNode *r = L;
    int x;
    while (std::cin >> x && x != 9999) {
        if (!InsertNextNode(r, x)) return L;
        r = r->next;
    }
    return L;
}

LinkList List_HeadInsert(LinkList &L) {
    if (!InitList(L)) return nullptr;
    int x;
    while (std::cin >> x && x != 9999)
        if (!InsertNextNode(L, x)) break;
    return L;
}

bool InsertNoHead(LinkList &L, int i, ElemType e) {
    if (i < 1) return false;
    if (i == 1) {
        LNode *s = (LNode *)std::malloc(sizeof(LNode));
        if (!s) return false;
        s->data = e;
        s->next = L;
        L = s;
        return true;
    }
    LNode *p = L;
    int j = 1;
    while (p && j < i - 1) { p = p->next; ++j; }
    return InsertNextNode(p, e);
}

bool DeleteNoHead(LinkList &L, int i, ElemType &e) {
    if (i < 1 || !L) return false;
    if (i == 1) {
        LNode *q = L;
        e = q->data;
        L = q->next;
        std::free(q);
        return true;
    }
    LNode *p = L;
    for (int j = 1; p && j < i - 1; ++j) p = p->next;
    if (!p || !p->next) return false;
    LNode *q = p->next;
    e = q->data;
    p->next = q->next;
    std::free(q);
    return true;
}

void DestroyList(LinkList &L) {
    // 带头/不带头的非循环链表均可：把所有结点释放。
    while (L) { LNode *p = L; L = L->next; std::free(p); }
}

int main() {
    LinkList L;
    assert(InitList(L));
    assert(ListInsert(L, 1, 10) && ListInsert(L, 2, 30));
    assert(ListInsert(L, 2, 20));
    assert(Length(L) == 3 && LocateElem(L, 20) == GetElem(L, 2));
    assert(GetElem(L, 0) == L && !GetElem(L, 4));
    int e;
    assert(ListDelete(L, 3, e) && e == 30);
    assert(!DeleteNode(GetElem(L, 2)));
    assert(DeleteNode(GetElem(L, 1)) && GetElem(L, 1)->data == 20);
    DestroyList(L);
    LinkList H = nullptr;
    assert(InsertNoHead(H, 1, 7) && InsertNoHead(H, 1, 6));
    assert(DeleteNoHead(H, 1, e) && e == 6);
    DestroyList(H);
    std::cout << "linked list: OK\n";
}
```

---

<a id="chapter-03"></a>

# 03 双链表循环链表与静态链表

## [用户材料] 本章课件与代码来源

《2.3.3_双链表.pdf》，PDF 第 5、7-8 页。

《2.3.4_循环链表.pdf》，PDF 第 4、8-10 页。

《2.3.5_静态链表.pdf》，PDF 第 4、7-8 页。

## 模型讲解

### 1. 双链表：多维护一条往前的连接

`prior` 保存前驱地址，`next` 保存后继地址。普通带头双链表的头结点 prior 为空，尾结点 next 为空。下面先按课件讲插入，再讲删除，最后推广循环形式。

在 p 后插入已申请的新结点 s，原后继记作 q：

```text
原来：p ⇄ q
目标：p ⇄ s ⇄ q
```

1. `s->next=p->next`：s 先记住 q。
2. 若 q 存在，`q->prior=s`：修复右侧返回连接。
3. `s->prior=p`：修复 s 的左侧连接。
4. `p->next=s`：最后把 p 接到 s。

为什么第二步要判空？当 p 本来是尾结点，没有 q，`p->next->prior` 会非法访问。四条连接可以按依赖关系调整部分顺序，但不能先丢掉旧后继。

### 2. 双链表删除与遍历

删除 p 的后继 q：先检查 p 和 q → `p->next=q->next` → 若 q 的后继存在，把其 prior 改为 p → 释放 q。课件用这套逻辑循环删除头结点之后的结点，最后再释放头结点。

遍历时向后写 `p=p->next`，向前写 `p=p->prior`；普通表以空指针结束。若调用“删除后继”，不要误把参数 p 当成被删除的 q。

### 3. 循环单链表：结束标志改了

课件初始化 `L->next=L`；非空时最后结点指回 L。链的逻辑顺序如下：

```text
L:[头] → [10] → [20] ┐
  ↑_________________|
```

空表：`L->next==L`。尾结点：`p->next==L`。遍历从 `p=L->next` 开始，循环条件改为 `p!=L`；不能再等到 `p==nullptr`，否则会无限转圈。

插入仍是单链表两次接线。删除后继前要确认 `p->next != L`，因为头结点不属于可删数据。保留尾指针可在 O(1) 找到它的后继即头结点；仅有头指针找尾仍要走一遍。

### 4. 循环双链表：空表也形成闭环

初始化 `L->next=L; L->prior=L;`。任何数据结点的前后都有结点，因此插入和删除的数据连接无需为“空后继”另写分支，但仍必须阻止把头结点当成普通元素删除。

补充推演：空表插 s 时，旧后继就是 L；执行普通双链后插的四步后得到 `L.next=s,L.prior=s,s.prior=L,s.next=L`。删除 s 又恢复 L 两个方向指向自己。

完整代码复用普通双链接线函数，并用 `DoubleCircleDelete` 保护头结点。**销毁循环表不能调用普通表的“直到 nullptr”销毁函数**，先删完数据结点，再释放头结点。

### 5. 静态链表：用数组下标代替地址

课件先定义 `data+next`，再约定数组第 0 格是头结点、`-1` 是链尾、其他空闲格的 next 可设为 `-2`。这些是当前讲义实现约定，不是所有静态链表都必须如此。

```text
物理下标：  0       1       2       3
内容：    [头,3]  [20,-1] [闲,-2] [10,1]
逻辑链：  0 → 3 → 1 → -1       即 10→20
```

补充完整实现按讲义的空闲标记做：

1. 初始化：头格 next=-1，其余 next=-2。
2. 查第 i-1 个前驱：从下标 p=0 开始，反复 `p=a[p].next`。
3. 插入：扫描一个 next=-2 的空格 s；填 data；`a[s].next=a[p].next; a[p].next=s`。
4. 删除：q 为前驱保存的后继下标；前驱跳过 q；q.next=-2，允许以后重新分配。

这是把指针链表的箭头改成整数索引；逻辑顺序不会因为存放在数组里就自动等于下标顺序。容量 10 中头格占一个位置，最多 9 个数据结点。

### 6. 复杂度与最早易错点

普通/循环双链在已知操作位置时接线 O(1)；找位序 O(n)。本例静态链表还要线性扫描空闲格，插入最坏 O(MaxSize+n)，不能笼统声称分配 O(1)。可另用空闲链改进，但这里沿用课件标记法。

复写时分别检查：普通表尾插是否判空、循环表是否用头结点作终止、静态表是否把“空闲 -2”和“链尾 -1”区分。不要把一个结构的结束标志套给另一个。

## 完整代码与运行入口

独立源码：[03_other_lists.cpp](../code/03_other_lists.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
typedef struct DNode {
    int data;
    struct DNode *prior, *next;
} DNode, *DLinklist;

bool InitDLinkList(DLinklist &L) {
    L = (DNode *)std::malloc(sizeof(DNode));
    if (!L) return false;
    L->prior = L->next = nullptr;
    return true;
}
bool InsertNextDNode(DNode *p, DNode *s) {
    // s 为尚未入链的新结点。
    if (!p || !s || p == s) return false;
    s->next = p->next;
    if (p->next) p->next->prior = s;
    s->prior = p;
    p->next = s;
    return true;
}
bool DeleteNextDNode(DNode *p) {
    if (!p || !p->next) return false;
    DNode *q = p->next;
    p->next = q->next;
    if (q->next) q->next->prior = p;
    std::free(q);
    return true;
}
void DestroyDList(DLinklist &L) {
    while (L) { DNode *p = L; L = L->next; std::free(p); }
}

struct CNode { int data; CNode *next; };
bool InitCircle(CNode *&L) {
    L = (CNode *)std::malloc(sizeof(CNode));
    if (!L) return false;
    L->next = L;
    return true;
}
bool CircleInsert(CNode *p, int e) {
    CNode *s = (CNode *)std::malloc(sizeof(CNode));
    if (!s) return false;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}
bool CircleDelete(CNode *L, CNode *p) {
    if (p->next == L) return false; // 不删除头结点。
    CNode *q = p->next;
    p->next = q->next;
    std::free(q);
    return true;
}
void DestroyCircle(CNode *&L) {
    while (L->next != L) CircleDelete(L, L);
    std::free(L);
    L = nullptr;
}
bool InitDoubleCircle(DLinklist &L) {
    if (!InitDLinkList(L)) return false;
    L->next = L->prior = L;
    return true;
}
bool DoubleCircleDelete(DNode *L, DNode *p) {
    if (p->next == L) return false;
    return DeleteNextDNode(p);
}
void DestroyDoubleCircle(DLinklist &L) {
    while (L->next != L) DoubleCircleDelete(L, L);
    std::free(L);
    L = nullptr;
}

const int MaxSize = 10;
typedef struct { int data; int next; } SLinkList[MaxSize];
void InitStatic(SLinkList a) {
    a[0].next = -1;
    for (int i = 1; i < MaxSize; ++i) a[i].next = -2;
}
bool StaticInsert(SLinkList a, int i, int e) {
    if (i < 1) return false;
    int p = 0;
    for (int j = 0; j < i - 1; ++j) {
        p = a[p].next;
        if (p == -1) return false;
    }
    int s = 1;
    while (s < MaxSize && a[s].next != -2) ++s;
    if (s == MaxSize) return false;
    a[s].data = e;
    a[s].next = a[p].next;
    a[p].next = s;
    return true;
}
bool StaticDelete(SLinkList a, int i, int &e) {
    if (i < 1) return false;
    int p = 0;
    for (int j = 0; j < i - 1; ++j) {
        p = a[p].next;
        if (p == -1) return false;
    }
    int q = a[p].next;
    if (q == -1) return false;
    e = a[q].data;
    a[p].next = a[q].next;
    a[q].next = -2;
    return true;
}
int main() {
    DLinklist L;
    assert(InitDLinkList(L));
    DNode *s = (DNode *)std::malloc(sizeof(DNode));
    assert(s); s->data = 3;
    assert(InsertNextDNode(L, s) && s->prior == L);
    assert(DeleteNextDNode(L) && L->next == nullptr);
    DestroyDList(L);
    CNode *C;
    assert(InitCircle(C) && C->next == C);
    assert(CircleInsert(C, 1) && CircleDelete(C, C));
    assert(!CircleDelete(C, C)); DestroyCircle(C);
    assert(InitDoubleCircle(L));
    s = (DNode *)std::malloc(sizeof(DNode)); assert(s); s->data = 9;
    assert(InsertNextDNode(L, s) && L->prior == s);
    assert(DoubleCircleDelete(L, L) && L->prior == L);
    DestroyDoubleCircle(L);
    SLinkList a; InitStatic(a);
    assert(StaticInsert(a, 1, 8) && StaticInsert(a, 1, 7));
    int e; assert(StaticDelete(a, 2, e) && e == 8);
    assert(StaticInsert(a, 2, 9)); // 重用释放的槽位。
    std::cout << "other lists: OK\n";
}
```

---

<a id="chapter-04"></a>

# 04 栈

## [用户材料] 本章课件与代码来源

《3.1.2_栈的顺序存储实现.pdf》，PDF 第 3-11 页。

《3.1.3_栈的链式存储实现.pdf》，PDF 第 3-4 页。

## 模型讲解

### 1. 先确定栈顶含义，再写进出栈

栈只允许在一端插入删除，后进先出。课件先用顺序栈，再介绍另一种 top 约定及共享栈，最后把链栈联系到头插头删。

主版本规定 `top` 指向**当前栈顶元素下标**。空栈 top=-1，因为还没有下标 0 的有效元素；满栈 top=MaxSize-1。

### 2. 初始化、判空、Push、Pop、GetTop

先写 `InitStack: top=-1` 和 `StackEmpty: top==-1`。Push 的目标是把新值放在旧栈顶的下一格：判满 → top 加一 → 写 data[top]。这解释了 `data[++top]=x`，而不是孤立背诵加号位置。

Pop 的目标是把**现在的**栈顶带出去，再移走栈顶位置：判空 → `x=data[top]` → top 减一。可缩写为 `x=data[top--]`。GetTop 只读值，不改 top。

补充推演，数组按下标从小到大、即栈底到栈顶排列：

| 操作 | 有效内容 | top | 带出值 |
| --- | --- | --- | --- |
| 初始化 | 空 | -1 | 无 |
| Push(5) | 5 | 0 | 无 |
| Push(8) | 5,8 | 1 | 无 |
| GetTop | 5,8 | 1 | 8 |
| Pop | 5 | 0 | 8 |

若在 Pop 中先 `--top` 再读，会漏掉原栈顶；若在 Push 中使用旧 top，空栈第一次就写到 -1 位置。

### 3. 课件另一种约定不要混写

若 top 指向**下一空位置**，初始化 top=0，满为 top=MaxSize；进栈 `data[top++]=x`，出栈 `x=data[--top]`。两套写法都成立，区别由 top 的含义决定。本文件主版本只采用“指向已有栈顶”这一套。

### 4. 共享栈：从两端向中间长

初始化 `top0=-1, top1=MaxSize`；0 号栈从低下标增长，1 号栈从高下标减小。

```text
下标递增 →
[0号栈底 ... top0] [空闲位置] [top1 ... 1号栈底]
```

两边栈顶挨住时没有空位：`top0+1==top1`。0 号 Push 用 ++top0，1 号 Push 用 --top1；各自 Pop 反向退回。程序里的 which 是选择哪一个栈，不是元素下标。

课件给出结构、初始化和判满；Push/Pop 为按这些规则补充的完整接口。共享可以利用另一栈未用空间，但总容量仍有限。单侧空和整体满是不同判断。

### 5. 链栈：复用单链表的头插头删

这里沿用课件联系的带头版本。栈顶是头结点后的第一个数据结点；Push 把新结点插在头后，Pop 删除头后结点。L 一直指向头结点，不随数据进出改变。

补充例子：先压 5 再压 8，得到 `头→8→5→空`，弹出 8。若把新元素尾插，却仍从头删，就变成队列顺序了。

### 6. 一个应用：括号匹配

本节是模型补充。左括号入栈，遇到右括号时拿最近的左括号匹配；提前遇到空栈、类型不符、处理完还剩左括号，任一情形都失败。`([)]` 中第一个右括号 `)` 遇到栈顶 `[`，因此失败，不能只统计左右数量。

顺序栈/共享栈操作 O(1)，链栈的头插头删 O(1)，括号匹配 n 个字符 O(n)，辅助栈最坏 O(n)。递归的函数调用栈也遵循后进先出，后续树遍历会用到。

## 完整代码与运行入口

独立源码：[04_stack.cpp](../code/04_stack.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
using ElemType = int;
const int MaxSize = 10;
typedef struct { ElemType data[MaxSize]; int top; } SqStack;
void InitStack(SqStack &S) { S.top = -1; }
bool StackEmpty(SqStack S) { return S.top == -1; }
bool Push(SqStack &S, ElemType x) {
    if (S.top == MaxSize - 1) return false;
    S.data[++S.top] = x;
    return true;
}
bool Pop(SqStack &S, ElemType &x) {
    if (S.top == -1) return false;
    x = S.data[S.top--];
    return true;
}
bool GetTop(SqStack S, ElemType &x) {
    if (S.top == -1) return false;
    x = S.data[S.top];
    return true;
}
typedef struct { ElemType data[MaxSize]; int top0, top1; } ShStack;
void InitStack(ShStack &S) { S.top0 = -1; S.top1 = MaxSize; }
bool Push(ShStack &S, int which, ElemType x) {
    if (which != 0 && which != 1) return false;
    if (S.top0 + 1 == S.top1) return false;
    if (which == 0) S.data[++S.top0] = x;
    else S.data[--S.top1] = x;
    return true;
}
bool Pop(ShStack &S, int which, ElemType &x) {
    if (which == 0 && S.top0 != -1) { x = S.data[S.top0--]; return true; }
    if (which == 1 && S.top1 != MaxSize) { x = S.data[S.top1++]; return true; }
    return false;
}
struct StackNode { ElemType data; StackNode *next; };
using LinkStack = StackNode *; // 带头结点，进出都在头结点之后。
bool InitStack(LinkStack &S) {
    S = (StackNode *)std::malloc(sizeof(StackNode));
    if (!S) return false;
    S->next = nullptr;
    return true;
}
bool Push(LinkStack S, ElemType x) {
    StackNode *p = (StackNode *)std::malloc(sizeof(StackNode));
    if (!p) return false;
    p->data = x;
    p->next = S->next;
    S->next = p;
    return true;
}
bool Pop(LinkStack S, ElemType &x) {
    if (!S->next) return false;
    StackNode *p = S->next;
    x = p->data;
    S->next = p->next;
    std::free(p);
    return true;
}
void DestroyStack(LinkStack &S) {
    while (S) { auto p = S; S = S->next; std::free(p); }
}
bool BracketCheck(const std::string &s) {
    // 应用补充：用链栈避免把任意长输入限制在 MaxSize。
    LinkStack S;
    if (!InitStack(S)) return false;
    bool ok = true;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            if (!Push(S, c)) { ok = false; break; }
        } else if (c == ')' || c == ']' || c == '}') {
            int x;
            if (!Pop(S, x) || (c == ')' && x != '(') ||
                (c == ']' && x != '[') || (c == '}' && x != '{')) {
                ok = false;
                break;
            }
        }
    }
    ok = ok && S->next == nullptr;
    DestroyStack(S);
    return ok;
}
int main() {
    SqStack S; InitStack(S); int x;
    assert(!Pop(S, x));
    for (int i = 0; i < MaxSize; ++i) assert(Push(S, i));
    assert(!Push(S, 99) && GetTop(S, x) && x == 9);
    for (int i = 9; i >= 0; --i) assert(Pop(S, x) && x == i);
    ShStack H; InitStack(H);
    assert(Push(H, 0, 1) && Push(H, 1, 2));
    assert(Pop(H, 1, x) && x == 2 && Pop(H, 0, x) && x == 1);
    assert(BracketCheck("{a+[b*(c)]}") && !BracketCheck("([)]"));
    assert(!BracketCheck("(") && !BracketCheck(")"));
    std::cout << "stack: OK\n";
}
```

---

<a id="chapter-05"></a>

# 05 队列

## [用户材料] 本章课件与代码来源

《3.2.2_队列的顺序实现.pdf》，PDF 第 3、7、9、11、13 页。

《3.2.3_队列的链式实现.pdf》，PDF 第 3、5-6、8-9 页。

## 模型讲解

### 1. 先分清队首、队尾位置

队列先进先出，队尾入、队首出。本章顺序队列遵循讲义：front 指向队首元素，rear 指向队尾元素的**下一个待写位置**。初始化两者均为 0。它们存的是下标，不是元素个数。

### 2. 循环队列为什么取模

普通数组走到末尾后，前面可能因出队留下空位。把“加一”改为 `(下标+1)%MaxSize`，即可从最后一格回到第 0 格。这只是逻辑上的环，数组仍然是一段连续空间。

本版本牺牲一个单元区分空与满：

| 问题 | 判断/公式 | 原因 |
| --- | --- | --- |
| 空 | front==rear | 队首追到下一待写位置 |
| 满 | (rear+1)%MaxSize==front | 再走一步就追上队首 |
| 长度 | (rear-front+MaxSize)%MaxSize | 跨过数组末端也能计数 |
| 容量 | MaxSize-1 | 保留一格分辨状态 |

### 3. 入队 EnQueue 和出队 DeQueue

入队：判满 → `data[rear]=x` → rear 循环后移。先写再移，因为 rear 本来已经指着该写的空格。

出队：判空 → `x=data[front]` → front 循环后移。GetHead 只读 front 位置，不移动指针。

补充例子使用容量数组长度 5，按队首到队尾列逻辑内容：

| 操作后的状态 | front | rear | 逻辑队列 |
| --- | --- | --- | --- |
| 初始 | 0 | 0 | 空 |
| 入 10,20,30,40 | 0 | 4 | 10→20→30→40，已满 |
| 出 10,20 | 2 | 4 | 30→40 |
| 入 50 | 2 | 0 | 30→40→50 |
| 入 60 | 2 | 1 | 30→40→50→60，已满 |

此时 rear < front 但队列并不空。直接用 `rear-front` 会得到负数，必须用循环长度公式。

### 4. 讲义中的 size/tag 方案怎样理解

如果另加 size，初始化为 0，成功入队 ++size、出队 --size，空为 0，满为 MaxSize，就能使用所有单元。tag 方案则在 front==rear 时用最后发生的是入队还是出队来区分。这是**另一整套状态约定**，不能只把主版本判满改成 `front==rear` 而不维护额外状态。

完整程序主接口采用牺牲一格；size/tag 只作讲义对照说明。它们都不改变先进先出这一逻辑规则。

### 5. 链队列：尾插头删

带头版本中 front 指头结点，rear 指实际最后结点；空队列时两个指针都指头结点。

```text
front → [头] → [10] → [20] ← rear
```

入队分四步：申请 s → 填 data 并令 s.next 为空 → `rear->next=s` → `rear=s`。这与循环队列 rear 的含义不同，链队列 rear 指现存尾结点，不指空位置。

出队：令 `p=front->next` → 保存数据 → 头结点跳过 p → 若 p 正好是 rear，令 `rear=front` → 释放 p。

最后一个元素出队后，如果不修复 rear，它将指向已释放空间；下一次 `rear->next=s` 会出错。因此“删空后再入一次”是必须检查的边界。

不带头版本初始化两者为空；第一次入队要同时设置 front/rear；最后一个出队后两者恢复空。完整程序用 NoHeadQueue 单独命名，避免误读。

### 6. 双端队列怎样由现有代码扩展

模型补充：沿用循环队列状态，队尾入队和队首出队已经有了；队首入队要先把 front 往前退一格，再写入；队尾出队先把 rear 往前退一格，再读取。向前退写 `(下标-1+MaxSize)%MaxSize`，避免负数取模。

四种基本操作都 O(1)。顺序队列空间固定为 O(MaxSize)，链队列有 n 个数据结点时占 O(n)。本章代码实际检查了跨末端入队、满/空、最后结点出队及再次入队。

## 完整代码与运行入口

独立源码：[05_queue.cpp](../code/05_queue.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
using ElemType = int;
const int MaxSize = 10;
typedef struct { ElemType data[MaxSize]; int front, rear; } SqQueue;
void InitQueue(SqQueue &Q) { Q.front = Q.rear = 0; }
bool IsEmpty(SqQueue Q) { return Q.front == Q.rear; }
bool EnQueue(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxSize == Q.front) return false;
    Q.data[Q.rear] = x;
    Q.rear = (Q.rear + 1) % MaxSize;
    return true;
}
bool DeQueue(SqQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    x = Q.data[Q.front];
    Q.front = (Q.front + 1) % MaxSize;
    return true;
}
bool GetHead(SqQueue Q, ElemType &x) {
    if (IsEmpty(Q)) return false;
    x = Q.data[Q.front];
    return true;
}
int Length(SqQueue Q) { return (Q.rear - Q.front + MaxSize) % MaxSize; }

struct LinkNode { ElemType data; LinkNode *next; };
struct LinkQueue { LinkNode *front, *rear; };
bool InitQueue(LinkQueue &Q) {
    Q.front = Q.rear = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!Q.front) return false;
    Q.front->next = nullptr;
    return true;
}
bool IsEmpty(LinkQueue Q) { return Q.front == Q.rear; }
bool EnQueue(LinkQueue &Q, ElemType x) {
    LinkNode *s = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!s) return false;
    s->data = x;
    s->next = nullptr;
    Q.rear->next = s;
    Q.rear = s;
    return true;
}
bool DeQueue(LinkQueue &Q, ElemType &x) {
    if (Q.front == Q.rear) return false;
    LinkNode *p = Q.front->next;
    x = p->data;
    Q.front->next = p->next;
    if (Q.rear == p) Q.rear = Q.front;
    std::free(p);
    return true;
}
void DestroyQueue(LinkQueue &Q) {
    while (Q.front) { auto p = Q.front; Q.front = p->next; std::free(p); }
    Q.rear = nullptr;
}

// 不带头结点版本，另用类型名防止混淆。
struct NoHeadQueue { LinkNode *front, *rear; };
void InitQueue(NoHeadQueue &Q) { Q.front = Q.rear = nullptr; }
bool EnQueue(NoHeadQueue &Q, ElemType x) {
    LinkNode *s = (LinkNode *)std::malloc(sizeof(LinkNode));
    if (!s) return false;
    s->data = x; s->next = nullptr;
    if (!Q.front) Q.front = Q.rear = s;
    else { Q.rear->next = s; Q.rear = s; }
    return true;
}
bool DeQueue(NoHeadQueue &Q, ElemType &x) {
    if (!Q.front) return false;
    LinkNode *p = Q.front;
    x = p->data;
    Q.front = p->next;
    if (Q.rear == p) Q.rear = nullptr;
    std::free(p);
    return true;
}
// 双端队列补充：仍牺牲一个单元，front 是首元素位置，rear 是下一空位。
bool PushFront(SqQueue &Q, ElemType x) {
    if ((Q.rear + 1) % MaxSize == Q.front) return false;
    Q.front = (Q.front - 1 + MaxSize) % MaxSize;
    Q.data[Q.front] = x;
    return true;
}
bool PopBack(SqQueue &Q, ElemType &x) {
    if (IsEmpty(Q)) return false;
    Q.rear = (Q.rear - 1 + MaxSize) % MaxSize;
    x = Q.data[Q.rear];
    return true;
}
int main() {
    SqQueue Q; InitQueue(Q); int x;
    for (int i = 0; i < 9; ++i) assert(EnQueue(Q, i));
    assert(!EnQueue(Q, 99) && Length(Q) == 9);
    for (int i = 0; i < 5; ++i) assert(DeQueue(Q, x) && x == i);
    for (int i = 9; i < 14; ++i) assert(EnQueue(Q, i));
    for (int i = 5; i < 14; ++i) assert(DeQueue(Q, x) && x == i);
    assert(!DeQueue(Q, x));
    assert(PushFront(Q, 5) && PopBack(Q, x) && x == 5);
    LinkQueue L; assert(InitQueue(L));
    assert(EnQueue(L, 7) && DeQueue(L, x) && x == 7 && L.rear == L.front);
    assert(EnQueue(L, 8) && DeQueue(L, x) && x == 8);
    DestroyQueue(L);
    NoHeadQueue H; InitQueue(H);
    assert(EnQueue(H, 2) && DeQueue(H, x) && !H.rear && !H.front);
    std::cout << "queue: OK\n";
}
```

---

<a id="chapter-06"></a>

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

---

<a id="chapter-07"></a>

# 07 二叉树

## [用户材料] 本章课件与代码来源

《5.2.2 二叉树的存储结构.pdf》，PDF 第 8、10 页。

《5.3.1_1 二叉树的先中后序遍历.pdf》，PDF 第 8-10、21-22 页。

《5.3.1_2 二叉树的层次遍历.pdf》，PDF 第 3 页。

《5.3.1_3 由遍历序列构造二叉树.pdf》，PDF 第 7-12 页。

## 模型讲解

### 1. 结点定义：一个数据、两个孩子地址

二叉树每个结点最多两个孩子，并且左、右位置不同。沿用讲义二叉链表 `data,lchild,rchild`；`BiTree` 是结点指针的别名。空树 `T=nullptr`，不是申请一个数据为 0 的“空结点”。

本章补充小树如下；图中左右就是左、右孩子，无连线的位置表示空子树。

```text
        A
       / \
      B   C
     / \   \
    D   E   F
```

写遍历前先回答：visit 是“处理当前结点数据”，递归是“交给子树去处理”。visit 可以打印、收集、计数，不等于递归本身。代码把 visit 写为把字母追加到 result，方便验证顺序。

### 2. 先序 PreOrder：根、左、右

1. 写 `if(T!=nullptr)`，空树什么也不做。
2. `visit(T)`，先处理自己。
3. `PreOrder(T->lchild)`，完整处理左子树。
4. `PreOrder(T->rchild)`，再完整处理右子树。

补充推演：访问 A → 调左子树 B → 访问 B → D → 空左、空右返回 → E → 回 A → C → F。结果 `ABDECF`。函数从左子树返回后继续执行右子树那一行，不会再访问 A 一次。

### 3. 中序 InOrder：左、根、右

保持空树判断，将 visit 放在两次递归之间。A 的左子树必须全部结束，才访问 A。小树得到 `DBEACF`。不要把“先遍历左边”理解成“只访问左孩子 B”，必须先完成以 B 为根的整棵子树。

### 4. 后序 PostOrder：左、右、根

visit 移到最后。两个孩子的工作都完成才处理当前根，结果 `DEBFCA`。销毁树也适合后序：先释放两棵子树，再释放自己；若先释放根再读它的孩子地址，就是读已释放对象。

课件第 10 页标题说明中把后序函数名写成了 InOrder，代码本身是 PostOrder；这里使用正确名称。

### 5. 高度 treeDepth：把递归返回值接回来

先约定空树高 0、单结点树高 1，这与课件按层数计高一致。分别计算 `l=treeDepth(lchild)`、`r=treeDepth(rchild)`，返回 `max(l,r)+1`。

补充小树：D/E/F 都返回 1，B/C 返回 2，A 返回 3。`+1` 加的是当前这一层。不要把叶结点返回 0 的“按边数计高”版本混到这里。

三种递归遍历和高度均 O(n) 时间，辅助调用栈 O(h)，h 是树高；退化成链时可达到 O(n)。

### 6. 层次遍历 LevelOrder：队列里存结点地址

按课件：初始化辅助队列 → 根入队 → 每次出队一个 p 并 visit → 左孩子存在就入队 → 右孩子存在就入队 → 队空结束。

补充小树的队列状态，下列从**队首到队尾**排列：

| 刚完成的操作 | 队列 | 已访问 |
| --- | --- | --- |
| A 入队 | A | 空 |
| A 出队，B/C 入队 | B,C | A |
| B 出队，D/E 入队 | C,D,E | AB |
| C 出队，F 入队 | D,E,F | ABC |
| 依次出 D/E/F | 空 | ABCDEF |

课件把链队列的数据域改为 `BiTNode*`；完整程序为缩短重复，显式使用同等语义的 `std::queue<BiTree>`。队中是地址，不是把结点连同整棵子树复制进去。另补 `if(!T)return`，避免空根入队后非法读取。

层序 O(n) 时间，队列空间最坏 O(n)。

### 7. 非递归遍历：把系统调用栈写成自己的栈

本节是补充实现，保留同一遍历次序。

中序写法先抓住一个状态：“p 是接下来准备深入的子树；栈保存尚未完成的祖先”。p 非空时压栈并向左；p 为空时弹出最近祖先、访问，再转其右子树。

小树开始 `压A→压B→压D→遇空→弹D访问→D右为空→弹B访问→转E`。这与递归返回的顺序相同。

先序只把 visit 提到“压栈、向左”之前。后序要多记 `last`：栈顶 q 的右子树若存在且还未访问，就转右；否则才访问并弹 q。`last` 保存**最近完成访问的结点地址**，用来确认右子树是否已经完成。

三版都必须用 `p非空 || 栈非空` 作外层条件，仅写 p 非空会在第一次向左走到空时过早停止。时间 O(n)，栈空间 O(h)。

### 8. 从遍历序列建树：先定位根，再分区间

课件第 7-12 页用前序+中序演示；以下 Rebuild 是将该过程编码的补充实现，前提是序列合法且结点标记互不相同。

1. 参数是两段闭区间：前序 `[pl,pr]`，中序 `[il,ir]`。
2. 空区间 `pl>pr` 返回空树。
3. 前序第一个 `pre[pl]` 是根，在中序找到位置 k。
4. 左子树长度 `leftSize=k-il`；前序紧随根的 leftSize 个属于左子树，其余属于右子树。
5. 对两边区间重复这个过程，并把返回的根地址接到 lchild/rchild。

补充例子：`pre=ABDECF,in=DBEACF`；A 在中序下标3，左边3个字符 DBE，因此前序根后3个 BDE 属于左子树。不能在前序中仅凭“字符位置一半”来分左右。

每层线性找根，本实现最坏 O(n²)，调用栈 O(h)；课件的唯一确定结论还需要不重复且合法的标记。另有带 `#` 空树标记的先序建树 Create，这是配套造示例树的方法，不是声称普通前序单独能唯一重建。

### 9. 建议复写次序

结点 → 三种递归遍历 → 高度 → 层序 → 中序非递归 → 前/后序非递归 → 重建。用同一棵小树对照递归与非递归输出；再试空树、仅根、只有左孩子、只有右孩子。

## 完整代码与运行入口

独立源码：[07_binary_tree.cpp](../code/07_binary_tree.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

std::string result;
void visit(BiTree T) { result += T->data; }
void PreOrder(BiTree T) {
    if (T != nullptr) {
        visit(T);
        PreOrder(T->lchild);
        PreOrder(T->rchild);
    }
}
void InOrder(BiTree T) {
    if (T != nullptr) {
        InOrder(T->lchild);
        visit(T);
        InOrder(T->rchild);
    }
}
void PostOrder(BiTree T) {
    if (T != nullptr) {
        PostOrder(T->lchild);
        PostOrder(T->rchild);
        visit(T);
    }
}
int treeDepth(BiTree T) {
    if (!T) return 0;
    int l = treeDepth(T->lchild), r = treeDepth(T->rchild);
    return l > r ? l + 1 : r + 1;
}
void LevelOrder(BiTree T) {
    if (!T) return; // 补充讲义未写的空树保护。
    // queue 只替代前章已写过的辅助队列，遍历步骤与讲义一致。
    std::queue<BiTree> Q;
    Q.push(T);
    while (!Q.empty()) {
        BiTree p = Q.front(); Q.pop();
        visit(p);
        if (p->lchild) Q.push(p->lchild);
        if (p->rchild) Q.push(p->rchild);
    }
}
void InOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        if (p) { S.push(p); p = p->lchild; }
        else {
            p = S.top(); S.pop();
            visit(p);
            p = p->rchild;
        }
    }
}
void PreOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T;
    while (p || !S.empty()) {
        if (p) { visit(p); S.push(p); p = p->lchild; }
        else { p = S.top(); S.pop(); p = p->rchild; }
    }
}
void PostOrderNonrecursive(BiTree T) {
    std::stack<BiTree> S;
    BiTree p = T, last = nullptr;
    while (p || !S.empty()) {
        if (p) { S.push(p); p = p->lchild; }
        else {
            BiTree q = S.top();
            if (q->rchild && last != q->rchild) p = q->rchild;
            else { visit(q); last = q; S.pop(); }
        }
    }
}
void DestroyTree(BiTree &T) {
    if (!T) return;
    DestroyTree(T->lchild);
    DestroyTree(T->rchild);
    delete T;
    T = nullptr;
}
// 补充建树函数：先序字符串中的 # 表示空子树。
BiTree Create(const std::string &s, std::size_t &i) {
    if (i >= s.size()) throw std::invalid_argument("incomplete preorder");
    char c = s[i++];
    if (c == '#') return nullptr;
    BiTree T = new BiTNode{c, nullptr, nullptr};
    try { T->lchild = Create(s, i); T->rchild = Create(s, i); }
    catch (...) { DestroyTree(T); throw; }
    return T;
}
// 先序+中序重建：要求序列合法、结点标记互不相同。
BiTree Rebuild(const std::string &pre, int pl, int pr,
               const std::string &in, int il, int ir) {
    if (pl > pr) return nullptr;
    char root = pre[pl];
    int k = il;
    while (k <= ir && in[k] != root) ++k;
    assert(k <= ir);
    int leftSize = k - il;
    BiTree T = new BiTNode{root, nullptr, nullptr};
    T->lchild = Rebuild(pre, pl + 1, pl + leftSize, in, il, k - 1);
    T->rchild = Rebuild(pre, pl + leftSize + 1, pr, in, k + 1, ir);
    return T;
}
int main() {
    std::size_t i = 0;
    BiTree T = Create("ABD##E##C#F##", i);
    result.clear(); PreOrder(T); assert(result == "ABDECF");
    result.clear(); InOrder(T); assert(result == "DBEACF");
    result.clear(); PostOrder(T); assert(result == "DEBFCA");
    result.clear(); LevelOrder(T); assert(result == "ABCDEF");
    result.clear(); InOrderNonrecursive(T); assert(result == "DBEACF");
    result.clear(); PreOrderNonrecursive(T); assert(result == "ABDECF");
    result.clear(); PostOrderNonrecursive(T); assert(result == "DEBFCA");
    assert(treeDepth(T) == 3 && treeDepth(nullptr) == 0);
    BiTree U = Rebuild("ABDECF", 0, 5, "DBEACF", 0, 5);
    result.clear(); PostOrder(U); assert(result == "DEBFCA");
    result.clear(); LevelOrder(nullptr); assert(result.empty());
    DestroyTree(T); DestroyTree(U);
    std::cout << "binary tree: OK\n";
}
```

---

<a id="chapter-08"></a>

# 08 线索二叉树

## [用户材料] 本章课件与代码来源

《5.3.2_2 二叉树的线索化.pdf》，PDF 第 5、7、11、13 页。

《5.3.2_3 在线索二叉树中找前驱后继.pdf》，PDF 第 4、6 页。

## 模型讲解

### 1. 线索解决的是哪一个问题

普通二叉树只能顺着孩子走，中序遍历中的前驱/后继并不总是自己的直接孩子。利用原来为空的孩子指针保存前驱或后继地址，可以减少寻找时的绕路。

`ltag=0` 表示 lchild 是孩子，`ltag=1` 表示 lchild 是前驱线索；rtag 同理，1 表示后继线索。线索化前所有 tag 初始化为 0。tag 是“怎么解释这个地址”的标志，不是“孩子个数”。

补充三结点树 A 的左右孩子为 B/C；中序顺序 B,A,C，目标线索有 B 的后继指 A，C 的前驱指 A。原来存在的孩子指针不能被覆盖。

### 2. 中序线索化 InThread：多带一个 pre

pre 是“刚刚访问过的结点”，初始为空。遍历到当前 p 时：

1. 先中序处理左子树。
2. 若 p 左孩子为空，令 `p->lchild=pre,ltag=1`，记录 p 的前驱。
3. 若 pre 存在且它的右孩子为空，令 `pre->rchild=p,rtag=1`，记录前驱的后继。
4. `pre=p`，让当前结点成为下一次的前驱。
5. 中序处理右子树。

pre 必须在整个遍历过程中连续更新，引用参数 `ThreadTree &pre` 正是为了把递归调用产生的新前驱带回。若每次只改自己的指针副本，父层会继续用旧 pre，线索连接就错了。

完整程序把第2-4步封装成 ThreadVisit，等价于课件中重复的三段代码。CreateThread 的包装负责把 pre 清空及处理最后一个结点；不能让上一次树的 pre 残留到下一次。

### 3. 为什么先序线索化容易无限递归

先序先访问自己，可能已经把原来为空的 lchild 改成指向前驱的线索。再无条件 `PreThread(p->lchild)`，就会沿线索走回去。

因此先序必须只对子树递归：`ltag==0` 才递归左孩子；完整程序对右侧也加 tag 判断。后序的顺序是先左右、再线索化自己，当前层递归孩子时还没有把自己的空指针改成线索。

**三种线索化是三种不同结构的创建方式，不是在同一棵已线索化树上连续做三次。** 本代码每次重新建普通树后只线索化一次。

### 4. 中序找后继：两种情况各自回答什么

- `rtag==1`：rchild 本来就存后继，直接返回。
- `rtag==0`：有真实右子树，后继是右子树的中序第一个结点；沿左孩子走到没有真实左孩子处。这就是 Firstnode。

补充例子中 A 的后继为 C；如果 C 还有左孩子 D，A 的后继就变为 D，不能永远写 `return p->rchild`。

找前驱完全对称：ltag=1 直接读线索；否则去左子树，沿真实右孩子走到 Lastnode。

### 5. 利用线索做遍历和销毁

正向中序：从 Firstnode(T) 开始，不断 Nextnode，直到空指针。逆中序：从 Lastnode(T) 开始，不断 Prenode。开始函数补了空树保护。

销毁时也只递归 tag=0 的真实孩子，不能顺着线索再次销毁祖先。线索中的地址不额外拥有一个结点，不需要为同一对象释放两次。

线索化 O(n) 时间、递归栈 O(h)。单次找前驱/后继最坏 O(h)，但整次线索遍历 O(n)、额外空间 O(1)。不要把“有直接线索的情况 O(1)”扩大成“每一个后继查询始终 O(1)”或“所有线索化过程 O(1) 空间”。

## 完整代码与运行入口

独立源码：[08_thread_tree.cpp](../code/08_thread_tree.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <iostream>
#include <string>
typedef struct ThreadNode {
    char data;
    struct ThreadNode *lchild, *rchild;
    int ltag, rtag;
} ThreadNode, *ThreadTree;

void ThreadVisit(ThreadTree p, ThreadTree &pre) {
    if (!p->lchild) { p->lchild = pre; p->ltag = 1; }
    if (pre && !pre->rchild) { pre->rchild = p; pre->rtag = 1; }
    pre = p;
}
void InThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        InThread(p->lchild, pre);
        ThreadVisit(p, pre);
        InThread(p->rchild, pre);
    }
}
void PreThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        ThreadVisit(p, pre);
        if (p->ltag == 0) PreThread(p->lchild, pre);
        // 当前结点刚访问完，其右指针还没有被后继改成线索。
        if (p->rtag == 0) PreThread(p->rchild, pre);
    }
}
void PostThread(ThreadTree p, ThreadTree &pre) {
    if (p) {
        PostThread(p->lchild, pre);
        PostThread(p->rchild, pre);
        ThreadVisit(p, pre);
    }
}
void CreateThread(ThreadTree T, int mode) {
    // 只对 ltag=rtag=0 的普通树做一次线索化。
    ThreadTree pre = nullptr;
    if (!T) return;
    if (mode == 0) InThread(T, pre);
    else if (mode == 1) PreThread(T, pre);
    else PostThread(T, pre);
    if (!pre->rchild) pre->rtag = 1;
}
ThreadNode *Firstnode(ThreadNode *p) {
    if (!p) return nullptr;
    while (p->ltag == 0) p = p->lchild;
    return p;
}
ThreadNode *Nextnode(ThreadNode *p) {
    if (!p) return nullptr;
    if (p->rtag == 0) return Firstnode(p->rchild);
    return p->rchild;
}
ThreadNode *Lastnode(ThreadNode *p) {
    if (!p) return nullptr;
    while (p->rtag == 0) p = p->rchild;
    return p;
}
ThreadNode *Prenode(ThreadNode *p) {
    if (!p) return nullptr;
    if (p->ltag == 0) return Lastnode(p->lchild);
    return p->lchild;
}
ThreadTree NewTree() {
    ThreadTree b = new ThreadNode{'B', nullptr, nullptr, 0, 0};
    ThreadTree c = new ThreadNode{'C', nullptr, nullptr, 0, 0};
    return new ThreadNode{'A', b, c, 0, 0};
}
void Destroy(ThreadTree &T) {
    if (!T) return;
    if (T->ltag == 0) Destroy(T->lchild);
    if (T->rtag == 0) Destroy(T->rchild);
    delete T;
    T = nullptr;
}
int main() {
    ThreadTree T = NewTree();
    CreateThread(T, 0);
    std::string s;
    for (auto p = Firstnode(T); p; p = Nextnode(p)) s += p->data;
    assert(s == "BAC"); s.clear();
    for (auto p = Lastnode(T); p; p = Prenode(p)) s += p->data;
    assert(s == "CAB"); Destroy(T);
    T = NewTree(); CreateThread(T, 1);
    assert(T->lchild->lchild == T && T->lchild->ltag == 1);
    Destroy(T);
    T = NewTree(); CreateThread(T, 2);
    assert(T->rchild->rchild == T && T->rchild->rtag == 1);
    Destroy(T);
    CreateThread(nullptr, 0);
    std::cout << "thread tree: OK\n";
}
```

---

<a id="chapter-09"></a>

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

---

<a id="chapter-10"></a>

# 10 并查集

## [用户材料] 本章课件与代码来源

《5.5.2_1 并查集.pdf》，PDF 第 12-13、19 页。

《5.5.2_2 并查集的进一步优化.pdf》，PDF 第 7、9 页。

## 模型讲解

### 1. 先分清元素、根和集合

并查集回答两件事：某个元素属于哪个集合（Find），两个集合怎样合并（Union）。用森林表示集合，每棵树一个集合；不关心它是否是二叉树。

S[x] 是元素 x 的父结点下标；S[x]<0 表示 x 为根。初始化每个位置 -1，表示每个元素独自成一个集合。编号从0开始。

### 2. 基本 Find：一直沿父亲走

先检查 S[x]：非负就不是根，令 x=S[x]；负值才停止并返回 x。判断写 `>=0`，因为父亲完全可能是编号0。

补充例子：`S=[-1,0,1,-1]`，Find(2) 走 2→1→0，返回0；元素3单独返回3。返回的是集合代表**下标0**，不是返回 S[0] 的 -1。

### 3. 基本 Union：接的是两个根

若 Root1、Root2 是不同集合的根，可令 S[Root2]=Root1。不能把任意元素的父指针改过去：那可能只移动子树，破坏原集合关系。

调用前总是先 `a=Find(x),b=Find(y)`，比较 a/b；若相同就已经在一个集合。完整程序用 Merge 封装这一顺序。

### 4. 按大小合并：负值多了含义

讲义进一步约定根的负值绝对值为集合元素数。例如 -5 比 -2 表示更大的集合。

先选大集合的根 → 把两个负数相加存到它 → 小集合根的 S 改成大根编号。若 S[Root2]>S[Root1]，例如 -2>-5，那么 Root2 反而较小；不能按整数大小直觉判断。

基本 Union 不维护负的大小，优化 Union 要维护。**不要先用基本版合并，再拿那些根值当真实大小执行优化版。** 代码为对照保留两版，实际演示用两份分别初始化的数组。

### 5. 路径压缩：两次走路，各有职责

按课件两遍写法：

1. `root=x`，沿 S 找到真正根 root。
2. 从原 x 再走一次，把沿途每个结点直接接到 root。
3. 改写 S[x] 前，先 `t=S[x]` 保存旧父亲；改完后用 x=t 继续原路径。

```text
压缩前：3 → 2 → 1 → 0(根)
压缩后：3 ─┐
        2 ─┼→ 0(根)
        1 ─┘
```

它只改同集合内部的父指针，不改变元素归属，也不改变根统计的集合大小。若不保存 t，直接改 S[x] 后再用它前进，会立刻跳到根，漏压中间结点。

### 6. 复杂度与图算法中的用途

普通 Find 最坏 O(n)。只按大小合并时树高 O(log n)。按大小合并与路径压缩结合，对一串操作的**摊还**代价可达 O(α(n))；这是对整个操作序列的均摊描述，不能把课件简写的 α(n) 当成每次操作的最坏树高保证。

Kruskal 对边(u,v)先 Find 两端：根相同意味着已有路径，再加边形成环；根不同才能选边并 Union。先学完这里，再写最小生成树的判环部分。

## 完整代码与运行入口

独立源码：[10_union_find.cpp](../code/10_union_find.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```

---

<a id="chapter-11"></a>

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

---

<a id="chapter-12"></a>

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

---

<a id="chapter-13"></a>

# 13 二叉排序树BST

## [用户材料] 本章课件与代码来源

《7.3.1 二叉排序树.pdf》，PDF 第 3、7-10、14 页。

## 模型讲解

### 1. 先把有序规则教会

BST 的任一结点都满足：左子树全部关键字<自身，右子树全部关键字>自身，并且两边也分别是BST。这里按讲义不存重复关键字。

```text
        50
       /  \
     26    66
    / \   / \
   21 30 60 70
```

这个性质让一次比较就能排除整棵子树。它不是“只要求两个直接孩子满足大小关系”；例如把60放在26的右孩子，即便60>26，也违反整棵左子树必须<50。

### 2. 非递归查找 BST_Search

T 是“当前候选子树根”。先写 `while(T && key!=T->key)`；小于当前根就 `T=T->lchild`，大于就去右边；最后返回 T，命中为地址，失败为空。

补充查30：50→26→30；查28：50→26→30→空。移动的是当前指针，树结构不改变。不能在查找中给 T->lchild 赋值，那会改树。

递归 BSTSearch 做相同判断：空返回空；相等返回T；其他返回相应子树的查找结果。递归调用前的 `return` 不能漏，否则找到的地址带不回上层。

### 3. 递归插入 BST_Insert：空位置就是落点

1. 空树时申请结点，把 key写为k，两孩子设空，返回1。
2. k等于当前key，返回0表示重复。
3. 小于则插入左子树，大于则插入右子树。

参数 `BSTree &T` 能直接修改父结点保存的孩子地址；因此递归到 `T->lchild` 为NULL时，新结点会真正接到父结点。若只传指针副本，即使申请出结点，上层的空孩子仍可能没有被改。

补充在上图插28：50左→26右→30左空，创建28。它开始时一定是叶结点。构造整棵树只是初始化空树，再按输入顺序反复插入；顺序不同可能得到不同形状，查找效率也不同。

### 4. 删除先找到目标，再分三种情形

课件用图讲删除，BST_Delete 是按其三类情形补充的实现。

**叶结点**：把指向它的入口改空并释放。**只有一个孩子**：让唯一子树根顶替它的入口。两者可以统一写成 `T = T->lchild ? T->lchild : T->rchild`，原结点先用 q保存以便释放。

**两个孩子**：找右子树最小值（中序后继），把其key复制到当前结点，再递归删除右子树中那个后继。后继没有左孩子，因此最终能归到前两类。

补充删除50：右子树最左结点60，复制60到原根，再删原来的60叶子。不是把所有66以下结点整体搬到根。

课件第14页右侧有一句“后继结点一定没有右子树”，应为**一定没有左子树**；它仍可能有右孩子，删除时要把这个右孩子接上。本实现按这个正确规则处理。

### 5. 为什么用中序检查

左小、根中、右大，因此中序遍历应该严格递增。删除、插入后输出序列可与已知集合对照；只看根大小无法证明子树都合法。

查找和插入时间O(h)，递归空间O(h)，循环查找辅助空间O(1)。BST若因递增输入退化成链，h可为n；不能一看到“树”就写O(log n)。这正是下一章要维护平衡的原因。

## 完整代码与运行入口

独立源码：[13_bst.cpp](../code/13_bst.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <vector>
typedef struct BSTNode {
    int key;
    struct BSTNode *lchild, *rchild;
} BSTNode, *BSTree;
BSTNode *BST_Search(BSTree T, int key) {
    while (T && key != T->key) {
        if (key < T->key) T = T->lchild;
        else T = T->rchild;
    }
    return T;
}
BSTNode *BSTSearch(BSTree T, int key) {
    if (!T || key == T->key) return T;
    if (key < T->key) return BSTSearch(T->lchild, key);
    return BSTSearch(T->rchild, key);
}
int BST_Insert(BSTree &T, int k) {
    if (!T) {
        T = (BSTNode *)std::malloc(sizeof(BSTNode));
        if (!T) return 0;
        T->key = k; T->lchild = T->rchild = nullptr;
        return 1;
    }
    if (k == T->key) return 0;
    if (k < T->key) return BST_Insert(T->lchild, k);
    return BST_Insert(T->rchild, k);
}
void Create_BST(BSTree &T, const int str[], int n) {
    T = nullptr;
    for (int i = 0; i < n; ++i) BST_Insert(T, str[i]);
}
bool BST_Delete(BSTree &T, int key) {
    // 按讲义的三个删除情形补充实现。
    if (!T) return false;
    if (key < T->key) return BST_Delete(T->lchild, key);
    if (key > T->key) return BST_Delete(T->rchild, key);
    if (T->lchild && T->rchild) {
        BSTNode *p = T->rchild;
        while (p->lchild) p = p->lchild; // 后继是右子树中最小的。
        T->key = p->key;
        return BST_Delete(T->rchild, p->key);
    }
    BSTNode *q = T;
    T = T->lchild ? T->lchild : T->rchild;
    std::free(q);
    return true;
}
void InOrder(BSTree T, std::vector<int> &out) {
    if (!T) return;
    InOrder(T->lchild, out); out.push_back(T->key); InOrder(T->rchild, out);
}
void Destroy(BSTree &T) {
    if (!T) return;
    Destroy(T->lchild); Destroy(T->rchild); std::free(T); T = nullptr;
}
int main() {
    BSTree T; int a[] = {50, 26, 66, 21, 30, 60, 70}; Create_BST(T, a, 7);
    assert(!BST_Insert(T, 50) && BST_Search(T, 30) == BSTSearch(T, 30));
    assert(!BST_Search(T, 99) && !BST_Delete(T, 99));
    assert(BST_Delete(T, 50) && BST_Delete(T, 21) && BST_Delete(T, 26));
    std::vector<int> v; InOrder(T, v); assert((v == std::vector<int>{30, 60, 66, 70}));
    Destroy(T); assert(!T);
    std::cout << "BST: OK\n";
}
```

---

<a id="chapter-14"></a>

# 14 平衡二叉树AVL

## [用户材料] 本章课件与代码来源

《7.3.2_1 平衡二叉树.pdf》，PDF 第 5、9、15、20、25 页。

《7.3.2_2 平衡二叉树的删除.pdf》，PDF 第 18、21、49 页。

## 模型讲解

### 1. 平衡增加了什么限制

AVL 先是一棵BST，再要求每个结点左右子树高度之差不超过1。定义平衡因子 BF=左高-右高，合法值为-1、0、1。不是“整棵树根的左右差不超过1”就足够。

课件给了四种失衡类型、旋转接线和操作过程，没有完整插删程序。本章是**按讲义旋转规则补充实现**。结点增加height字段以便O(1)取得已保存高度；空树高0、叶子高1，与二叉树章一致。

### 2. 先只写高度维护

`H(T)` 在空指针时返回0，否则读height；`Update(T)` 把height设为左右高度较大者+1。不能只用旧height判断刚修改后的树，递归返回时必须更新。

BF函数返回左右高度之差，只在T非空时调用。把“查高度”和“查关键字”分开：一个描述形状，一个描述有序关系。

### 3. 右旋：把左孩子提上来，保住中间子树

讲义先说明这种接线。设f是失衡根，p=f左孩子，BR为p右子树：

```text
          f                   p
         / \                 / \
        p   AR   右旋后     BL   f
       / \                     / \
      BL BR                   BR AR
```

1. 保存p=f->lchild。
2. `f->lchild=p->rchild`，先把BR接成f左子树。
3. `p->rchild=f`，f成为p右孩子。
4. 先Update(f)，再Update(p)，返回新根p。

原来 `BL<p<BR<f<AR`，旋后关系仍成立，所以保持BST有序。若漏BR接线，BR整棵子树会丢失。高度先更新下层f，p才能用到正确的f高度。

左旋完全对称：提右孩子p，把p原左子树交给f右边，再令p左孩子=f，更新f再p。

### 4. 四种失衡先看路径，再选旋转

L/R描述从失衡根走向增高部分的方向，不是“用哪种旋转”的缩写。

| 类型 | 最小补充输入例 | 失衡根看到的情况 | 调整 |
| --- | --- | --- | --- |
| LL | 3,2,1 | 左孩子的左侧更高 | 对根右旋 |
| RR | 1,2,3 | 右孩子的右侧更高 | 对根左旋 |
| LR | 3,1,2 | 左孩子的右侧更高 | 左孩子先左旋，再根右旋 |
| RL | 1,3,2 | 右孩子的左侧更高 | 右孩子先右旋，再根左旋 |

四个例子最后根均为2、左右为1和3。先亲手画这四组，再读Balance的条件就容易了。

### 5. Balance 把四种情况写成判断

先Update(T)。若BF(T)>1，说明左边过高；若左孩子BF<0，先对左孩子左旋处理LR，再对T右旋。否则直接右旋处理LL方向。

若BF(T)<-1，说明右边过高；若右孩子BF>0，先右旋右孩子处理RL，再左旋T。其余情况无需转，返回T。

删除时可能出现“重侧孩子BF=0”，本实现归入单旋分支，这是必须保留的边界。若把条件写成只匹配BF恰好1/-1，删除可能漏修。

### 6. 插入：BST递归后，接住新的子树根

空树创建height=1的叶子；按大小递归插左/右；重复值原样返回。关键写法是：

```cpp
T->lchild = Insert(T->lchild, key); // 右边同理
return Balance(T);
```

Insert可能经过旋转，返回的根地址不一定是原根。外部也要 `T=Insert(T,key)`，不能丢返回值。递归返回顺序自然从新结点向祖先更新，实现课件寻找最小不平衡子树再调整的过程。

插入时最下面失衡子树修复后高度恢复，祖先通常无需再旋，但仍检查它们无害且逻辑统一。

### 7. 删除：先按BST删，沿途继续修复

先比较找到目标；有两个孩子时用后继key替代并继续删后继；没有或只有一个孩子时让孩子顶替。然后 `return Balance(T)`，T被删空时Balance直接返回空。

删除可能让子树变矮，修复后还可能继续影响上层，所以不能像插入那样仅凭第一次旋转就停止整个返回检查。课件第21页特别讲了“不平衡向上传递”。

### 8. 写完怎样检验

先检查四个三结点旋转例；再检查中序等于集合排序，并从下往上重新计算实际高度，要求每个结点 `abs(左高-右高)<=1`，保存height也一致。代码用5000次混合插删对照set，删除和重复插入都覆盖。

AVL高度O(log n)，查找/插入/删除O(log n)，单次旋转O(1)，递归辅助空间O(log n)。不要每个结点都重新递归算左右高度再平衡，否则就不是本实现的这个效率。

## 完整代码与运行入口

独立源码：[14_avl.cpp](../code/14_avl.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <vector>
// 补充实现：按讲义 LL/RR/LR/RL 调整，height 是实现辅助字段。
struct AVLNode { int key, height; AVLNode *lchild, *rchild; };
using AVLTree = AVLNode *;
int H(AVLTree T) { return T ? T->height : 0; }
void Update(AVLTree T) { T->height = 1 + std::max(H(T->lchild), H(T->rchild)); }
int BF(AVLTree T) { return H(T->lchild) - H(T->rchild); }
AVLTree R_Rotate(AVLTree f) {
    AVLTree p = f->lchild;
    f->lchild = p->rchild;
    p->rchild = f;
    Update(f); Update(p);
    return p;
}
AVLTree L_Rotate(AVLTree f) {
    AVLTree p = f->rchild;
    f->rchild = p->lchild;
    p->lchild = f;
    Update(f); Update(p);
    return p;
}
AVLTree Balance(AVLTree T) {
    if (!T) return T;
    Update(T);
    if (BF(T) > 1) {
        if (BF(T->lchild) < 0) T->lchild = L_Rotate(T->lchild); // LR
        return R_Rotate(T); // LL，或 LR 的第二步。
    }
    if (BF(T) < -1) {
        if (BF(T->rchild) > 0) T->rchild = R_Rotate(T->rchild); // RL
        return L_Rotate(T); // RR，或 RL 的第二步。
    }
    return T;
}
AVLTree Insert(AVLTree T, int key) {
    if (!T) return new AVLNode{key, 1, nullptr, nullptr};
    if (key < T->key) T->lchild = Insert(T->lchild, key);
    else if (key > T->key) T->rchild = Insert(T->rchild, key);
    else return T;
    return Balance(T);
}
AVLTree Erase(AVLTree T, int key) {
    if (!T) return nullptr;
    if (key < T->key) T->lchild = Erase(T->lchild, key);
    else if (key > T->key) T->rchild = Erase(T->rchild, key);
    else if (T->lchild && T->rchild) {
        AVLTree p = T->rchild;
        while (p->lchild) p = p->lchild;
        T->key = p->key;
        T->rchild = Erase(T->rchild, p->key);
    } else {
        AVLTree p = T;
        T = T->lchild ? T->lchild : T->rchild;
        delete p;
    }
    return Balance(T); // 删除后要沿返回路径逐层检查。
}
AVLTree Search(AVLTree T, int key) {
    while (T && T->key != key) T = key < T->key ? T->lchild : T->rchild;
    return T;
}
int Validate(AVLTree T, std::vector<int> &out) {
    if (!T) return 0;
    int l = Validate(T->lchild, out); out.push_back(T->key);
    int r = Validate(T->rchild, out);
    assert(std::abs(l - r) <= 1 && T->height == 1 + std::max(l, r));
    return 1 + std::max(l, r);
}
void Destroy(AVLTree &T) {
    if (!T) return;
    Destroy(T->lchild); Destroy(T->rchild); delete T; T = nullptr;
}
int main() {
    for (auto a : {std::vector<int>{3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}}) {
        AVLTree T = nullptr;
        for (int x : a) T = Insert(T, x);
        assert(T->key == 2); Destroy(T);
    }
    AVLTree T = nullptr; std::set<int> ref; std::mt19937 rng(408);
    for (int i = 0; i < 5000; ++i) {
        int x = (int)(rng() % 300) - 150;
        if (rng() % 2) { T = Insert(T, x); ref.insert(x); }
        else { T = Erase(T, x); ref.erase(x); }
        std::vector<int> out; Validate(T, out);
        assert(out == std::vector<int>(ref.begin(), ref.end()));
        assert((Search(T, x) != nullptr) == (ref.count(x) != 0));
    }
    Destroy(T);
    std::cout << "AVL: OK\n";
}
```

---

<a id="chapter-15"></a>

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

---

<a id="chapter-16"></a>

# 16 散列表Hash

## [用户材料] 本章课件与代码来源

《7.5.3_1 处理冲突的方法_拉链法.pdf》，PDF 第 3 页。

《7.5.3_2 处理冲突的方法_开放定址法.pdf》，PDF 第 4、14 页。

## 模型讲解

### 1. 先把散列地址与关键字分开

散列函数H把key映射到表中位置。讲义例子 `H(key)=key%13`，表长13；1、14、27都映射到1，叫冲突。冲突不表示关键字相同。

本章先按讲义讲拉链，再讲开放定址和逻辑删除。课件主要是操作图，完整接口都是按这些规则补充。额外用 `(key%13+13)%13` 规范负关键字的下标；正关键字行为不变。

### 2. 拉链法查找：先定位桶，再沿链比关键字

bucket[h]保存一条链的头指针。计算h，令p=bucket[h]；p存在就比较p.key，不等继续p.next，命中true，走到空false。

```text
桶下标1 → [27] → [14] → [1] → 空
```

箭头表示同义词链的逻辑顺序。一次H只锁定候选链，**不是最终命中证明**，还要比较完整key。

### 3. 拉链法插入与删除

插入先Search防重复，再申请新结点，next指向旧桶头，桶头改成新结点。这里选择课件允许的头插，因此输入1、14、27最终链序倒过来。

删除维护p当前与pre前驱：找到key后，pre存在就让它跳过p；pre为空表示删桶头，直接改bucket[h]。最后delete p。后面的关键字仍由链接保持可达，不需要墓碑标记。

散列函数分布较均匀时，链平均长度约α=n/m；查找平均量级O(1+α)，最坏全部冲突成一条链，为O(n)。拉链法α可以超过1。

### 4. 开放定址：换位置，不另外接链

本程序完整实现讲义的**线性探测**：第i次候选位置为 `(H(key)+i)%m`，i从0到m-1，所有槽位都能依次检查。

课件还列出平方探测、双散列等偏移方案。本教程的可运行插删接口固定线性探测，避免把不同探测序列混用；其他方案需要同时修改查、插、删的探测规则，且未必在任意表长下遍历所有位置。

每个位置分三种状态：EMPTY从未占用、OCCUPIED当前有值、DELETED曾有值但已删除。状态与key分开存，因此不必牺牲某个整数当“空值”。

### 5. 查找为何不能遇到DELETED就停

插入1、14、27依次占下标1、2、3。删除14后若把下标2改成EMPTY，查27就会在2错误停止，漏掉下标3。

```text
下标：  1      2       3
内容： [1]   [已删]   [27]
查27：  ↑  →   ↑   →   ↑命中
```

Search遇OCCUPIED且key相同才命中；遇DELETED继续；遇EMPTY可以判断失败。无EMPTY时必须至多探测m次再返回，不能死循环。

### 6. 插入越过墓碑继续查重

写一个firstDeleted=-1。沿同一探测序列：

1. 遇到相同的已占用key，拒绝重复。
2. 第一次遇DELETED，记住位置，但先不结束。
3. 遇EMPTY说明后面不会再有目标；若记住了墓碑用它，否则用当前空格。
4. 扫完全部m格仍无EMPTY，如果有墓碑仍可重用，没有则表满。

为什么不能一遇墓碑就插？例如上图再次插27，若直接写下标2，原下标3仍有27，就出现重复关键字。记住位置与继续查重是两个同时要完成的任务。

### 7. 删除、装填因子与检查

Erase先Search找到实际槽位，只把状态改成DELETED。内容可以残留，但已不是有效元素。重用时重写key并把状态设OCCUPIED。

开放定址α=n/m不能超过1，接近满时探测可能很长；删除标记积累也会延长探测，工程实现会考虑重建，但本教学版本保持固定表长13。

固定m时最多m次探测；推广m为输入规模，最坏O(m)。均匀散列且装填受控时平均可接近O(1)，不是任意数据、任意满度下保证常数。程序专门检查删除中间冲突项、越过墓碑命中、墓碑后查重、满表以及负key。

## 完整代码与运行入口

独立源码：[16_hash.cpp](../code/16_hash.cpp)。下面与该文件逐字一致；`main` 是补充的验证入口，不是需要背诵的算法正文。

```cpp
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
```

---

<a id="chapter-17"></a>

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

---

<a id="chapter-18"></a>

# 18 讲义对照与验证

## 模型讲解

### 1. 实质差异集中对照

所有代码中的 `main`、测试数据、断言、销毁及必要建结构助手属于配套补充。讲义片段使用省略号、未声明类型或全局状态时，完整程序补足它们；`NULL`统一成`nullptr`，部分`scanf/printf`换为iostream。

| 章节 | 保留的讲义路线 | 明确补充或修正 |
| --- | --- | --- |
| 顺序表 | 静态/动态定义、移动方向、位序、查找 | 动态申请先成功再替换地址，扩容接口返回bool；销毁补全 |
| 单链表 | 头结点编号0、先接后继再接前驱、数据交换前插、头/尾插 | 给DeleteNode加“后继非空”；EOF检查；不带头删除补全 |
| 双/循环/静态链表 | 双链四次接线、循环结束于头、静态-1/-2标志 | 静态完整分配插删、循环销毁和头结点保护 |
| 栈与队列 | top已有栈顶、共享栈两端、rear下一空位、链队尾插头删 | 共享栈操作、链栈接口、双端队列、括号应用配套实现；链队入队返回bool |
| KMP | 1起字符、next[1]=0、i不回退、失配j=next[j] | 数组多留一格；get_next/get_nextval生成函数、字符串初始化 |
| 二叉树 | 三种递归、深度、层序与前中序重建规则 | 层序以std::queue替辅助链队；非递归和建树函数补充，空树保护 |
| 线索树 | tag含义、引用pre、三种线索化和中序前驱后继 | 抽公共ThreadVisit，普通树创建与按tag销毁；部分额外空保护 |
| 哈夫曼 | 选择两棵最小根、合并、重复、由路径编码 | 整个数组构造及编码接口为补充，无原码冒称 |
| 并查集 | 负根标志/负大小、按大小合并、两遍压缩 | Merge封装先Find再Union；α(n)按摊还含义说明 |
| 图 | 矩阵/邻接表、BFS/DFS、Prim/Kruskal步骤及各数组意义 | 补邻居接口漏传的v；补完整MST、Dijkstra、关键路径；零权、非连通、INF及负环处理 |
| 三种查找 | 顺序两版、折半闭区间、分块索引结构 | 分块完整函数为补充，明确“首个最大值>=key” |
| BST | 非递归/递归查找、递归插入、三种删除情形 | 删除代码补充；后继必无左孩子，修正课件一句方向笔误 |
| AVL | BF左高减右高、LL/RR/LR/RL与删除向上传导 | 完整代码、height字段、Balance封装为补充 |
| B树 | 阶=最多孩子数、关键字1起/孩子0起、插后分裂、删后借/并 | 全部可运行接口按讲义过程补充；不改用最小度数t模板 |
| Hash | 拉链、线性探测、删除后继续探测 | 完整接口、墓碑后查重、负key规范化补充 |
| 内部排序 | 各算法顺序、方向及当前课件下标；基数保持降序 | 建堆i>=1；C变长数组改vector；归并B明确分配；计数空表/范围保护；任意位置堆删除补上浮分支 |

上述具体课件名称及页码都在各章，特别是图与排序还在每个算法附近重复给出对应依据。普通树、线索树、BST/AVL/B树各自的结点字段不能混用。

### 2. 已实际执行的编译运行

使用本机G++ 15.2.0，C++17，命令选项为 `-std=c++17 -Wall -Wextra -pedantic -D_GLIBCXX_ASSERTIONS -O1`。每份程序独立编译并执行，17份全部返回0，编译诊断为空。未开启NDEBUG。

| 文件 | 编译 | 运行断言 | 编译警告 |
| --- | --- | --- | --- |

| 01_sequence_list.cpp | 通过 | 通过 | 无 |
| 02_linked_list.cpp | 通过 | 通过 | 无 |
| 03_other_lists.cpp | 通过 | 通过 | 无 |
| 04_stack.cpp | 通过 | 通过 | 无 |
| 05_queue.cpp | 通过 | 通过 | 无 |
| 06_kmp.cpp | 通过 | 通过 | 无 |
| 07_binary_tree.cpp | 通过 | 通过 | 无 |
| 08_thread_tree.cpp | 通过 | 通过 | 无 |
| 09_huffman.cpp | 通过 | 通过 | 无 |
| 10_union_find.cpp | 通过 | 通过 | 无 |
| 11_graph.cpp | 通过 | 通过 | 无 |
| 12_search.cpp | 通过 | 通过 | 无 |
| 13_bst.cpp | 通过 | 通过 | 无 |
| 14_avl.cpp | 通过 | 通过 | 无 |
| 15_btree.cpp | 通过 | 通过 | 无 |
| 16_hash.cpp | 通过 | 通过 | 无 |
| 17_internal_sort.cpp | 通过 | 通过 | 无 |

关键验证的实际范围：KMP 3000组与string::find对照；AVL 5000次混合操作，检查中序、实际高度与BF；B树3/4/5/6阶各5000次混合操作，检查数量约束、分区、终端同深并删空；开放散列3000次混合操作对照集合；排序400组对照std::sort（含空、短、负数、重复值；基数限定非负并比较降序）。其余结构验证包含空/满、越界、链尾、循环回绕及图的适用条件。

这些验证证明本轮执行过的输入与约束检查通过，不代表数学上穷尽所有输入。稳定性由比较和移动规则解释，未声称普通整数测试能观察同值记录身份。

### 3. 知识点依据的边界

本教程的算法规则依据本地课件公开版列讲义名称与页序。项目内部索引ID只用于定位知识点，不是官方大纲编号。本轮没有开展目标年度大纲研究，不把历史索引的已核状态当成当前年度结论。

【知识点依据】主要对应DS-LIST-001、DS-STACK-001、DS-QUEUE-001、DS-TREE-001/002、DS-SEARCH-001/002/003、DS-GRAPH-001/002/003/004、DS-SORT-001。KMP、并查集等细分项未在这15条数据结构索引中独立收录，保留真实名称，不另编ID。历史年度映射详见项目索引；本教程不作新的年度归属认证。

### 4. 覆盖范围

已覆盖用户指定的线性表/各种基本链表、栈、队列、KMP、二叉树、哈夫曼、并查集、图的两种主要存储与遍历、Prim/Kruskal、顺序/折半/分块查找、BST/AVL、B树、两类散列表、全部本地内部排序专题（包括计数排序）。另补线索树、最短路径、拓扑排序、关键路径与堆插删。

本教程将“平衡BST”落实为本地课件第7.3.2节AVL；红黑树、B+树是相邻但独立的专题，外部排序也另有课件，不把它们混称为本次已经展开的算法。图的十字链表/邻接多重表不作为本次图算法的运行存储。

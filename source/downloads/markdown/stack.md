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

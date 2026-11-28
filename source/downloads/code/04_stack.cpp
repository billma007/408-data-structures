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

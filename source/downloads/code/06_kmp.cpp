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

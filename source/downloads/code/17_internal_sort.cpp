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

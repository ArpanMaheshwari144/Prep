// ============================================================
// COPY PE (motu bhai 16-Dec raat, khud nikala):
//   1. sorted array -> BS se x ki jagah
//   2. wahan se do ungli: left aur right, jiska x se farak kam use uthao
//   3. farak barabar -> CHHOTA number (left)
// ============================================================
// FIND K CLOSEST ELEMENTS   (LC-658 — NAYA KONA, khaali page)
// ============================================================
// Sorted array arr, aur do number k, x.
// arr me se wo k number lautao jo x ke sabse paas hain, chhote se bade order me.
//   |a - x| < |b - x|                 -> a zyada paas
//   |a - x| == |b - x| aur a < b      -> a zyada paas (chhota jeeta)
//
// Example 1:  arr = [1,2,3,4,5],    k = 4, x = 3   ->  [1,2,3,4]
// Example 2:  arr = [1,2,3,4,5],    k = 4, x = 5   ->  [2,3,4,5]
// Example 3:  arr = [1,1,2,3,4,5],  k = 4, x = -1  ->  [1,1,2,3]
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> findClosestElements(vector<int> &arr, int k, int x)
{
    // yahan likh
    return {};
}

int passed = 0, total = 0;
void check(vector<int> arr, int k, int x, vector<int> expected)
{
    total++;
    vector<int> got = findClosestElements(arr, k, x);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   k = " << k << ", x = " << x << "\n  got:      ";
        for (int v : got)
            cout << v << " ";
        cout << "\n  expected: ";
        for (int v : expected)
            cout << v << " ";
        cout << "\n";
    }
}

int main()
{
    check({1, 2, 3, 4, 5}, 4, 3, {1, 2, 3, 4});
    check({1, 2, 3, 4, 5}, 4, -1, {1, 2, 3, 4});
    check({1, 1, 2, 3, 4, 5}, 4, -1, {1, 1, 2, 3});
    check({1, 2, 3, 4, 5}, 4, 5, {2, 3, 4, 5});
    check({1, 2, 3, 4, 5}, 2, 3, {2, 3});
    check({1, 3}, 1, 2, {1});
    check({1}, 1, 100, {1});
    check({1, 2, 3, 4, 5}, 5, 3, {1, 2, 3, 4, 5});
    check({0, 0, 1, 2, 3, 3, 4, 7, 7, 8}, 3, 5, {3, 3, 4});
    check({1, 5, 10}, 1, 4, {5});
    check({1, 1, 1, 10, 10, 10}, 1, 9, {10});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

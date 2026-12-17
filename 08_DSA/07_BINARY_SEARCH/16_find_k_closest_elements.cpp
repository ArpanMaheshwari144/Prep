// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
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
// 1 <= k <= arr.length <= 10^4,  -10^4 <= arr[i], x <= 10^4
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 11
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> findClosestElements(vector<int> &arr, int k, int x)
{
    // [1,2,3,4,5],    k = 4, x = 3
    vector<int> ans;
    int low = 0, high = arr.size() - k;
    while (low < high)
    {
        int mid = low + (high - low) / 2;
        if (x - arr[mid] > arr[mid + k] - x)
        {
            low = mid + 1;
        }
        else
        {
            high = mid;
        }
    }

    for (int i = low; i < low + k; i++)
    {
        ans.push_back(arr[i]);
    }
    return ans;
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

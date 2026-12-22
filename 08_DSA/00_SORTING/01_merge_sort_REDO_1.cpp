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
// SORT AN ARRAY = MERGE SORT   (LC-912 — REDO_1, 22-Dec; pehle ~5 min khud, phir sheet ka fisla dabba)
// ============================================================
// Array nums diya hai. Use chhote se bade (ascending) order me sort karke lautao.
// sort() / stable_sort() / koi built-in sort NAHI. Khud MERGE SORT likho:
//   aadha-aadha todte jao jab tak ek element na bache, phir do sorted hisse jodo (merge).
// Time O(n log n) chahiye.
//
// Example 1:  nums = [5, 2, 3, 1]          ->  [1, 2, 3, 5]
// Example 2:  nums = [5, 1, 1, 2, 0, 0]    ->  [0, 0, 1, 1, 2, 5]
//
// 1 <= nums.length <= 5 * 10^4,  -5 * 10^4 <= nums[i] <= 5 * 10^4
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
//   aakhri 2 = 50,000 elements, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

void merge(vector<int> &nums, int l, int r, int mid)
{
    int n1 = mid - l + 1;
    int n2 = r - mid;

    vector<int> L(n1), R(n2);

    int k = l;
    for (int i = 0; i < n1; i++)
    {
        L[i] = nums[k];
        k++;
    }

    for (int j = 0; j < n2; j++)
    {
        R[j] = nums[k];
        k++;
    }

    int i = 0, j = 0;
    k = l;
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            nums[k] = L[i];
            i++;
        }
        else
        {
            nums[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        nums[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        nums[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<int> &nums, int l, int r)
{
    if (l >= r)
    {
        return;
    }

    int mid = l + (r - l) / 2;
    mergeSort(nums, l, mid);
    mergeSort(nums, mid + 1, r);

    merge(nums, l, r, mid);
}

// test isse bulate hain, isme kuch nahi likhna (motu bhai: "ye wrapper tu kar de")
vector<int> sortArray(vector<int> &nums)
{
    mergeSort(nums, 0, nums.size() - 1);
    return nums;
}

int passed = 0, total = 0;
void check(vector<int> nums, vector<int> expected)
{
    total++;
    vector<int> got = sortArray(nums);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "\n  got:      ";
        for (int v : got)
            cout << v << " ";
        cout << "\n  expected: ";
        for (int v : expected)
            cout << v << " ";
        cout << "\n";
    }
}

// bada test: har baar same number banenge
vector<int> bigInput(int n)
{
    vector<int> a(n);
    unsigned long long x = 777;
    for (int i = 0; i < n; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        a[i] = (int)((x >> 33) % 100001) - 50000;
    }
    return a;
}

void checkBig(vector<int> a, string naam)
{
    total++;
    vector<int> expected = a;
    sort(expected.begin(), expected.end()); // sirf test ke liye, tere code me sort() NAHI
    auto start = chrono::steady_clock::now();
    vector<int> got = sortArray(a);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "  (" << naam << ", " << sec << " sec)\n";
    }
    else if (got != expected)
        cout << "FAIL  test " << total << "  (" << naam << ") galat sort\n";
    else
        cout << "FAIL  test " << total << "  (" << naam << ") sahi, par " << sec << " sec laga (1 se zyada)\n";
}

int main()
{
    check({5, 2, 3, 1}, {1, 2, 3, 5});
    check({5, 1, 1, 2, 0, 0}, {0, 0, 1, 1, 2, 5});
    check({1}, {1});
    check({2, 1}, {1, 2});
    check({1, 2, 3, 4, 5}, {1, 2, 3, 4, 5});
    check({5, 4, 3, 2, 1}, {1, 2, 3, 4, 5});
    check({-3, 0, -1, 2, -3}, {-3, -3, -1, 0, 2});
    check({7, 7, 7, 7}, {7, 7, 7, 7});
    check({1, 3, 5, 2}, {1, 2, 3, 5});
    checkBig(bigInput(50000), "50,000 random");
    vector<int> desc(50000);
    for (int i = 0; i < 50000; i++)
        desc[i] = 50000 - i;
    checkBig(desc, "50,000 ulta");
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

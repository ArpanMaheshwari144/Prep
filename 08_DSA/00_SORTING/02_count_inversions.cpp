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
// COUNT INVERSIONS   (GFG / Striver — NAYA, khaali page)
// ============================================================
// Array nums diya hai. Kitni JODIYAN (i, j) hain jahan
//     i < j   aur   nums[i] > nums[j]
// yaani bada number pehle aaya, chhota baad me. Wahi ginti lautao.
// Time O(n log n) chahiye (n^2 wala bada test pe fail hoga).
//
// Example 1:  nums = [5, 3, 2, 4, 1]   ->  8
//   jodiyan: (5,3) (5,2) (5,4) (5,1) (3,2) (3,1) (2,1) (4,1)
// Example 2:  nums = [1, 2, 3, 4, 5]   ->  0   (pehle se sorted, koi ulti jodi nahi)
// Example 3:  nums = [2, 2, 2]         ->  0   (barabar wali jodi ulti NAHI ginni)
//
// 1 <= nums.length <= 10^5,  -10^9 <= nums[i] <= 10^9
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 15
//   aakhri 2 = 50,000 elements, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

long long merge(vector<int> &nums, int l, int mid, int r)
{
    int n1 = mid - l + 1;
    int n2 = r - mid;

    vector<int> L(n1), R(n2);

    int k = l;
    long long invCount = 0;
    for (int i = 0; i < n1; i++)
    {
        L[i] = nums[k];
        k++;
    }
    for (int i = 0; i < n2; i++)
    {
        R[i] = nums[k];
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
        else // right chota hai a[i] > a[j] that is my answer
        {
            invCount += n1 - i;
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
    return invCount;
}

long long mergeSort(vector<int> &nums, int l, int r)
{
    long long invCount = 0;
    if (l >= r)
    {
        return invCount;
    }

    int mid = l + (r - l) / 2;

    invCount += mergeSort(nums, l, mid);
    invCount += mergeSort(nums, mid + 1, r);

    invCount += merge(nums, l, mid, r);

    return invCount;
}

long long countInversions(vector<int> &nums)
{
    return mergeSort(nums, 0, nums.size() - 1);
}

// ---- test helper (ise mat chhed) ----
void check(long long got, long long exp, const string &label)
{
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<pair<vector<int>, long long>> t = {
        {{5, 3, 2, 4, 1}, 8},
        {{1, 2, 3, 4, 5}, 0},
        {{5, 4, 3, 2, 1}, 10},
        {{2, 4, 1, 3, 5}, 3},
        {{1, 20, 6, 4, 5}, 5},
        {{8, 4, 2, 1}, 6},
        {{3, 1, 2}, 2},
        {{1}, 0},
        {{2, 2, 2}, 0},
        {{3, 3, 1}, 2},
        {{1, 3, 2, 3, 1}, 4},
        {{7, 5, 7, 5, 7, 5}, 6},
        {{-1, -5, 3, -2}, 3},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(countInversions(t[i].first), t[i].second, "case" + to_string(i + 1));

    // bada test 1: 50,000 ulta (50000, 49999, ..., 1) -> n*(n-1)/2
    {
        int n = 50000;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
            a[i] = n - i;
        auto st = chrono::steady_clock::now();
        long long got = countInversions(a);
        double sec = chrono::duration<double>(chrono::steady_clock::now() - st).count();
        check(got, 1LL * n * (n - 1) / 2, "case14 (50k ulta)");
        cout << "   time " << sec << " s" << (sec < 1.0 ? "" : "   *** SLOW ***") << "\n";
    }
    // bada test 2: 50,000 sorted -> 0
    {
        int n = 50000;
        vector<int> a(n);
        for (int i = 0; i < n; i++)
            a[i] = i;
        auto st = chrono::steady_clock::now();
        long long got = countInversions(a);
        double sec = chrono::duration<double>(chrono::steady_clock::now() - st).count();
        check(got, 0, "case15 (50k sorted)");
        cout << "   time " << sec << " s" << (sec < 1.0 ? "" : "   *** SLOW ***") << "\n";
    }
    return 0;
}

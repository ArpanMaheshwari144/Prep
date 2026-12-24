// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE, chat me teen line):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// MINIMUM OPERATIONS TO REDUCE X TO ZERO   (LC-1658, Medium, laddoo ke dabbe, 24-Dec)
// Proper sliding window: beech ki sabse badi window, sum = total - x.
// ============================================================
// Array nums aur ek number x diya hai.
// Ek operation me sirf SABSE LEFT ya SABSE RIGHT wala number hata sakte ho, aur wo x me se ghat jaata hai.
// x ko THEEK 0 karne ke liye kam se kam kitne operation? Ho hi na sake to -1.
//
// Example 1:  [3,2,5,1,1,4],  x = 9   ->   3    (3, 2, 4)
// Example 2:  [5,6,7,8,9],    x = 4   ->  -1    (4 kabhi nahi banta)
// Example 3:  [1,1,4,2,3],    x = 5   ->   2    (3, 2 right se)
//
// 1 <= nums.length <= 10^5,  1 <= nums[i] <= 10^4,  1 <= x <= 10^9
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int minOperations(vector<int> &nums, int x)
{
    int n = nums.size();

    int totalSum = 0;
    for (auto &it : nums)
    {
        totalSum += it;
    }

    int target = totalSum - x, i = 0, j = 0, currSum = 0, maxLen = INT_MIN;
    while (j < nums.size())
    {
        currSum += nums[j];
        while (i <= j && currSum > target)
        {
            currSum -= nums[i];
            i++;
        }

        if (currSum == target)
        {
            maxLen = max(maxLen, j - i + 1);
        }
        j++;
    }
    return maxLen == INT_MIN ? -1 : n - maxLen;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
void check(vector<int> nums, int x, int expected)
{
    total++;
    int got = minOperations(nums, x);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({3, 2, 5, 1, 1, 4}, 9, 3);
    check({5, 6, 7, 8, 9}, 4, -1);
    check({1, 1, 4, 2, 3}, 5, 2);
    check({3, 2, 20, 1, 1, 3}, 10, 5);
    check({1, 2, 3}, 6, 3);
    check({1, 2, 3}, 7, -1);
    check({5}, 5, 1);
    check({5}, 3, -1);
    check({4, 1, 1, 1, 4}, 4, 1);
    check({2, 2, 2, 2, 2}, 6, 3);
    check({1, 1, 1, 9, 1, 1}, 5, 5);
    check(vector<int>(100000, 1), 40000, 40000);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

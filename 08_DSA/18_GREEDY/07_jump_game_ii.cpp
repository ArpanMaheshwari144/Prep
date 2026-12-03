// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// JUMP GAME II                                       (LC-45 — NAYA)
// ============================================================
// nums[] diya hai. har nums[i] = us index se MAX kitni door kood sakte ho
// (1..nums[i] steps aage). tum index 0 pe khade ho.
// LAST index tak pahunchne me KAM SE KAM kitni chhalaang lagti hai? wo ginti lautao.
// (pakka hai ki last index tak pahunch sakte ho.)
//
//   [2,3,1,1,4] -> 2    (0 -> 1 -> 4: index 0 se 1 pe, index 1 se 3 kood ke last pe)
//
// ---- TEST CASES (nums -> expected) ----  12 test
//   [2,3,1,1,4]                    -> 2
//   [2,3,0,1,4]                    -> 2
//   [0]                            -> 0
//   [1]                            -> 0
//   [1,2]                          -> 1
//   [1,1,1,1]                      -> 3
//   [5,1,1,1,1]                    -> 1
//   [1,2,3]                        -> 2
//   [2,1]                          -> 1
//   [1,2,1,1,1]                    -> 3
//   [10,9,8,7,6,5,4,3,2,1,1,0]     -> 2
//   [2,0,2,0,1]                    -> 2
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int jump(vector<int> &nums)
{
    int l = 0, r = 0, jumps = 0;
    while (r < nums.size() - 1)
    {
        int farthest = 0;
        for (int i = l; i <= r; i++)
        {
            farthest = max(farthest, i + nums[i]);
        }
        l = r + 1;
        r = farthest;
        jumps++;
    }
    return jumps;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
void check(vector<int> nums, int expected)
{
    total++;
    int got = jump(nums);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({2, 3, 1, 1, 4}, 2);
    check({2, 3, 0, 1, 4}, 2);
    check({0}, 0);
    check({1}, 0);
    check({1, 2}, 1);
    check({1, 1, 1, 1}, 3);
    check({5, 1, 1, 1, 1}, 1);
    check({1, 2, 3}, 2);
    check({2, 1}, 1);
    check({1, 2, 1, 1, 1}, 3);
    check({10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 1, 0}, 2);
    check({2, 0, 2, 0, 1}, 2);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

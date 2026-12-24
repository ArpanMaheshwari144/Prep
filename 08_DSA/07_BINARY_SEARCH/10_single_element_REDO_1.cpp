// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE (code se PEHLE):
//   1. chhota example + haath ka jawab :
//   2. bada example + haath ka jawab   :
//   3. pattern / DS                    :
// ============================================================
// SINGLE ELEMENT IN A SORTED ARRAY   (LC-540, REDO_1)
// JOD: akela hai, kisi ka bhai nahi. Dhaancha binary search ka hi.
// ============================================================
// Sorted array. Har number THEEK 2 baar aata hai, sirf EK number 1 baar. Wo akela number lautao.
// O(log n) chahiye.
//
// Example 1:  [1,1,2,3,3,4,4,8,8]   ->  2
// Example 2:  [3,3,7,7,10,11,11]    ->  10
// Example 3:  [1]                   ->  1
//
// ---- TEST CASES ----  11 test
//    1. [1,1,2,3,3,4,4,8,8]          -> 2
//    2. [3,3,7,7,10,11,11]           -> 10
//    3. [1]                          -> 1
//    4. [1,1,2]                      -> 2
//    5. [2,3,3]                      -> 2
//    6. [1,1,3,3,5,5,7]              -> 7
//    7. [1,2,2,3,3]                  -> 1
//    8. [1,1,2,2,3]                  -> 3
//    9. [0,1,1,2,2,5,5]              -> 0
//   10. [1,1,2,2,4,4,5,5,9]          -> 9
//   11. [7,7,8,8,9,10,10]            -> 9
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int singleNonDuplicate(vector<int> &nums)
{
    int n = nums.size();
    if (n == 1)
    {
        return nums[0];
    }

    int low = 0, high = n - 1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (mid == 0)
        {
            return nums[0];
        }

        if (mid % 2 == 0)
        {
            if (nums[mid] == nums[mid - 1])
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
        else
        {
            if (nums[mid] != nums[mid - 1])
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }
    }
    return nums[high];
}

int passed = 0, total = 0;
void check(vector<int> nums, int expected)
{
    total++;
    int got = singleNonDuplicate(nums);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 1, 2, 3, 3, 4, 4, 8, 8}, 2);
    check({3, 3, 7, 7, 10, 11, 11}, 10);
    check({1}, 1);
    check({1, 1, 2}, 2);
    check({2, 3, 3}, 2);
    check({1, 1, 3, 3, 5, 5, 7}, 7);
    check({1, 2, 2, 3, 3}, 1);
    check({1, 1, 2, 2, 3}, 3);
    check({0, 1, 1, 2, 2, 5, 5}, 0);
    check({1, 1, 2, 2, 4, 4, 5, 5, 9}, 9);
    check({7, 7, 8, 8, 9, 10, 10}, 9);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

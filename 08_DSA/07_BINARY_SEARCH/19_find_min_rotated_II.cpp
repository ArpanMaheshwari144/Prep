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
// FIND MINIMUM IN ROTATED SORTED ARRAY II   (LC-154, Hard)
// JOD: Find Min (LC-153) ka bhai. Bas ye badla: yahan number DOHRA sakte hain.
// ============================================================
// Sorted array ko kahin se ghuma diya hai (rotate). Number dohra sakte hain. Sabse chhota NUMBER lautao.
// Jitna ho sake utne kam kadam me.
//
// Example 1:  [1,3,5]       ->  1
// Example 2:  [2,2,2,0,1]   ->  0
// Example 3:  [2,2,2,0,2]   ->  0
//
// 1 <= n <= 5000,  -5000 <= nums[i] <= 5000
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 13
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int findMin(vector<int> &nums)
{
    int low = 0, high = nums.size() - 1;
    while (low < high)
    {
        int mid = low + (high - low) / 2;
        if (nums[mid] > nums[high])
        {
            low = mid + 1;
        }
        else if (nums[mid] < nums[high])
        {
            high = mid;
        }
        else
        {
            high--;
        }
    }
    return nums[high];
}

int passed = 0, total = 0;
void check(vector<int> nums, int expected)
{
    total++;
    int got = findMin(nums);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << endl;
}

int main()
{
    check({1, 3, 5}, 1);
    check({2, 2, 2, 0, 1}, 0);
    check({2, 2, 2, 0, 2}, 0);
    check({3, 4, 5, 1, 2}, 1);
    check({3, 1, 2}, 1);
    check({1}, 1);
    check({2, 2, 2, 2}, 2);
    check({3, 3, 1, 3}, 1);
    check({3, 1, 3, 3, 3}, 1);
    check({10, 1, 10, 10, 10}, 1);
    check({1, 1, 3, 1}, 1);
    check({4, 5, 6, 7, 0, 1, 4}, 0);
    check({-1, -1, -1, -3, -2, -1}, -3);
    cout << endl
         << passed << "/" << total << " passed" << endl;
    return 0;
}

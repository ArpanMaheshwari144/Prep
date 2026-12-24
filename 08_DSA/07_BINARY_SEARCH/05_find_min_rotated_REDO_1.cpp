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
// FIND MINIMUM IN ROTATED SORTED ARRAY   (LC-153, REDO_1)
// ============================================================
// Sorted array ko kahin se ghuma diya hai (rotate). Saare number alag hain. Sabse chhota NUMBER lautao.
// O(log n) chahiye.
//
// Example 1:  [3,4,5,1,2]       ->  1
// Example 2:  [4,5,6,7,0,1,2]   ->  0
// Example 3:  [11,13,15,17]     ->  11   (ghumaya hi nahi)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int findMin(vector<int> &nums)
{
    int low = 0, high = nums.size()-1;
    while(low < high){
        int mid = low + (high-low)/2;
        if(nums[mid] > nums[high]){
            low = mid+1;
        }else{
            high = mid;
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
    check({3, 4, 5, 1, 2}, 1);
    check({4, 5, 6, 7, 0, 1, 2}, 0);
    check({11, 13, 15, 17}, 11);
    check({2, 1}, 1);
    check({1}, 1);
    check({3, 1, 2}, 1);
    check({5, 1, 2, 3, 4}, 1);
    check({2, 3, 4, 5, 1}, 1);
    check({1, 2}, 1);
    check({6, 7, 8, 1, 2, 3, 4, 5}, 1);
    cout << endl
         << passed << "/" << total << " passed" << endl;
    return 0;
}

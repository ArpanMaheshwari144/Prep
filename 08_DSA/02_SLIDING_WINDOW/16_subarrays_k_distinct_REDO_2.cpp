// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// COPY PE (code se PEHLE):
//   DIYA    :
//   SHART   :
//   LAUTANA :
// ============================================================
// SUBARRAYS WITH K DIFFERENT INTEGERS   (LC-992 — REDO_2)
// JOD: Fruit Into Baskets ka bhai, bas ab KITNE poocha hai aur THEEK k
// ============================================================
// nums[] aur k. Kitne lagaatar tukde (subarray) hain jinme THEEK k alag number hon?
//
//   nums = [1,2,1,2,3], k = 2 -> 7
//     kyun: [1,2] [2,1] [1,2] [2,3] [1,2,1] [2,1,2] [1,2,1,2]
//   nums = [1,2,1,3,4], k = 3 -> 3
//     kyun: [1,2,1,3] [2,1,3] [1,3,4]
//
// Tests: 8 (main() me)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(vector<int> &nums, int k)
{
    int i = 0, j = 0, count = 0;
    unordered_map<int, int> mp;

    while (j < nums.size())
    {
        mp[nums[j]]++;
        while (mp.size() > k)
        {
            mp[nums[i]]--;
            if (mp[nums[i]] == 0)
            {
                mp.erase(nums[i]);
            }
            i++;
        }
        count += j - i + 1;
        j++;
    }
    return count;
}

int subarraysWithKDistinct(vector<int> &nums, int k)
{
    return solve(nums, k) - solve(nums, k - 1);
}

// ---------- checker (ise mat chhed) ----------
int passed = 0, total = 0;
void check(vector<int> nums, int k, int expected)
{
    total++;
    int got = subarraysWithKDistinct(nums, k);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 2, 1, 2, 3}, 2, 7);
    check({1, 2, 1, 3, 4}, 3, 3);
    check({1, 1, 1, 1}, 1, 10);
    check({2, 1, 2, 1, 2}, 2, 10);
    check({1, 2, 3, 4, 5}, 1, 5);
    check({1}, 1, 1);
    check({1, 2, 1}, 2, 3);
    check({1, 2, 3}, 4, 0);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

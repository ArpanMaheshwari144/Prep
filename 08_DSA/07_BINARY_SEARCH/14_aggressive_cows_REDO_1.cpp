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
// AGGRESSIVE COWS   (SPOJ AGGRCOW / GFG — REDO_1, sheet BAND, khaali page)
// ============================================================
// Ek lambe kothhe (barn) me n stall hain, stalls[i] = stall ki jagah (number line pe).
// stalls SORTED nahi diye.
// k gaayein hain, har gaay ek alag stall me jaayegi.
// Gaayein ek-doosre se ladti hain, isliye unhe door-door rakhna hai.
// Aisa rakho ki KISI BHI DO gaayon ke beech ki SABSE KAM doori jitni ho sake utni BADI ho.
// Wo sabse kam doori lautao (maximum possible).
//
// Example 1:  stalls = [1, 2, 4, 8, 9],  k = 3   ->  3
//   1, 4, 8 pe rakho: dooriyan 3 aur 4, sabse kam 3. Isse behtar nahi ho sakta.
//
// Example 2:  stalls = [0, 3, 4, 7, 10, 9],  k = 4   ->  3
//   sort: 0 3 4 7 9 10. 0, 3, 7, 10 pe rakho: dooriyan 3, 4, 3 -> sabse kam 3.
//
// Example 3:  stalls = [4, 2, 1, 3, 6],  k = 2   ->  5
//   do hi gaay: ek 1 pe, ek 6 pe.
//
// 2 <= k <= n <= 10^5,  0 <= stalls[i] <= 10^9
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool solve(vector<int> &nums, int k, int mid)
{
    int count = 1, lastPos = nums[0];
    for (int i = 0; i < nums.size(); i++)
    {
        if (nums[i] - lastPos >= mid)
        {
            count++;
            if (count == k)
            {
                return true;
            }
            lastPos = nums[i];
        }
    }
    return false;
}

int aggressiveCows(vector<int> stalls, int k)
{
    sort(begin(stalls), end(stalls));
    int low = 1, high = *max_element(begin(stalls), end(stalls));
    int ans = -1;
    while (low <= high)
    {
        // mid hai distance
        int mid = low + (high - low) / 2;
        if (solve(stalls, k, mid))
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(vector<int> stalls, int k, int expected)
{
    total++;
    int got = aggressiveCows(stalls, k);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   k = " << k << "   got: " << got << "   expected: " << expected << "\n";
    }
}

int main()
{
    check({1, 2, 4, 8, 9}, 3, 3);
    check({0, 3, 4, 7, 10, 9}, 4, 3);
    check({4, 2, 1, 3, 6}, 2, 5);
    check({1, 2}, 2, 1);
    check({5, 1, 9}, 3, 4);
    check({1, 1000000000}, 2, 999999999);
    check({10, 1, 2, 7, 5}, 3, 4);
    check({6, 7, 9, 11, 13, 15}, 4, 2);
    check({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 5, 2);
    check({100, 50, 1, 75, 25}, 3, 49);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

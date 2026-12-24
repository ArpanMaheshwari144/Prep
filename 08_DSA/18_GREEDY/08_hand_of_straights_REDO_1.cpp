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
// HAND OF STRAIGHTS   (LC-846, REDO_1)
// JOD: akela hai, kisi ka bhai nahi.
// ============================================================
// hand[] me patton (cards) ke number diye hain. groupSize diya hai.
// Saare patton ko group me baantna hai. Har group me:
//   - theek groupSize patte hon
//   - number LAGAATAAR hon (jaise 2, 3, 4)
// Koi patta bachna nahi chahiye, har patta ek hi group me jaayega.
// Ho sakta hai to true, nahi to false.
//
//   hand = [1,2,3,6,2,3,4,7,8], groupSize = 3   -> true
//          [1,2,3]  [2,3,4]  [6,7,8]
//
//   hand = [1,2,3,4,5], groupSize = 4           -> false
//          5 patte 4-4 me nahi bant sakte
//
// ---- TEST CASES ----  13 test
//    1. [1,2,3,6,2,3,4,7,8], 3   -> true
//    2. [1,2,3,4,5], 4           -> false
//    3. [1], 1                   -> true
//    4. [5,1,3], 1               -> true
//    5. [1,2,3,4,5,6], 2         -> true
//    6. [1,1,2,2,3,3], 3         -> true
//    7. [1,1,2,3], 2             -> false
//    8. [8,10,12], 3             -> false
//    9. [3,2,1,2,3,4,3,4,5,9,10,11], 3   -> true
//   10. [1,2,4,5], 4             -> false
//   11. [2,1], 2                 -> true
//   12. [1,2,3,3,4,4,5,6], 4     -> true
//   13. [1,1,1,2,2,3], 3         -> false
// ============================================================
#include <bits/stdc++.h>
using namespace std;

bool isNStraightHand(vector<int> &hand, int groupSize)
{
    int n = hand.size();
    if (n % groupSize != 0)
    {
        return false;
    }

    map<int, int> mp;
    for (auto &it : hand)
    {
        mp[it]++;
    }

    while (!mp.empty())
    {
        int curr = mp.begin()->first;
        for (int i = 0; i < groupSize; i++)
        {
            if (mp[curr + i] == 0)
                return false;

            mp[curr + i]--;
            if (mp[curr + i] <= 0)
            {
                mp.erase(curr + i);
            }
        }
    }
    return true;
}

int passed = 0, total = 0;
void check(vector<int> hand, int groupSize, bool expected)
{
    total++;
    bool got = isNStraightHand(hand, groupSize);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << (got ? "true" : "false") << "  expected=" << (expected ? "true" : "false")
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({1, 2, 3, 6, 2, 3, 4, 7, 8}, 3, true);
    check({1, 2, 3, 4, 5}, 4, false);
    check({1}, 1, true);
    check({5, 1, 3}, 1, true);
    check({1, 2, 3, 4, 5, 6}, 2, true);
    check({1, 1, 2, 2, 3, 3}, 3, true);
    check({1, 1, 2, 3}, 2, false);
    check({8, 10, 12}, 3, false);
    check({3, 2, 1, 2, 3, 4, 3, 4, 5, 9, 10, 11}, 3, true);
    check({1, 2, 4, 5}, 4, false);
    check({2, 1}, 2, true);
    check({1, 2, 3, 3, 4, 4, 5, 6}, 4, true);
    check({1, 1, 1, 2, 2, 3}, 3, false);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

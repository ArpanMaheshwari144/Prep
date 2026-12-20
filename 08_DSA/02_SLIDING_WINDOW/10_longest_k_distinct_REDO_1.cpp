// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// LONGEST SUBSTRING WITH AT MOST K DISTINCT CHARACTERS   (LC-340 — REDO_1, khaali page)
// ============================================================
// string s aur int k. sabse LAMBI substring ki LENGTH lauta jisme
// ZYADA SE ZYADA k ALAG (distinct) characters hon.
//
//   s="eceba", k=2  -> 3   ("ece": sirf e, c)
//   s="aa",    k=1  -> 2
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   "eceba",  2   -> 3
//   "aa",     1   -> 2
//   "abcbc",  2   -> 4
//   "aabbcc", 1   -> 2
//   "aabbcc", 2   -> 4
//   "aabbcc", 3   -> 6
//   "a",      0   -> 0
//   "",       3   -> 0
//   "abaccc", 2   -> 4
//   "araaci", 2   -> 4
//   "cbbebi", 3   -> 5
//   "abcde",  10  -> 5
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int longestKDistinct(string s, int k)
{
    unordered_map<char, int> mp;
    int ans = INT_MIN;
    int i = 0, j = 0;
    while (j < s.size())
    {
        mp[s[j]]++;
        while (mp.size() > k)
        {
            mp[s[i]]--;
            if (mp[s[i]] == 0)
            {
                mp.erase(s[i]);
            }
            i++;
        }
        ans = max(ans, j - i + 1);
        j++;
    }
    return ans == INT_MIN ? 0 : ans;
}

// ---- test helper (ise mat chhed) ----
void check(int got, int exp, const string &label)
{
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<pair<pair<string, int>, int>> t = {
        {{"eceba", 2}, 3},
        {{"aa", 1}, 2},
        {{"abcbc", 2}, 4},
        {{"aabbcc", 1}, 2},
        {{"aabbcc", 2}, 4},
        {{"aabbcc", 3}, 6},
        {{"a", 0}, 0},
        {{"", 3}, 0},
        {{"abaccc", 2}, 4},
        {{"araaci", 2}, 4},
        {{"cbbebi", 3}, 5},
        {{"abcde", 10}, 5},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(longestKDistinct(t[i].first.first, t[i].first.second), t[i].second, "case" + to_string(i + 1));
    return 0;
}

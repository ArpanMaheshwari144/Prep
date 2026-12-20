// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// PERMUTATION IN STRING   (LC-567 — REDO_1, khaali page)
// ============================================================
// do string s1 aur s2. TRUE (1) agar s2 me s1 ka koi PERMUTATION
// (wahi letters, kisi bhi kram me) ek substring ke roop me maujood hai.
// warna FALSE (0).
//
//   s1="ab", s2="eidbaooo"  -> 1   ("ba" s2 me hai)
//   s1="ab", s2="eidboaoo"  -> 0
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   "ab",    "eidbaooo"        -> 1
//   "ab",    "eidboaoo"        -> 0
//   "abc",   "bbbca"           -> 1
//   "a",     "a"               -> 1
//   "abc",   "ab"              -> 0
//   "adc",   "dcda"            -> 1
//   "hello", "ooolleoooleh"    -> 0
//   "ab",    "ba"              -> 1
//   "abc",   "cccbbbaaa"       -> 0
//   "abc",   "cbadef"          -> 1
//   "aa",    "aba"             -> 0
//   "xyz",   "afdgzyxksldfm"   -> 1
//   "a",     "b"               -> 0
//   "aab",   "xbaab"           -> 1
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================

#include <bits/stdc++.h>
using namespace std;

bool checkInclusion(string s1, string s2)
{
    unordered_map<char, int> mp1;
    unordered_map<char, int> mp2;
    for (int i = 0; i < s1.size(); i++)
    {
        mp1[s1[i] - 'a']++;
    }

    int i = 0, j = 0;
    while (j < s2.size())
    {
        mp2[s2[j] - 'a']++;
        if (j - i + 1 == s1.size())
        {
            if (mp1 == mp2)
                return true;

            mp2[s2[i] - 'a']--;
            if (mp2[s2[i] - 'a'] == 0)
            {
                mp2.erase(s2[i] - 'a');
            }
            i++;
        }
        j++;
    }
    return false;
}

// ---- test helper (ise mat chhed) ----
void check(int got, int exp, const string &label)
{
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<pair<pair<string, string>, int>> t = {
        {{"ab", "eidbaooo"}, 1},
        {{"ab", "eidboaoo"}, 0},
        {{"abc", "bbbca"}, 1},
        {{"a", "a"}, 1},
        {{"abc", "ab"}, 0},
        {{"adc", "dcda"}, 1},
        {{"hello", "ooolleoooleh"}, 0},
        {{"ab", "ba"}, 1},
        {{"abc", "cccbbbaaa"}, 0},
        {{"abc", "cbadef"}, 1},
        {{"aa", "aba"}, 0},
        {{"xyz", "afdgzyxksldfm"}, 1},
        {{"a", "b"}, 0},
        {{"aab", "xbaab"}, 1},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(checkInclusion(t[i].first.first, t[i].first.second), t[i].second, "case" + to_string(i + 1));
    return 0;
}

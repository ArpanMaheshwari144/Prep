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
// NUMBER OF SUBSTRINGS CONTAINING ALL THREE CHARACTERS   (LC-1358, REDO_1)
// ============================================================
// String s me sirf 'a', 'b', 'c' hain.
// Kitne substring aise hain jinme a, b, c TEENO kam se kam ek baar hon?
//
// Example 1:  "abcabc"   ->  10
// Example 2:  "aaacb"    ->  3    ("aaacb", "aacb", "acb")
// Example 3:  "abc"      ->  1
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 9
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int minWindow(string s, string t)
{
    unordered_map<int, int> mp;
    for (auto &it : t)
    {
        mp[it]++;
    }

    int i = 0, j = 0, count = t.size(), ans = 0;
    while (j < s.size())
    {
        if (mp[s[j]] > 0)
        {
            count--;
        }
        mp[s[j]]--;

        while (count == 0)
        {
            mp[s[i]]++;
            if (mp[s[i]] > 0)
            {
                count++;
            }
            i++;
        }
        ans += i;
        j++;
    }
    return ans;
}

int numberOfSubstrings(string s)
{
    return minWindow(s, "abc");
}

int passed = 0, total = 0;
void check(string s, int expected)
{
    total++;
    int got = numberOfSubstrings(s);
    bool ok = (got == expected);
    if (ok)
        passed++;
    cout << "test " << total << "  got=" << got << "  expected=" << expected
         << (ok ? "   PASS" : "   *** FAIL ***") << endl;
}

int main()
{
    check("abcabc", 10);
    check("aaacb", 3);
    check("abc", 1);
    check("aaa", 0);
    check("ab", 0);
    check("cba", 1);
    check("aabbcc", 4);
    check("abcc", 2);
    check("acbbcac", 11);
    cout << endl
         << passed << "/" << total << " passed" << endl;
    return 0;
}

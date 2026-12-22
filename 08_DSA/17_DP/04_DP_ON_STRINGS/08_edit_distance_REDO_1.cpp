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
// EDIT DISTANCE   (LC-72 — REDO_1, 22-Dec; pehle ~5 min khud, phir sheet ka fisla dabba)
// ============================================================
// Do string word1 aur word2 diye hain. word1 ko word2 me badalna hai.
// Teen kaam kar sakte ho, har ek ka kharcha 1:
//   INSERT (ek char daalo)  ·  DELETE (ek char hatao)  ·  REPLACE (ek char badlo)
// Return: kam se kam kitne kaam lagenge.
//
// Example 1:  word1 = "horse", word2 = "ros"            ->  3
//   horse -> rorse (h ko r)  ->  rose (r hatao)  ->  ros (e hatao)
// Example 2:  word1 = "intention", word2 = "execution"  ->  5
//   intention -> inention (t hatao) -> enention (i ko e) -> exention (n ko x)
//   -> exection (n ko c) -> execution (u daalo)
// Example 3:  word1 = "a", word2 = "ab"                 ->  1
//   b daalo.
//
// 0 <= word1.length, word2.length <= 500, sirf chhote English letters
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
//   aakhri = 500 x 500, 1 second ke andar
// ============================================================
#include <bits/stdc++.h>
using namespace std;

int solve(int i, int j, const string &s1, const string &s2, vector<vector<int>> &dp)
{
    if (i < 0)
    {
        return j + 1;
    }
    if (j < 0)
    {
        return i + 1;
    }

    if (dp[i][j] != -1)
    {
        return dp[i][j];
    }

    if (s1[i] == s2[j])
    {
        return dp[i][j] = 0 + solve(i - 1, j - 1, s1, s2, dp);
    }
    return dp[i][j] = 1 + min({solve(i - 1, j, s1, s2, dp),
                               solve(i, j - 1, s1, s2, dp),
                               solve(i - 1, j - 1, s1, s2, dp)});
}

int minDistance(string word1, string word2)
{
    int n = word1.size();
    int m = word2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solve(n - 1, m - 1, word1, word2, dp);
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(string a, string b, int expected)
{
    total++;
    auto start = chrono::steady_clock::now();
    int got = minDistance(a, b);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - start).count();
    string naam = a.size() > 20 ? "500 x 500" : "\"" + a + "\", \"" + b + "\"";
    if (got == expected && sec <= 1.0)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else if (got == expected)
        cout << "FAIL  test " << total << "   " << naam << "   sahi, par " << sec << " sec laga (1 se zyada)\n";
    else
        cout << "FAIL  test " << total << "   " << naam << "   got: " << got << "   expected: " << expected << "\n";
}

// bada test: har baar same string banegi
string bigInput(unsigned long long x)
{
    string s;
    for (int i = 0; i < 500; i++)
    {
        x = x * 6364136223846793005ULL + 1442695040888963407ULL;
        s += (char)('a' + (x >> 33) % 26);
    }
    return s;
}

int main()
{
    check("horse", "ros", 3);
    check("intention", "execution", 5);
    check("a", "ab", 1);
    check("", "", 0);
    check("abc", "abc", 0);
    check("", "abc", 3);
    check("abcd", "", 4);
    check("ab", "ba", 2);
    check("kitten", "sitting", 3);
    check("sunday", "saturday", 3);
    check("abc", "xyz", 3);
    check(bigInput(7), bigInput(99), 447);
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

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
// COUNTING BITS   (LC-338 — REDO_1, 23-Dec)
// JOD: sheet 11 me AKELA hai. Copy pe 0 se 8 tak binary likh, ek number ko apne se chhote se jod.
// ============================================================
// Ek number n diya. ans[] lautao jiski lambai n + 1 ho, jahan
// ans[i] = i ke binary roop me kitne 1 hain (0 se n tak har i ke liye).
//
//   n = 5  ->  [0,1,1,2,1,2]
//              0 = 0, 1 = 1, 2 = 10, 3 = 11, 4 = 100, 5 = 101
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   n = 0    -> [0]
//   n = 1    -> [0,1]
//   n = 2    -> [0,1,1]
//   n = 3    -> [0,1,1,2]
//   n = 5    -> [0,1,1,2,1,2]
//   n = 8    -> [0,1,1,2,1,2,2,3,1]
//   n = 10   -> [0,1,1,2,1,2,2,3,1,2,2]
//   n = 15   -> [0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4]
//   n = 16   -> [0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1]
//   n = 20   -> [0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4,1,2,2,3,2]
// ============================================================
#include <bits/stdc++.h>
using namespace std;

vector<int> countBits(int n)
{
    vector<int> ans(n + 1);
    for (int i = 0; i <= n; i++)
    {
        if (i % 2 != 0)
        {
            ans[i] = ans[i / 2] + 1;
        }
        else
        {
            ans[i] = ans[i / 2];
        }
    }
    return ans;
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(int n, vector<int> expected)
{
    total++;
    vector<int> got = countBits(n);
    if (got == expected)
    {
        passed++;
        cout << "PASS  n = " << n << "\n";
    }
    else
    {
        cout << "FAIL  n = " << n << "  got: [";
        for (int i = 0; i < (int)got.size(); i++)
            cout << got[i] << (i + 1 < (int)got.size() ? "," : "");
        cout << "]\n";
    }
}

int main()
{
    check(0, {0});
    check(1, {0, 1});
    check(2, {0, 1, 1});
    check(3, {0, 1, 1, 2});
    check(5, {0, 1, 1, 2, 1, 2});
    check(8, {0, 1, 1, 2, 1, 2, 2, 3, 1});
    check(10, {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2});
    check(15, {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4});
    check(16, {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1});
    check(20, {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2});
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

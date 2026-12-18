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
// REMOVE K DIGITS   (LC-402 — NAYA KONA, khaali page; pehle video, phir code)
// ============================================================
// Ek number string num diya (sirf digit), aur k.
// num me se THEEK k digit hatao, taaki jo number bache wo SABSE CHHOTA ho.
// Bache digit ka kram (order) wahi rahega, sirf hatana hai, aage-peeche nahi karna.
// Aage ke zero hata do ("0200" -> "200"). Kuch na bache to "0" lautao.
//
// Example 1:  num = "1432219", k = 3   ->  "1219"
//   4, 3 aur ek 2 hatao: 1 2 1 9 bacha.
// Example 2:  num = "10200", k = 1     ->  "200"
//   1 hatao: "0200", aage ka zero gaya -> "200".
// Example 3:  num = "10", k = 2        ->  "0"
//   dono hat gaye, kuch nahi bacha.
//
// 1 <= k <= num.length <= 10^5, num me aage zero nahi (sirf "0" ho sakta)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 12
// ============================================================
#include <bits/stdc++.h>
using namespace std;

string removeKdigits(string num, int k)
{
    stack<char> st;
    for (int i = 0; i < num.size(); i++)
    {
        // stack me chhote elements hi honge
        while (!st.empty() && k > 0 && st.top() - '0' > num[i] - '0')
        {
            st.pop();
            k--;
        }
        st.push(num[i]);
    }

    // agar abhi bhi k hai to stack me se element nikaalo
    while (k > 0)
    {
        st.pop();
        k--;
    }

    if (st.empty())
    {
        return "0";
    }

    // ans me push kar sab, lekin stack se reverse me aayegi string
    string ans = "";
    while (!st.empty())
    {
        ans += st.top();
        st.pop();
    }

    // ab maan, stack se reverse aaye; ye wala example chalao: 10200 me stack me kya raha? 0200, ab kya niklega? 0020, to bas samjho
    while (ans.size() != 0 && ans.back() == '0')
    {
        ans.pop_back();
    }

    if (ans.size() > 0)
    {
        reverse(begin(ans), end(ans));
        return ans;
    }
    return "0";
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
int passed = 0, total = 0;
void check(string num, int k, string expected)
{
    total++;
    string got = removeKdigits(num, k);
    if (got == expected)
    {
        passed++;
        cout << "PASS  test " << total << "\n";
    }
    else
    {
        cout << "FAIL  test " << total << "   num = " << num << "  k = " << k << "   got: \"" << got << "\"   expected: \"" << expected << "\"\n";
    }
}

int main()
{
    check("1432219", 3, "1219");
    check("10200", 1, "200");
    check("10", 2, "0");
    check("9", 1, "0");
    check("112", 1, "11");
    check("12345", 2, "123");
    check("54321", 2, "321");
    check("100200", 1, "200");
    check("1111", 2, "11");
    check("1234567890", 9, "0");
    check("43214321", 4, "1321");
    check("10001", 4, "0");
    cout << "\n"
         << passed << "/" << total << " PASS\n";
    return 0;
}

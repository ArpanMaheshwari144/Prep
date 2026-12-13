// ============================================================
// PEHLE YE (har problem pe, 30 sec)
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree? intervals? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE -> "baar-baar SAME kya nikal raha?" -> STORE -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" -> X me jo THI HI NAHI, wo line kya? (edge wahin)
//   6. Code ke BAAD: pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// COPY PE PEHLE (ye teen line chat me bhej, phir code):
//   (1) chhota example + haath ka jawab:
//   (2) bada example + haath ka jawab:
//   (3) tareeka:
// ============================================================
// ENCODE AND DECODE STRINGS  (LC-271)   NAYA MAAL (13-Dec)
// ============================================================
// Strings ki ek list di hai. Do function likho:
//   encode(list)  -> sabko jod ke EK string banao (taar se bhejne ke liye)
//   decode(str)   -> us ek string se wahi list wapas banao, bilkul waisi
// Strings me KOI BHI akshar ho sakta hai: '#', ',', number, space, khaali string bhi.
// Test me sirf ye dekha jaata hai: decode(encode(list)) == list.
//
//   ["lint","code","love","you"]  -> wapas wahi
//   ["we","say",":","yes"]        -> wapas wahi
//   []                            -> []
//   [""]                          -> [""]
//   ["",""]                       -> ["",""]
//   ["a#b","#","##"]              -> wapas wahi
//   ["12#ab","3"]                 -> wapas wahi
//   ["hello world"," "]           -> wapas wahi
//   ["a,b","c,,d"]                -> wapas wahi
//   [lamba string (100 'x')]      -> wapas wahi
// ============================================================

#include <bits/stdc++.h>
using namespace std;

string encode(vector<string> &strs)
{
    // tera code yahan
    return "";
}

vector<string> decode(string s)
{
    // tera code yahan
    return {};
}

// ─── TESTS (isko haath mat lagana) ──────────────────────────
void check(vector<string> in, int t)
{
    vector<string> got = decode(encode(in));
    cout << "T" << t << ": " << (got == in ? "PASS" : "FAIL") << "\n";
}

int main()
{
    check({"lint", "code", "love", "you"}, 1);
    check({"we", "say", ":", "yes"}, 2);
    check({}, 3);
    check({""}, 4);
    check({"", ""}, 5);
    check({"a#b", "#", "##"}, 6);
    check({"12#ab", "3"}, 7);
    check({"hello world", " "}, 8);
    check({"a,b", "c,,d"}, 9);
    check({string(100, 'x')}, 10);
    return 0;
}

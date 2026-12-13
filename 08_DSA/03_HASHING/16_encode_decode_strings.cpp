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

// ─── DRY RUN (Arpan, 13-Dec): {"Hello", "World"} ─────────────
// ENCODE: har string ke aage "lambai#" lagao
//   "Hello" -> 5 + '#' + Hello  = "5#Hello"
//   "World" -> 5 + '#' + World  = "5#World"
//   encoded = "5#Hello5#World"
//
// DECODE: "5#Hello5#World"
//   index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13
//   char :  5 # H e l l o 5 # W o  r  l  d
//   i=0: '5' -> len = 0*10 + 5 = 5, i=1 pe '#' -> ruko, i++ -> i=2
//        substr(2, 5) = "Hello", i = 2 + 5 = 7
//   i=7: '5' -> len = 5, i=8 pe '#' -> i=9
//        substr(9, 5) = "World", i = 9 + 5 = 14 = size -> khatam
//   ans = {"Hello", "World"}
//
// Do digit wali lambai (jaise 55 akshar ki string): "55#....."
//   '5' -> len = 0*10 + 5 = 5,  phir '5' -> len = 5*10 + 5 = 55,  phir '#' -> ruko
//   isliye len = len * 10 + digit (ek-ek digit jod ke poora number)
//
// '#' string ke ANDAR ho to? ("a#b", "#motu_bhai#")
//   "a#b" -> "3#a#b". '#' sirf lambai ke baad dhoondhte hain; uske baad seedha
//   len akshar utha lete (substr), andar ka '#' kabhi dekha hi nahi jaata.
// ────────────────────────────────────────────────────────────

string encode(vector<string> &strs)
{
    string encoded;

    for (auto &it : strs)
    {
        encoded += to_string(it.size()); // lambai pehle: "5"
        encoded += '#';                  // lambai khatam ka nishaan
        encoded += it;                   // phir asli string: "Hello"
    }
    // cout << encoded << endl;
    return encoded;
}

vector<string> decode(string s)
{
    vector<string> ans;
    int i = 0;
    while (i < s.size())
    {
        int len = 0;
        while (s[i] != '#') // '#' tak saare digit = lambai
        {
            len = len * 10 + (s[i] - '0'); // "55" -> 5, phir 5*10 + 5 = 55
            i++;
        }
        i++; // '#' ko chhodo, ab asli string shuru

        string temp = s.substr(i, len); // seedha len akshar utha lo, andar '#' ho to bhi
        ans.push_back(temp);
        i += len; // agli string ki lambai pe koodo
    }
    return ans;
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
    check({"Claude", "loves", "Arpan", "#motu_bhai#"}, 11);
    check({"Hello", "World"}, 12);
    return 0;
}

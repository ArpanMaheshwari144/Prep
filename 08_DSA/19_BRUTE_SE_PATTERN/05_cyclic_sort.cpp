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
// CYCLIC SORT   (NAYA; 04_shift_phir_swap ki pehli seedhi, 20-Dec)
// ============================================================
// Array me 1 se n tak ke number hain, har number ek baar, ulta-pulta.
// Ise sort karo (chhote se bade), sort() NAHI, sirf SWAP se, O(n).
// Saath me batao: KITNE swap lage.
//
// Example 1:  [3, 2, 1, 4, 5]  ->  sorted [1,2,3,4,5], swap = 1   (3 aur 1)
// Example 2:  [5, 3, 2, 1, 4]  ->  sorted [1,2,3,4,5], swap = 3
// Example 3:  [1, 2, 3]        ->  sorted [1,2,3],     swap = 0
//
// (Seekhne ke liye: YouTube "cyclic sort" — Striver / Kunal Kushwaha / koi bhi.)
//
// Tests (neeche main() me, khud PASS/FAIL batayega): 10
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// arr ko yahin sort kar, aur jitne swap kiye wo lauta
int cyclicSort(vector<int> &arr)
{
    int swaps = 0;
    int i = 0;
    while (i < arr.size())
    {
        if (i + 1 != arr[i])
        {
            int index = arr[i] - 1;
            swap(arr[i], arr[index]);
            swaps++;
        }
        else if (i + 1 == arr[i])
            i++;
    }
    return swaps;
}

// ---- test helper (ise mat chhed) ----
int passed = 0, total = 0;
void check(vector<int> arr, int expSwaps)
{
    total++;
    vector<int> sorted = arr;
    sort(sorted.begin(), sorted.end());
    int got = cyclicSort(arr);
    bool ok = (got == expSwaps && arr == sorted);
    if (ok)
        passed++;
    cout << "test " << total << "  swaps got=" << got << " exp=" << expSwaps
         << (arr == sorted ? "  (sorted)" : "  (SORT NAHI HUA)")
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    check({3, 2, 1, 4, 5}, 1);
    check({5, 3, 2, 1, 4}, 3);
    check({1, 2, 3}, 0);
    check({1}, 0);
    check({2, 1}, 1);
    check({2, 3, 1}, 2);
    check({4, 3, 2, 1}, 2);
    check({2, 1, 4, 3, 6, 5}, 3);
    check({6, 5, 4, 3, 2, 1}, 3);
    check({2, 3, 4, 5, 1}, 4);
    cout << "\n"
         << passed << "/" << total << " passed\n";
    return 0;
}

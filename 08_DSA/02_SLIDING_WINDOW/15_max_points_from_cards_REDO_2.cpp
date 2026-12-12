// ============================================================
// PEHLE YE (har problem pe, 30 sec):
//   1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
//   2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
//   3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
//   4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
//   5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
//   6. Code ke BAAD, submit se pehle: us pattern block ki ★ EDGE line + ek chhota dushman-example chalao
// ============================================================
// MAXIMUM POINTS YOU CAN OBTAIN FROM CARDS   (LC-1423 — REDO_2, khaali page)
// ============================================================
// cardPoints[] ek row me cards. EXACTLY k cards lene hain,
// PAR sirf row ke DONO ENDS se (front se ya back se, koi bhi combo).
// li gayi cards ka SUM MAXIMIZE karo -> wahi return.
//
//   [1,2,3,4,5,6,1], k=3  -> 12   (back se 3: 1+6+5)
//
// Tests (neeche main() me, khud PASS/FAIL batayega):
//   [1,2,3,4,5,6,1],          k=3  -> 12
//   [2,2,2],                  k=2  -> 4
//   [9,7,7,9,7,7,9],          k=7  -> 55
//   [1,1000,1],               k=1  -> 1
//   [1,79,80,1,1,1,200,1],    k=3  -> 202
//   [100,40,17,9,73,75],      k=3  -> 248
//   [5],                      k=1  -> 5
//   [1,2,3],                  k=1  -> 3
//   [3,1,2],                  k=2  -> 5
//   [10,1,1,1,10],            k=2  -> 20
//   [1,1,100,1,1],            k=4  -> 103
//   [4,3,2,1,5,6,7,8],        k=4  -> 26
// ============================================================
// COPY GATE (code se PEHLE chat me teen line):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab tareeka:
// ============================================================

#include <bits/stdc++.h>
using namespace std;

int minSumK(vector<int> &nums, int k)
{
    int i = 0, j = 0, sum = 0, minSum = INT_MAX;
    while (j < nums.size())
    {
        sum += nums[j];
        if (j - i + 1 >= k)
        {
            minSum = min(minSum, sum);
            sum -= nums[i];
            i++;
        }
        j++;
    }
    return minSum;
}

int maxScore(vector<int> &cardPoints, int k)
{
    int totalSum = 0;
    for (auto &it : cardPoints)
    {
        totalSum += it;
    }

    if (cardPoints.size() - k <= 0)
    {
        return totalSum;
    }

    int minSum = minSumK(cardPoints, cardPoints.size() - k);
    return totalSum - minSum;
}

// ---- test helper (ise mat chhed) ----
void check(int got, int exp, const string &label)
{
    cout << label << " -> got " << got << " | exp " << exp
         << (got == exp ? "   PASS" : "   *** FAIL ***") << "\n";
}

int main()
{
    vector<pair<vector<int>, pair<int, int>>> t = {
        {{1, 2, 3, 4, 5, 6, 1}, {3, 12}},
        {{2, 2, 2}, {2, 4}},
        {{9, 7, 7, 9, 7, 7, 9}, {7, 55}},
        {{1, 1000, 1}, {1, 1}},
        {{1, 79, 80, 1, 1, 1, 200, 1}, {3, 202}},
        {{100, 40, 17, 9, 73, 75}, {3, 248}},
        {{5}, {1, 5}},
        {{1, 2, 3}, {1, 3}},
        {{3, 1, 2}, {2, 5}},
        {{10, 1, 1, 1, 10}, {2, 20}},
        {{1, 1, 100, 1, 1}, {4, 103}},
        {{4, 3, 2, 1, 5, 6, 7, 8}, {4, 26}},
    };
    for (int i = 0; i < (int)t.size(); i++)
        check(maxScore(t[i].first, t[i].second.first), t[i].second.second, "case" + to_string(i + 1));
    return 0;
}

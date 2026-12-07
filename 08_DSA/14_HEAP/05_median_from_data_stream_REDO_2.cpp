// ============================================================
// PEHLE YE (har problem pe, 30 sec):
// 1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
// 2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
// 3. Kisi ka LABEL mat lo -> khud dekho: sach me aisa hai?
// 4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
// 5. "X jaisa hai, bas ye badla" laga -> X me jo THI HI NAHI, wo line kya hai? (edge wahin)
// 5b. Code se PEHLE: COPY PE CHALAO, sabse chhota example (2 min)
// 6. Code ke BAAD: us pattern block ki EDGE line + ek chhota dushman-example chalao
// ============================================================
// FIND MEDIAN FROM DATA STREAM   (LC-295)   -- REDO_2 (blank, 7-Dec)
// ============================================================
// Numbers ek-ek karke aate rehte (stream). Kabhi bhi median poocha
// jaa sakta -- ab tak ke saare numbers ka.
//   median = sorted me beech wala.  odd -> beech ek ; even -> beech ke DO ka average.
//
//   addNum(x)    -> stream me naya number daalo.
//   findMedian() -> ab tak ke saare numbers ka median (double).
//
// ---- TEST (10 case) ----
//   case1  add(1)                                  -> 1.0
//   case2  add(2)                                  -> 1.5   (1,2)
//   case3  add(3)                                  -> 2.0   (1,2,3)
//   case4  [fresh] add 5, 15, 1, 3                 -> 4.0
//   case5  [fresh] add 2, 2, 2                     -> 2.0
//   case6  [fresh] add 1, 3, 5, 8, 15              -> 5.0
//   case7  [fresh] add 10, 9, 8, 7, 6, 5           -> 7.5   (ulta kram me aaye)
//   case8  [fresh] add -1, -2, -3, -4              -> -2.5
//   case9  [fresh] add -5, 10                      -> 2.5
//   case10 [fresh] add 2000000000, 2000000000      -> 2000000000.0
// ============================================================

#include <bits/stdc++.h>
using namespace std;

class MedianFinder
{
public:
    priority_queue<double> maxHeap;
    priority_queue<double, vector<double>, greater<double>> minHeap;
    MedianFinder()
    {
    }

    void addNum(int num)
    {
        if (maxHeap.empty() || maxHeap.top() >= num)
        {
            maxHeap.push(num);
        }
        else
        {
            minHeap.push(num);
        }

        if (maxHeap.size() < minHeap.size())
        {
            double it = minHeap.top();
            minHeap.pop();
            maxHeap.push(it);
        }
        else if (maxHeap.size() > minHeap.size() + 1)
        {
            double it = maxHeap.top();
            maxHeap.pop();
            minHeap.push(it);
        }
    }

    double findMedian()
    {
        if (maxHeap.size() == minHeap.size())
            return (maxHeap.top() + minHeap.top()) / 2.0;
        return maxHeap.top();
    }
};

// ---- test helper (ise mat chhed) ----
void check(double got, double exp, const string &label)
{
    bool ok = fabs(got - exp) < 1e-6;
    cout << label << " -> got " << got << " | exp " << exp
         << (ok ? "   PASS" : "   *** FAIL ***") << "\n";
}

MedianFinder build(const vector<int> &v)
{
    MedianFinder m;
    for (int x : v)
        m.addNum(x);
    return m;
}

int main()
{
    MedianFinder m1;
    m1.addNum(1);
    check(m1.findMedian(), 1.0, "case1");
    m1.addNum(2);
    check(m1.findMedian(), 1.5, "case2");
    m1.addNum(3);
    check(m1.findMedian(), 2.0, "case3");

    {
        MedianFinder m = build({5, 15, 1, 3});
        check(m.findMedian(), 4.0, "case4");
    }
    {
        MedianFinder m = build({2, 2, 2});
        check(m.findMedian(), 2.0, "case5");
    }
    {
        MedianFinder m = build({1, 3, 5, 8, 15});
        check(m.findMedian(), 5.0, "case6");
    }
    {
        MedianFinder m = build({10, 9, 8, 7, 6, 5});
        check(m.findMedian(), 7.5, "case7");
    }
    {
        MedianFinder m = build({-1, -2, -3, -4});
        check(m.findMedian(), -2.5, "case8");
    }
    {
        MedianFinder m = build({-5, 10});
        check(m.findMedian(), 2.5, "case9");
    }
    {
        MedianFinder m = build({2000000000, 2000000000});
        check(m.findMedian(), 2000000000.0, "case10");
    }
    return 0;
}

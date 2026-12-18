## PATTERN 19 — SORT + BOUND (7-Dec, naya)

> [!CAUTION]
> ## Arpan bhai, ye SORT + BOUND hai.
>
> **Aasaan shabdon me:** har bande ke liye "kitne usse pehle / baad" ginna hai, to list ek baar SORT karo, phir har ginti `lower_bound` / `upper_bound` se.
>
> **Yaad hai?** 5-Dec raat, thake hue bhi, copy pe [4,7] pe khade hoke khud nikaala: 5 - 1 - 1 = 3. Aur 6-Dec tune kaha: "sabse pehle sawaal samjho, seedha pattern pe mat koodo."

**Is file ke upar:** kab · bound ki table kahan

<br>

---

<br>

> [!IMPORTANT]
> **KAB:** har cheez (banda / interval) ke liye "kitne usse chhote / pehle / baad" GINNA hai. Brute = har ek pe khade hoke baaki sab gino (n^2).
>
> Baar-baar SAME kaam = har baar poori list ghoomna -> list ek baar SORT karke rakho, phir har ginti BOUND se (log n). Kul n log n.

<br>

---

<br>

- Bound ki ungli table + "pehle khatam / baad shuru" = [03_TRICKS](00_SHURUAAT/03_TRICKS.md). Pehchaan ka tareeka = [02_BRUTE](00_SHURUAAT/02_BRUTE.md).
- Pehla sawaal: MAXIMUM TEAM SIZE (Walmart OA). Aur aise sawaal aayein to yahin judenge.

<br>

---

<br>

#### ── AKELA SAWAAL (koi parivaar nahi): sort + lower / upper bound se ginti ──

> [!CAUTION]
> **Arpan bhai, ye AKELA hai, iski apni trick: har bande pe khade ho. Sab me se wo hatao jo uske aane se PEHLE khatam, aur jo uske jaane ke BAAD shuru.**
> Khaas lines:
> ```
> Maximum Team Size (Walmart OA)
> sort(s);                                           (saare start)
> sort(e);                                           (saare end)
> int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();       (pehle khatam)
> int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());   (baad me shuru)
> ans = max(ans, n - up - lb);
> ```
> Copy pe likh: tera 5-Dec wala [4,7] pe khada: 5 - 1 - 1 = 3. Kaun pehle khatam, kaun baad me shuru?

### ▸ MAXIMUM TEAM SIZE (HackerRank, Walmart OA 5-Dec)

Code: [19_BRUTE_SE_PATTERN/01_maximum_team_size.cpp](../19_BRUTE_SE_PATTERN/01_maximum_team_size.cpp). Na intervals ka sawaal, na two pointer: har bande pe khade hoke ginti, ginti tez = sort + bound.

**SAWAAL**

n employees, i-th `startTime[i]` se `endTime[i]` tak kaam karta hai.
Do employee tabhi baat kar sakte hain jab unke working hours OVERLAP karein.
Team tabhi banti jab team ka KAM SE KAM EK employee baaki SAB se baat kar sake.
Aisi team ka maximum size lautao.

**Example 1**
```
Input:  start = [1,6,4,3,1], end = [2,7,5,8,2]
Output: 3
Kyun:   index :   0      1      2      3      4
        banda : [1,2]  [6,7]  [4,5]  [3,8]  [1,2]
        banda [3,8] ke ghanton me [4,5] aur [6,7] aate -> team {[3,8], [4,5], [6,7]} = 3.
        dono [1,2] to 3 se pehle hi khatam, [3,8] se baat nahi. unki apni team sirf 2.
```

**Example 2**
```
Input:  start = [1,2], end = [3,4]
Output: 2
Kyun:   [1,3] aur [2,4] dono 2 se 3 tak saath kaam karte, baat ho jaati.
        dono ek team = 2.
```

**Example 3**
```
Input:  start = [1,5], end = [2,6]
Output: 1
Kyun:   [1,2] 2 pe khatam, [5,6] 5 pe shuru. kabhi saath nahi, baat nahi.
        team me sirf ek banda = 1.
```

<details><summary>TASVEER (bande ki timeline) (dry run ke baad khol)</summary>

```
time:  1  2  3  4  5  6  7  8
0      [==]                        1 -> 2
4      [==]                        1 -> 2
3            [==================]  3 -> 8   <- X: iske andar 4-5 aur 6-7 aate
2               [==]               4 -> 5
1                     [==]         6 -> 7
```

</details>

**████████████  COPY PEN PEHLE (redo ke din yahin se, code baad me)  ████████████**

> [!WARNING]
> **Arpan bhai, sab bhool ja.**
>
> **▸ COPY PE LIKH** (har banda = (start, end), us ghante se us ghante tak kaam; baat tabhi jab ghante OVERLAP karein; team me kam se kam EK banda X baaki SAB se baat kare)
>
> ```
> index:    0      1      2      3      4
> banda : [1,2]  [6,7]  [4,5]  [3,8]  [1,2]
> ```
>
> **▸ AANKH SE DEKH**
>
> ```
> 3   ->  X = [3,8], uske ghanton ke andar [4,5] aur [6,7]  ->  team {[3,8], [4,5], [6,7]}
> ```
>
> **▸ CODE KI TARAH CHAL** (ek-ek bande ko X maan, gin X se kaun baat NAHI kar sakta)
>
> ```
> X = [1,2]   [6,7] [4,5] [3,8] teeno 2 ke baad shuru, baat nahi     team = 5 - 3 = 2
> X = [3,8]   dono [1,2] 3 se pehle hi khatam, baat nahi              team = 5 - 2 = 3
> har X pe baaki SAB ko ek-ek karke dekha (n^2)  ->  ?
> ```
>
> **▸ PATTERN AAYA?** Haan -> seedha code likh. Nahi -> ye do sawaal copy pe likh:
> 1. Baat nahi karne wale do tarah ke: X ke start se PEHLE khatam, aur X ke end ke BAAD shuru. "Pehle khatam" ginne ke liye kis cheez ki list chahiye, ENDS ya STARTS? "Baad shuru" ke liye kaunsi?
> 2. Wo list ek baar sorted rakh lo to ye ginti ek jhatke me kaise? Kaunsa bound, kis list pe, aur bound INDEX deta ya ginti?
>
> <details><summary>Copy pe likh liya? Ab milao</summary>
>
> - **`s`, `e` dono sort** (ek baar), phir har X pe do bound.
> - **pehle khatam = `lower_bound(ENDS, X.start)`** (index = ginti, kyunki shuru se gin rahe).
> - **baad shuru = `n - upper_bound(STARTS, X.end)`**: bound INDEX deta, ginti = n - index.
> - **team = `n - lb - up`**, sabka max.
> - Dushman: `[1,100] [200,201] [200,202] [200,203]`. Sirf sabse LAMBA [1,100] ko X banaya to team kitni? [200,201] ko banaya to? STARTS = [1, 200, 200, 200] me `upper_bound(201)` ka index kya, aur 201 ke baad shuru kitne? Index aur ginti ek hi cheez hai?
>
> </details>
>
> <details><summary>$\color{#FF4D4D}{\large\pmb{\mathbf{Pehle\ kahan\ fisla\ tha}}}$ (dry run ke baad khol)</summary>
>
> start / end dekhte hi intervals family, line sweep pe kooda (2 aaya, chahiye 3) · sirf sabse bada dabba X banaya · `lower_bound` STARTS pe, `upper_bound` ENDS pe (test 4 `[1,3] [2,4]` pe 1) · `upper_bound(201) = 0` bola (index aur ginti mila di)
>
> (6-Dec, pehli baar) sorted starts `[1,2,4,6,8]` pe socha `upper_bound(3)` "4 6 8" dega, yaani bade wale / unki ginti. Asal me wo INDEX deta: 2. Bade kitne = n - index = 5 - 2 = 3. `lower_bound` = pehla index jahan `>=`, `upper_bound` = pehla index jahan `>`.
>
> </details>

<details><summary>DRY RUN (start = [1,6,4,3,1], end = [2,7,5,8,2], n = 5) (dry run ke baad khol)</summary>

```
sorted ENDS   = [2, 2, 5, 7, 8]
sorted STARTS = [1, 1, 3, 4, 6]

X        pehle khatam                 baad shuru                         team
         lower_bound(ENDS, X.start)   n - upper_bound(STARTS, X.end)     n - dono
[1,2]    lb(1) = 0                    5 - ub(2)=2  -> 3                  5-0-3 = 2
[6,7]    lb(6) = 3                    5 - ub(7)=5  -> 0                  5-3-0 = 2
[4,5]    lb(4) = 2                    5 - ub(5)=4  -> 1                  5-2-1 = 2
[3,8]    lb(3) = 2                    5 - ub(8)=5  -> 0                  5-2-0 = 3   <- max
[1,2]    lb(1) = 0                    5 - ub(2)=2  -> 3                  5-0-3 = 2
                                                                        jawab = 3
```

</details>

<details><summary>DRY RUN 2 — DUSHMAN (start = [1,200,200,200], end = [100,201,202,203], n = 4; 7-Dec copy pe) (dry run ke baad khol)</summary>

```
sorted ENDS   = [100, 201, 202, 203]
sorted STARTS = [1, 200, 200, 200]

X            pehle khatam              baad shuru                          team
             lower_bound(ENDS, start)  4 - upper_bound(STARTS, end)        4 - dono
A [1,100]    lb(1)   = 0               4 - ub(100) = 4 - 1 = 3              4-0-3 = 1   <- sabse LAMBA, team sabse CHHOTI
B [200,201]  lb(200) = 1               4 - ub(201) = 4 - 4 = 0              4-1-0 = 3
C [200,202]  lb(200) = 1               4 - ub(202) = 4 - 4 = 0              4-1-0 = 3
D [200,203]  lb(200) = 1               4 - ub(203) = 4 - 4 = 0              4-1-0 = 3
                                                                           jawab = 3
ub(201) = 4 = INDEX (koi 201 se bada nahi -> n). "baad shuru" = 4 - 4 = 0. Index aur ginti alag.
```

</details>

**CODE** (tera, 7-Dec, 12/12)
```cpp
int maxTeamSize(vector<int> &startTime, vector<int> &endTime)
{
    int n = startTime.size();
    vector<int> s = startTime, e = endTime;
    sort(s.begin(), s.end());
    sort(e.begin(), e.end());

    int ans = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        // starttime ko dekhna hai, end me kitne khatam ho rahe hain
        int lb = lower_bound(begin(e), end(e), startTime[i]) - e.begin();

        // endtime ko dekhna hai, start me
        int up = n - (upper_bound(begin(s), end(s), endTime[i]) - s.begin());
        // ★ n - index: bound INDEX deta, ginti nahi. starts [1,200,200,200] pe upper_bound(201) = 4 (index),
        // ★ 201 ke baad shuru = 4 - 4 = 0. Index ko hi ginti maana to 4 aata = galat
        ans = max(ans, n - up - lb);
    }
    return ans;
}
```

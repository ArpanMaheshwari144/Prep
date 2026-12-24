# PATTERN SHEET (gate ki chaabi)

Purani dono sheet (28-Oct + PATTERN_SHEET_2) ki har line ek-ek milayi: baaki sab yahan pehle se kisi roop me thi, jo nahi thi wo apne sawaal me jod di (7-Nov). Yahan har sawaal = sawaal + e.g. + kyun, phir tera poora code saamne.
Example, trace aur code ke comment purani sheet se SAME TO SAME uthaye hain. TAREEKA ki jo line code me pehle se thi wo hati, baaki rakhi. Ab har block me ek CHAABI line hai (sirf sawaal ka asli crux; purani galti / order / <= / default value WARNING me).
7-Nov: AUGUST (29-Aug) wala saancha wapas: sawaal ke NAAM ke saath hi "= kiska bhai / kaunsa pattern" (code ke neeche "SAME" nahi), uske neeche SAAR / KEY / galti ka dabba, phir tera code (comment usi line pe).

<h1 align="center">DSA PATTERN SHEET</h1>

> Upar: PEHLE YE (n kitna se shuru) · DECISION · EDGE kyun · NAAM-SE-CONFUSE A-E · MATHS KA KHEL. Neeche: 18 pattern, har sawaal = sawaal + e.g. + kyun, phir tera poora code.

---

## ★ PEHLE YE — har problem pe (30 sec)

```
0. n kitna? (constraint)
     n <= 20     ->  saare raaste chalenge (backtracking, 2^n)
     n <= 1000   ->  n^2 chalega
     n <= 10^5   ->  n log n ya n (sort, SW, 2 pointer, BS, heap)
1. INPUT dekho, story nahi: sorted? "K"? negatives? grid? tree/node? intervals? edges? -> family shortlist
2. Shabd pakdo: SUBARRAY / SUBSEQUENCE / SUBSET ?  ·  MAX / MIN / COUNT / EXACT ?
3. Kisi ka LABEL mat lo ("reel ne SW bola") -> khud dekho: sach me aisa hai?
4. Pattern nahi aaya -> BRUTE likho -> "baar-baar SAME kya nikal raha?" -> use STORE karo -> wo DS = pattern
5. "X jaisa hai, bas ye badla" laga -> poochho: X me jo THI HI NAHI, wo line kya hai? (edge wahin)
5b. Code se PEHLE: COPY PE CHALAO, sabse chhota example (2 min). Sheet ka "COPY PEN PEHLE" dabba dekh: wahi detail fisalti hai
5c. Pehle CHHOTE example pe code saaf karo, phir BADE example pe chalao. Chhote me sahi lagne wali cheez bade me
    toot sakti (Okta 8-Dec: 3 din pe "2 x first" sahi laga, kyunki wahan 2 DIKHA; GINNA tha. 5 din 10 9 10 9 10
    pe pakda gaya). Library ka nahi, jaldbaazi ka khel. Example me jo number dikhe, wo ginti hai ya pakka? poochho.
6. Code ke BAAD, submit se pehle: us sawaal ka "TU YAHAN FISLA THA" dabba + ek chhota dushman-example chalao
```
> Detail neeche: DECISION (input + signal table) · EDGE kyun fisalta · NAAM-SE-CONFUSE (A-E) · phir 18 pattern.

## ★ CODE PHATA / TEST LAAL? GHABRA MAT, YE ORDER SE DEKH (19-Dec)
```
0. Laal test dushman nahi, nakshaa hai: "got" aur "expected" padh, farak kahan hai.
   Sabse CHHOTA fail test utha, copy pe chala. Bada test baad me.

1. Har if / while zor se padh: "aur" bol raha ya "ya"?
   (19-Dec Pacific: && likha, chahiye tha || -> recursion kabhi nahi ruki)

2. Loop ki shart aur update ki jodi:
   high = mid      ->  while (low < high)
   high = mid - 1  ->  while (low <= high)
   (19-Dec 658: low <= high + high = mid -> loop atka)

3. Index kahan se gin raha: i, low + i, ya mid + k?
   (19-Dec 658: arr[i] ki jagah ulta pulta index)

4. vis kab lag raha: push pe ya pop pe?
   (18-Dec Prim: vis[0] = true pehle hi -> jawab 0)

5. < ya <=, n ya n + 1, -1 ya 0: edge wali line pe ruk ke socho.

Yaad: galti ek shabd ki hoti hai, dimaag ki nahi. Dhoondh li = library me ek aur cheez.
```

## ★ BRUTE KAB / KAISE -> ab alag file [02_BRUTE](02_BRUTE.md) (pehchaan, 3 khaane, andar kya dekhna, lipta sawaal kholna)
## ★ TRICKS -> alag file [03_TRICKS](03_TRICKS.md) (bound ki ungli table · "pehle khatam / baad shuru" = X ka number ulti list me) · SORT + BOUND (maximum team size) = [07 BINARY SEARCH](../07_BINARY_SEARCH.md) me

## ★ OA KE TOOLS -> ab [04_JAVA_SYNTAX_OA](04_JAVA_SYNTAX_OA.md) me sabse upar (C++ wale: stringstream, getline, minus %, time). OA ke din ek hi file: C++ + Java.

---

## ★★★ DECISION — kaunsa DS/technique KAB aur KYUN (11-Aug, Arpan-diagnosed; sabse-upar)

> Neeche wali sheet PATTERNS deti hai (kya hote hain). Ye section DERIVATION deta hai — *"naya problem dekh ke kaise pata karun kaunsa lagega."*
> Arpan-diagnosis: abhi tak "WHAT hashmap hai" pata tha, "WHEN/WHY lagta hai" kabhi nahi. Ye wahi bharta. Recognition pe depend NAHI — REASON karo.

> [!TIP]
> $\color{#FFB000}{\large\pmb{\mathbf{ARPAN\ BHAI,\ RUK.\ PEHLE\ SAWAAL\ KI\ AAKHRI\ LINE\ PADH}}}$
>
> **Sawaal 3-4 baar padh, phir kuch bhi.** Khaas kar AAKHRI line: kya lautana hai (haan / na, ginti, length, sabse kam). DSA theek ho tab bhi sawaal bina padhe bhaage to galti pakki. (18-Dec grill: bus stop pe "sabse kam kitni bus" chhod ke Jump Game I pe kooda, aakhri line dobara padhi to II pakda.)

**STEP-0 — INPUT-SHAPE padho (story se PEHLE; disguise ke against #1 hathiyaar):**

> Story jhooth bol sakti (disguise), input-shape aksar nahi. Input dekh ke family SHORTLIST karo, phir story ka transform kholo.

| INPUT diya                           | → shortlist pattern |
|--------------------------------------|---------------------|
| **SORTED** array                     | two-pointer / binary-search (SORTED-FORK dekho) |
| **"K"** (largest/closest/frequent)   | **HEAP** |
| array + **target sum/relation**      | hashmap (unsorted) / two-pointer (sorted) |
| **NEGATIVES** + subarray-sum         | **PREFIX+HASHMAP** (SW nahi — window toot-ta) |
| **2D grid / matrix**                 | DFS/BFS (islands) / DP (paths) |
| **tree / linked-list NODE**          | recursion/DFS / BFS / fast-slow |
| **intervals [[s,e]]**                | sort + merge/sweep |
| **prices/stock** + span/next-bigger  | monotonic STACK / kadane |
| **"MIN/MAX value jo condition sach"**| **BINARY SEARCH on ANSWER** |
| **edges / adjacency**                | graph BFS/DFS/topo |
| string + **dictionary/words**        | DP (break) / Trie |

> 2-LAYER method: (1) input-shape → family shortlist, (2) phir story ka transform kholo. **Input pehle, story baad me.** (6-Sep, Arpan-derived — disguised-problems ke live-test se.)

**THE METHOD (har NAYE problem pe 4 step):**
1. **BRUTE FORCE likho** — hamesha hota hai (partial answer + waqt).
2. **Poochho:** *"main baar-baar SAME kya compute kar raha?"* → **REDUNDANCY** dhoondo.
3. Us redundancy ko **CACHE/STORE** karo → recompute ki jagah **LOOK UP**.
4. **Cache-ka-DS hi PATTERN hai** (guess nahi — DERIVE).
> + "STORY hatao — structure kya? pairs? range? next-bigger/smaller? min/max? subproblems?"

**KAUNSA DS LAGEGA — SIGNAL se DERIVE karo** (pehchaan se nahi; in sabka koi template hota hi nahi):

| Jab ye SIGNAL dikhe | Brute me REDUNDANCY | → DS | KYUN |
|---|---|---|---|
| do element **sum/diff/relation = target** (UNSORTED) | "partner pehle dekha?" scan | **HASHMAP** | seen store, O(1) lookup |
| **SORTED** + pair dhoondo | dono end scan | **TWO-POINTER** | sorted → converge |
| **CONTIGUOUS** + longest/max (saare **POSITIVE**) | window-sum baar-baar | **SLIDING WINDOW** | expand/shrink monotonic |
| subarray-sum / sum=k (**NEGATIVES** ho sakte) | prefix baar-baar | **PREFIX + HASHMAP** | prefix seen → O(1) |
| har element **"pehla bada/chhota kaun"** | aage/peeche scan | **MONOTONIC STACK** | chhote-bekaar pop |
| **"abhi tak min/max / top-k"** stream | baar-baar sort | **HEAP** | ordered store, log n |
| **"running median / do halves balance"** | baar-baar sort | **TWO HEAPS** | max-heap + min-heap |
| lookups by **prefix / word-set** | string scan baar-baar | **TRIE** | char-by-char tree |

### ★ OA KA SAWAAL KHOLNA: kahani phenko, INPUT + OUTPUT + wo EK JUMLA pakdo (24-Dec)

> OA me koi "lo ya chhodo" nahi likhta, English me ghuma ke likhta hai. Copy pe ye chaar line:

```
"A courier company has n parcels, weight w[i], fee f[i]. The van carries at most C.
 A parcel is delivered entirely or not at all. Return the maximum total fee."

phenko   :  courier, van, company
input    :  do array (weight, fee) + ek had C
output   :  maximum total
jumla    :  "entirely or not at all"   ->   lena ya chhodna, har parcel pe do raaste
            "at most C"                ->   had

do raaste + had   ->   Knapsack
```

**Aise jumle** (misaal ki English, asli OA nahi):

```
"entirely or not at all", capacity C        ->   le ya chhod                 ->   knapsack DP
"longest ... did not exceed k"              ->   zyada se zyada k            ->   window
"longest ... equal number of X and Y"       ->   barabar                     ->   prefix + map
"minimum X such that all finish in h"       ->   itna kaafi hai ya nahi?     ->   jawab pe BS
"for each day, next higher"                 ->   agla bada                   ->   stack
"at any moment, maximum active"             ->   ek waqt pe kitne saath      ->   sweep
"only after its dependencies"               ->   pehle ye, phir wo           ->   topo
"after each new cable, how many networks"   ->   ek-ek judta gaya            ->   DSU
"modulo 10^9 + 7"                           ->   jawab bahut bada            ->   aksar DP

"minimum operations to make ..."            ->   shabd se kuch nahi pata chalega, chhota example copy pe chala
```

<details><summary>Kahani se pakde hue shabd, apne grill aur OA se (khol)</summary>

| Kahani me ye shabd | Kya bana | Pattern | Kahan mila |
|---|---|---|---|
| lagaataar tukde me dono **BARABAR** | +1 / -1, sum 0 | prefix + map | jeet aur haar (24-Dec grill) |
| 3 guna se **CHHOTA**, itne **TAK** | range | sort + BS | Soldiers (16-Dec OA) |
| sab **JUDEIN**, **KUL** kharcha kam | har baar sabse sasta taar | Prim | gaon ki bijli (24-Dec grill) |
| ek-ek judta gaya, **PEHLE SE** jude the? | dono ek hi group me? | DSU | dhaabe ki sadak (24-Dec grill) |
| kai list, sab **SORTED**, ek banao | har list ka sabse aage wala | heap | school ke marks (24-Dec grill) |

</details>

> ★ **"SORTED" FORK** (5-Sep, drill se): sorted dekh ke seedha BS mat fire karo — **DOOSRA cue** padho:
> pair / sum from **TWO ENDS** → **TWO-POINTER** (converge, O(n)) · **single position / threshold / "min X jisme condition sach"** → **BINARY SEARCH**. (two-sum-sorted = 2-pointer, NA BS.)

---

## ESSENCE — LABEL pe bharosa mat karo (31-Jul, Arpan-derived)

> Problem samjho -> phir pattern -> phir code. Par asli baat ye:
> **kisi aur ka LABEL blindly mat lo** — "reel ne SW bola" ka matlab SW nahi.
> Khud examine karo: *"sach me aisa hai?"*

---

## ★★ EDGE LIST — har template ke saath uski EK line

> **KYUN ye section hai:** template har problem me lagta hai -> 50 baar chhua -> baith gaya.
> Edge sirf us EK shakal me lagta hai -> 3-4 baar chhua -> fisal jaata. Mushkil hone ki wajah
> se nahi, **kam baar saamne aane** ki wajah se.
>
> Doosri wajah: template ka DHAANCHA hota hai — ek tukda yaad aaya, baaki chain khud kheench
> aayi. Edge AKELA padta hai, ek line, uske aage-peeche kuch nahi jo use upar kheenche.
>
> Teesri: code likhte waqt dimaag SHAKAL pe hota hai; edge sirf tab dikhta hai jab koi KHAAS
> input chalao. Isliye ye sochne se nahi, **DRY-RUN se** nikalte hain.
>
> ★★ **CHAUTHI — aur yahi sabse asli hai (Arpan ne khud pakdi):** hum problem ko aksar DIFF me
> rakhte hain — *"X jaisa hi hai, bas ye badla"*. Dimaag poora X yaad rakh leta hai + wo diff.
> Par jo line X me **THI HI NAHI**, uske latakne ki koi jagah nahi bachti — wo bhooli nahi
> jaati, wo **andar jaati hi nahi**.
> ```
> max-path-sum ko store kiya:  "DIAMETER/maxDepth wala hi hai, bas  1 +  ki jagah  node->val"
>
> DIAMETER me   left/right = DEPTH  ->  kabhi negative ho hi nahi sakti
>                                   ->  clamp ki zaroorat hi nahi  ->  template me wo line NAHI
> MAX-PATH-SUM  left/right = SUM    ->  negative ho sakti
>                                   ->  tabhi  max(0, ...)  paida hota hai
> ```
> **NIYAM:** jab bhi kuch "X jaisa hai, bas ye badla" karke rakho, ek sawaal aur poochho —
> **"X me jo cheez THI HI NAHI, wo kya hai?"** Edge hamesha wahin chhupa hota hai.
>
> ★ Ye theek karne wali "kami" nahi hai — koi saare edges sar me le kar nahi ghoomta, log inhe
> CHALA KE pakadte hain. Ilaaj = ye list roz aankh ke saamne se guzre + har code pe ek chhota
> dushman-example chalao. Sheet dekh lene me koi ghaata nahi — ye DERIVE hone wali cheezein
> hain hi nahi, PATA honi chahiye — aur PATA-hui cheez sirf REPETITION se tikti hai.

> **AB EDGE KAHAN HAI:** har sawaal ke apne block me: laal box ka "TU YAHAN FISLA THA", neeche ka fisla dabba, aur code ki
> ★ wali comment. Redo se pehle block padhte hi saamne aayegi. Code likhne ke BAAD, submit se pehle, us pe ek nazar.
> Nayi edge mile to usi sawaal ke fisla dabbe me jodo — nayi file kabhi nahi.

---

## NAAM-SE-CONFUSE MAT HO — ek-jaisi DIKHNE wali jodiyaan

> ★ Ye section knowledge ka nahi, QUESTION-PADHNE ka hai. Har entry wo jagah hai jahan keyword sun ke
> sabse KAREEB wala pattern upar aa gaya, par sawaal kuch aur poochh raha tha.
> Pattern bolne se PEHLE do shabd khud se poochho:
> ```
> 1. SUBARRAY (jud-hua) · SUBSEQUENCE (tod sakte, order wahi) · SUBSET (order bekaar) ?
> 2. MAX / MIN / COUNT / EXACT — kya maang raha ?
> ```

### A. Container vs Trapping vs Histogram
```
                    CONTAINER Most Water    TRAPPING Rain Water      LARGEST Rectangle (Histogram)
                    (LC-11)                 (LC-42)                  (LC-84)
   ───────────────────────────────────────────────────────────────────────────────────────────────
   kya poochha       2 line chuno -> MAX     baarish -> dips me       sabse BADA SOLID rectangle
                     paani BEECH me          kitna paani TRAP         (paani NAHI!)
   paani ya solid?   PAANI (2 walls beech)   PAANI (har dip me)       SOLID block (paani nahi)
   kitne bar use     sirf 2 (chuni hui)      SAARE bar                har bar apna rectangle
   formula           min(L,R) * width        min(leftMax,rightMax)    height * (NS - PS - 1)
                                              - height[i]
   SUM ya MAX?       MAX area                SUM (total paani)        MAX area
   technique         two-pointer             two-ptr O(1) / prefix    MONOTONIC stack
                     (CHHOTI wall andar)     leftMax/rightMax         (prev + next smaller)

   1-line: Container = 2-deewar-BEECH-max-paani · Trapping = har-gaddha-SUM · Histogram = SOLID-block-MAX (paani nahi).
   bada farak: Container/Trapping = PAANI · Histogram = SOLID.   Trapping = SUM · baaki dono = MAX.
```

### B. LIS vs LONGEST CONSECUTIVE (dono me "longest" + "badhta hua")
```
                    LIS                             LONGEST CONSECUTIVE
                    (LC-300)                        (LC-128)
   ────────────────────────────────────────────────────────────────────────────────
   kya poochha       sabse lambi BADHTI chain        sabse lambi chain of
                                                     CONSECUTIVE integers (+1, +1)
   kitna badhna      bas BADA ho ( > )               exactly +1
   ORDER matter?     HAAN — left se right            NAHI — shuffle karo, jawab wahi
   array shuffle     jawab BADAL jaata               jawab SAME rehta
   technique         DP  O(n^2)                      SET  O(n)
                     ya tails+lower_bound O(n log n)  (num-1 set me nahi -> wahi start)

   ★ TELL (question me ye shabd = LIS):  "order aage ka hi rahe" · "beech ke chhod sakte ho"
   ★ TELL (= consecutive):               "+1" · "lagataar numbers" · order ka zikr HI nahi

   CHECK: [10, 9, 2, 5, 3, 7, 101, 18]
          LIS = 4  (2,3,7,18)          consecutive = 2  (2,3  ya  9,10)
          -> ek hi array, do alag jawab. Yahi jodi drill me phansi thi — isliye yahan likhi hai.
```

### C. KADANE vs PREFIX+HASHMAP (dono me "subarray" + "sum")
```
                    KADANE                          PREFIX + HASHMAP
                    (LC-53)                         (LC-560)
   ────────────────────────────────────────────────────────────────────────────────
   kya poochha       MAXIMUM sum wala subarray       KITNE subarray ka sum == K
   jawab ka type     ek VALUE (max)                  ek COUNT
   target diya hai?  NAHI — khud max dhoondhna       HAAN — exact K diya hua
   negative allowed  haan (isi ke liye bana hai)     haan — aur isliye SW nahi chalti
   technique         running sum, 0 se neeche        running sum + map[running-K]
                     gaya to reset                   map[0] = 1 se shuru (ye line chhoot-ti hai)

   ★ TELL: "MAX/sabse-bada sum"   -> Kadane
   ★ TELL: "KITNE / count"  ya  "= K / exactly"  -> prefix + hashmap

   ★ AUR EK: agar saare number POSITIVE hon aur "sum = K" poochhe -> SLIDING WINDOW bhi chalti.
             negative aate hi window ka shrink-rule toot jaata -> tabhi prefix+hash zaroori.
```

### D. SINGLE vs SINGLE-SORTED vs DISAPPEARED vs DUPLICATE (charon me "ek number alag hai")
```
                    SINGLE NUMBER        SINGLE ELEMENT       DISAPPEARED          FIND DUPLICATE
                    (LC-136)             (LC-540)             (LC-448)             (LC-287)
   ─────────────────────────────────────────────────────────────────────────────────────────────────
   shart            har num 2 baar,      SORTED, har num      values 1..n,         values 1..n,
                    ek 1 baar            2 baar, ek 1 baar    size n, kuch repeat  size n+1, ek repeat
   maang raha       AKELA                AKELA                GAYAB (sab)          DOHRA
   time / space     O(n), O(1)           O(log n)             O(n), O(1)           O(1), array MAT BADLO
   technique        XOR                  BINARY SEARCH        index ko MINUS       FLOYD cycle
                                         (jodi ka index)      (array khud map)     (value = pointer)
   teri file        11/01                07/10                03/10                08/12

   PEHCHAAN KA ORDER (3 shabd dhoondho):
     1. "SORTED" + log n        -> binary search (XOR bhi chalta, par O(n) = jo maanga wo nahi)
     2. "VALUES 1..n"           -> value hi index ban sakti
                                   GAYAB maanga -> index pe minus · DOHRA + array mat badlo -> Floyd
     3. range nahi, sorted nahi, bas "2 baar aata" -> jodi apne aap kat jaati = XOR

   1-line: sorted = BS · 1..n = index ka khel (gayab = minus, dohra = Floyd) · baaki "jodi" = XOR.
```

### E. "LAGAATAAR" sun ke SLIDING WINDOW? pehle 2 sawaal (Wise OA 27-Oct)
```
   "lagaataar / consecutive" = SW ka signal LAGTA hai, par SW tabhi jab dono jawab "haan":

   1. KISKA lagaataar?   EK hi line ka (array / string)          -> SW socho
                         alag-alag KEY (server / user / card) ki,
                         sab ek line me MILE hue                    -> HASHMAP: har key ki APNI ginti
   2. KYA maanga?        sabse LAMBI / CHHOTI window, window ka SUM -> SW (window khiskao)
                         bas "k tak pahuncha?" (streak)             -> chalti GINTI: ++ , toota to = 0

   misaal: SERVER ERROR STREAK (03/11)
     "s1 error, s2 success, s1 error, s3 error, s1 error" -> s1 ke 3 lagaataar
     ek window lagao to s2, s3 beech me ginti tod dete -> GALAT. map[server]++ , success pe 0 -> SAHI
   (test me khud pakda tha: "i++ kis condition pe? baith nahi raha" = yahi signal, SW chhodo)

   1-line: lagaataar EK line ka + window chahiye = SW · har KEY ka apna lagaataar = MAP + ginti.
```

---

## MATHS KA KHEL (pattern nahi, competitive programming wali maths)

```

 BROAD IDEA: koi DS / pattern nahi, seedha loop. pench maths ka: % ka gol ghoomna, minus %, bada number.
 ★ EDGE (C++ %): -2 % 26 = -2 (24 NAHI) -> +26 jodo, phir % 26.

 KAB: alphabet / ghadi / din jaisa GOL ghoomna · "k jagah aage / peeche" · k bahut bada (1e9)



```

### ▸ CAESAR: K PEECHE  (03/12, Wise OA)  = SHIFT MINUTES (03/14) ka bhai (26 ki jagah 1440)

```
A-Z ke har character ko k jagah PEECHE khiskao, A se peeche = Z (gol). Space waisa hi. naya string lautao.
  e.g. "ABC", 3 -> "XYZ"
  kyun: A -> Z -> Y -> X (A se peeche gaya to Z pe aaya), B -> Y, C -> Z

koi pattern nahi, seedha loop. pench sirf do: minus ka % (C++ me -2 % 26 = -2) aur bada k.
```

```cpp
string shiftBack(string s, int k) {
    if (s.size() == 0)
        return "";
    while (k > 26)
        k = k % 26;                              // 1e9 -> bache kadam (poore chakkar hatao)
    string ans = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == ' ') {                       // space waisa hi
            ans += ' ';
            continue;
        }
        // ★ peeche khiskao + 26 jodo + % 26 -> hamesha 0..25 (+26 minus ke liye, % 26 plus wale ke liye)
        ans += ((((s[i] - 'A') - k) + 26) % 26) + 'A';
    }
    return ans;
}
```

---


---

## 18 PATTERN FILE

- [01_TWO_POINTER](../01_TWO_POINTER.md)
- [02_SLIDING_WINDOW](../02_SLIDING_WINDOW.md)
- [03_HASHING](../03_HASHING.md)
- [04_PREFIX_SUM](../04_PREFIX_SUM.md)
- [05_MATRIX](../05_MATRIX.md)
- [06_STACK](../06_STACK.md)
- [07_BINARY_SEARCH](../07_BINARY_SEARCH.md)
- [08_LINKED_LIST](../08_LINKED_LIST.md)
- [09_DESIGN](../09_DESIGN.md)
- [10_KADANE](../10_KADANE.md)
- [11_BIT_MANIPULATION](../11_BIT_MANIPULATION.md)
- [12_TREES](../12_TREES.md)
- [13_GRAPHS](../13_GRAPHS.md)
- [14_HEAP](../14_HEAP.md)
- [15_INTERVALS](../15_INTERVALS.md)
- [16_BACKTRACKING](../16_BACKTRACKING.md)
- [17_DP](../17_DP.md)
- [18_GREEDY](../18_GREEDY.md)
- [04_JAVA_SYNTAX_OA](04_JAVA_SYNTAX_OA.md) (OA ka sab syntax: upar C++ ke OA tools (stringstream, getline, minus %, time), phir Java: list, map, entrySet, sort, PQ, StringBuilder + jaal)

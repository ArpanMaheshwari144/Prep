# BRUTE (kab, kaise, andar kya dekhna)

> 6-Dec raat (Walmart OA ke baad, maximum team size). Pehla dabba 6-Dec subah wala (00_SHURU se yahan aaya), neeche raat ki baat.

## ★ BRUTE KAB / KAISE (6-Dec subah) (Walmart OA 5-Dec ke baad: line sweep ki galat ghanti, maximum team size)

```
KYUN:  (a) pattern ki ghanti nahi baji, ya galat baji -> haath khaali na rahe
       (b) brute me "baar-baar SAME kya" dikhe -> use store karo -> wahi DS

KAB:   pehle 2-3 min ghanti suno, chhote example pe parkho
       ghanti nahi / example pe fail -> brute
       LAGTA:  "har cheez ke liye gino / dhoondo / max-min", 1-2 for loop
       NAHI:   "kaise kaatein / kis order / saare raaste" (MCM, DP, backtracking,
               greedy = library; MCM ka brute recursion hi hai)
       TIME:   5 min, copy pe ek example; poora code zaroori nahi

KAISE (pul):
       sawaal me bina naam ka "ek / koi" ho -> use naam do (X)
       -> X ki shart likho -> X kaun? pata nahi -> har ek ko X bana ke dekho

DUSHMAN:  sabse "bada" mat chuno, saare ko X bana ke gino
          [1,100] [200,201] [200,202] [200,203]: sabse lamba = team 1   (Maximum Team Size, 07 BINARY SEARCH)
```

## ★ 1. PEHCHAAN: EK cheez ya poora ORDER? (6-Dec raat)

```
Sawaal ka jawab banane ke liye mujhe kya CHUNNA hai?

EK cheez  (ek banda, ek jodi, ek tukda)  -> brute = FOR LOOP, 5 min me likh jaata
          two sum, 3 sum, max subarray, daily temp, max team size

POORA ORDER / faislon ki ladi  -> brute = RECURSION = wahi DP / backtracking pattern
          "kis order me phodoon" (burst balloon), "kahan kaatoon" (MCM),
          "loon ya chhodoon" (subsets, knapsack), task scheduler, partition labels
          yahan for loop pe for loop lagaya to atkoge (kitne loop, pata hi nahi);
          formula pehle se pata hona chahiye -> LIBRARY (sheet), brute nahi
```

## ★ 2. EK cheez ke 3 khaane

```
EK BANDA   for i                   har bande pe khade ho, baaki se tulna / ginti
           sawaal "HAR ek ka" bole (daily temp, next greater)
           ya "KOI ek aisa / kam se kam ek" bole (celebrity, max team size): dono yahi.
           "koi ek" wale me har bande pe khade hona CHHUPA hota hai (Walmart me yahin phasa)

EK JODI    for i, for j            two sum (2 loop), 3 sum (3 loop), 4 sum (4 loop),
                                   container water

EK TUKDA   for i (shuru)           max subarray, longest substring
           for j = i se (ant)
```

**j KAHAN SE SHURU** (7-Dec, loop likhne se pehle ek baar bolo "khaana kaunsa?"):
```
JODI   -> j = i + 1   banda khud se jodi nahi banata
TUKDA  -> j = i       akela number bhi ek tukda hai
BAAKI SAB (dono taraf, jaise celebrity) -> j = 0, aur j == i ho to skip (kam aata)
```
> **Galti (7-Dec):** jodi wala sawaal karke turant tukda wale me bhi `j = i + 1` likh diya. Example `[1,2,1,2,1], K = 3` me koi akela 3 tha hi nahi, to galat loop ne bhi sahi jawab (4) de diya, fisalan chhup gayi.
> **Bachaav:** khaana bol ke j likho + dushman example: ek akela number jo khud K ho (`[3, 1, 2], K = 3` -> `[3]` bhi ginna hai).

Tukda chala ke (arr = [2, -1, 3]):
```
i = 0:  [2]   [2,-1]   [2,-1,3]
i = 1:  [-1]  [-1,3]
i = 2:  [3]                         -> saare 6 tukde; j hamesha i se shuru
```

## ★ 3. ANDAR KYA DEKHNA = shart ko X aur Y pe todo (pattern nahi, sawaal ka tarjuma)

```
1. shart me "koi ek / wo banda"        -> X
2. shart me "sabse / baaki / kisi se"  -> Y (andar ka loop, ek-ek karke)
3. shart ko sirf DO bande pe bolo: "X aur Y ke beech kya sach hona chahiye?" = andar ka check
4. haan wale gino, ya dekho sab haan hain ya nahi

Celebrity:  "sab X ko jaante, X kisi ko nahi"
            Y pe: Y, X ko jaanta? HAAN hona chahiye · X, Y ko jaanta? NA hona chahiye
Garam din:  "koi din jiske baad ke saare din thande"  ->  Y pe: Y < X
```

Do sawaal alag hain:
```
"is bande pe KYA dekhna?"  -> shart ka tarjuma = BRUTE
"ye dekhna TEZ kaise?"     -> brute me andar wala loop baar-baar SAME kaam kar raha? -> store / sort = PATTERN
Pattern ki ghanti baji (upar "KAB") -> seedha pattern. Nahi baji -> ye do sawaal, isi order me.
```

## ★ 4. LIPTA SAWAAL KHOLNA

```
1. kya diya, kya lautana -> apne shabdon me
2. "ek / koi / shayad ek" -> X
3. "baaki / har / sab"    -> Y
4. shart ki har line X aur Y pe bolo
   JAAL: kisi shabd ka matlab ("baat kar sakte") sawaal ki KISI AUR line me chhupa hota;
         wo line dhoondh ke X aur Y pe lagao

Misaal (gaon ka judge = celebrity, kapde badle):
"gaon me n log, kuch kuch pe bharosa karte; shayad ek judge, judge kisi pe bharosa nahi karta,
 baaki har aadmi judge pe karta"
   lautana: ek aadmi -> judge = X · baaki har aadmi = Y
   Y pe: X, Y pe bharosa karta? NA · Y, X pe karta? HAAN
```

## ★ 5. PATTERN KI GHANTI GALAT BAJI TO (Walmart: line sweep 2 deta, chahiye 3)

```
ghanti baji -> code se PEHLE sawaal ke example pe 2 min copy pe chalao
            -> jawab match?  haan -> code  ·  nahi -> pattern chhodo, upar ke khaane se brute
```

## ★ TEST (Arpan, 6-Dec raat, copy pe bola)

```
Sawaal: heights [150, 155, 160, 152, 157], K = 5.
        Kitne do bachche jinki height ka farak theek K (barabar 5) ho?

Arpan:  2 bande chahiye, unka count -> EK JODI
        for i = 0 se (ek banda, 150 pe khada)
           for j = i + 1 se (aage wale: 155, 160, 152, 157)
              dono ka farak (minus) == 5 -> count++, nahi to aage
```

```
Sawaal 2: bhaav [7, 3, 8, 5, 6]. Kitne din-jode jahan PEHLE ka bhaav > BAAD ka?
Arpan:  EK JODI -> i = 0 se, j = i + 1 se, check arr[i] > arr[j] -> count++
        7 se: 3, 5, 6 (3) · 3 se: koi nahi · 8 se: 5, 6 (2) · 5 se: 6 nahi -> jawab 5

Sawaal 3: padhai [1, 2, 1, 2, 1]. Kitne LAGAATAAR hisse jinka jod theek 3?
Arpan:  EK TUKDA -> i, j (i se), andar k loop se i..j ka jod == 3 -> count++ -> jawab 4
        (pehle j = i + 1 likha -> upar wali galti)
        aage: k loop har baar shuru se jodta = baar-baar SAME -> pichhle jod me naya number jodo
```

# BRUTE (kab, kaise, andar kya dekhna)

> 6-Dec raat (Walmart OA ke baad, maximum team size). Pehla dabba 6-Dec subah wala (00_SHURU se yahan aaya), neeche raat ki baat.

## ★ BRUTE KAB / KAISE (6-Dec subah) (Walmart OA 5-Dec ke baad: line sweep ki galat ghanti, maximum team size)

```
KYUN:  (a) pattern ki ghanti nahi baji, ya galat baji -> haath khaali na rahe
       (b) brute me "baar-baar SAME kya" dikhe -> use store karo -> wahi DS

KAB:   pehle 2-3 min ghanti suno, chhote example pe parkho
       ghanti nahi / example pe fail -> brute
       LAGTA:  "har cheez ke liye gino / dhoondo / max-min", 1-2 for loop
       NAHI:   "kaise kaatein / kis kram / saare raaste" (MCM, DP, backtracking,
               greedy = library; MCM ka brute recursion hi hai)
       TIME:   5 min, copy pe ek example; poora code zaroori nahi

KAISE (pul):
       sawaal me bina naam ka "ek / koi" ho -> use naam do (X)
       -> X ki shart likho -> X kaun? pata nahi -> har ek ko X bana ke dekho

DUSHMAN:  sabse "bada" mat chuno, saare ko X bana ke gino
          [1,100] [200,201] [200,202] [200,203]: sabse lamba = team 1
```

## ★ 1. PEHCHAAN: EK cheez ya poora KRAM? (6-Dec raat)

```
Sawaal ka jawab banane ke liye mujhe kya CHUNNA hai?

EK cheez  (ek banda, ek jodi, ek tukda)  -> brute = FOR LOOP, 5 min me likh jaata
          two sum, 3 sum, max subarray, daily temp, max team size

POORA KRAM / faislon ki ladi  -> brute = RECURSION = wahi DP / backtracking pattern
          "kis kram me phodoon" (burst balloon), "kahan kaatoon" (MCM),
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
Pattern kabhi pehla kadam nahi.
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

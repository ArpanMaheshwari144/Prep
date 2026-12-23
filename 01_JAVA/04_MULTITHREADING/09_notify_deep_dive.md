# notify() Deep Dive: Andar Kya Hota Hai

```
KOI POOCHHE TO AISE BOLO:
notify() kisi ko seedha chalata nahi. Wo bas ek thread ko wait set se nikaal ke BLOCKED me daalta hai;
wo tab chalega jab notify karne wala synchronized se bahar nikle. Jaag ke wait() ki agli line se chalta hai,
isliye while me shart dobara dekho. Kai producer / consumer ho to notifyAll(), ya seedha BlockingQueue.
```

## Scene: shelf bhari, ladka baitha, cashier ne awaaz di

Shelf bhari hai, isliye ghee bharne wala ladka `wait()` karke baith gaya. Cashier ne ek dabba becha aur awaaz di "aa ja, jagah
ban gayi" (`notify()`). Par cashier abhi bhi shelf ke saamne khada hai. Ladka uth ke peeche khada ho jaata hai, aur andar tabhi
jaayega jab cashier hatega. Chala ke dekha:

```
ladka wait() ke baad:                 WAITING
cashier ne notify() kiya, abhi andar: BLOCKED      <- jaag gaya, par cashier ke hatne ka intezaar
  ladka: shelf mila, maal bhar raha                <- cashier hata, tab andar gaya
cashier bahar nikla, ladka:           TERMINATED
```

Har object ke paas do cheezein hoti hain: uska lock, aur uska wait set (wo threads jo is object pe `wait()` karke baithe hain).
`notify()` kisi ko seedha chala nahi deta. Wo bas ek thread ko wait set se nikaal ke BLOCKED me daal deta hai, aur wo tabhi
chalega jab notify karne wala `synchronized` se bahar nikle. Jaagne ke baad thread `wait()` ki agli line se chalta hai, aur tab
tak shelf phir bhar chuki ho sakti hai, isiliye `while` me shart dobara dekhni padti hai.

**Arpan ki misaal (11-Dec, MT 08 ke paper-pen se aage):** main bed pe so gaya (`wait`). Kisi ne jagaya "utho, kaam pe lag jao"
(`notify`). Utha to dekha desk pe abhi koi baitha hai, to peeche khada ho gaya; wo uthega tab main baithunga. notify ka kaam
jagana hai, kaam dena nahi.

**Aur ek (Arpan, 23-Dec):** bank me shift wala kaam. Ek ki shift khatam hui, par wo abhi bench se utha nahi. Doosri shift wala
aa gaya hai, peeche khada rahega. Wo uthega tabhi ye baithega. Bench = lock, "shift khatam" ki awaaz = notify.

## `if` ya `while`? (god wala Ravi)

Arpan aur Ravi dono so rahe hain. Ek bench khaali hui, awaaz sabko lagi, dono jaag gaye. Arpan pehle pahuncha, baith gaya.
`if` wala Ravi dobara dekhta nahi, "mujhe jagaya tha na", seedha Arpan ki god me baith gaya. `while` wala pehle dekhta hai:
bench khaali hai? Nahi. Phir so jaata hai. Chala ke dekha (23-Dec):

```
if se:
  Arpan baitha, khaali bench = 0
  Ravi baitha, khaali bench = -1       ek bench pe do log
while se:
  Arpan baitha, khaali bench = 0
  Ravi: WAITING                        phir so gaya, sahi
```

Jaagne ka matlab ye nahi ki shart abhi bhi sach hai, koi aur pehle aa chuka ho sakta hai. Isliye `wait()` hamesha `while` me.

**Arpan ka jod (23-Dec):** sliding window ka `if` / `while` yahi hai. `while` me shart har baar dobara dekhi jaati hai.

**HLD se jod (payment 6b):** chhotu baar-baar poochhe = sleep wala polling; PSP khud bata de (webhook) = wait + notify jaisa.

## Prod wala trap

Kai ladke aur kai cashier, aur sab `notify()` use kar rahe hain. Ek cashier ne awaaz di, par galti se doosra cashier jaag gaya,
ladka nahi. Shelf khaali hai to wo cashier phir so gaya, aur ladke ko kisi ne bulaya hi nahi. Ab sab so rahe hain: na koi
exception, na error, app bas ruk gaya, bilkul deadlock jaisa.

```java
notify();      // galat thread jag sakta hai, phir sab so jaate hain
notifyAll();   // sab jaago, jiski shart poori ho wahi kaam kare
```

Chala ke dekha (23-Dec): Ravi ko locker chahiye, Arpan ko bench. Bench khaali hui.

```
notify:
  Ravi jaga: locker khaali nahi, phir so gaya
  Arpan: WAITING                                  bench khaali, phir bhi so raha
notifyAll:
  Ravi jaga: locker khaali nahi, phir so gaya
  Arpan jaga: bench khaali, baith gaya            sahi banda bhi jaaga
```

**Arpan ki misaal (23-Dec):** ghar me function hai, ek kamre me 25 log so rahe hain. Ramu kaka ko pata nahi kisse jagana hai, to
bolte hain "chalo bhai, sab uth jao". Sab uthe. Jiska kaam hai wo lag gaya, jiska nahi wo dekh ke dobara so gaya.

Asli code me ye sab haath se likhte hi nahi, seedha `BlockingQueue` lete hain (file 12), wo andar se sambhal leta hai.

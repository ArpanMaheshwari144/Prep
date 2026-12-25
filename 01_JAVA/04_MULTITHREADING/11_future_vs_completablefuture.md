# Future vs CompletableFuture

```
KOI POOCHHE TO AISE BOLO:
Future me get() bulate hi thread khada ho jaata hai, aur kai call jodna bhadda lagta hai. CompletableFuture me calls saath chalao
aur jodo: thenApply (badlo), thenCompose (agle ko pichhla chahiye), thenCombine / allOf (saath chalao, jodo), exceptionally (fallback).
Prod me hamesha apna pool + orTimeout + exceptionally, warna commonPool atkega aur ek dheema call poora page latka dega.
```

## Scene: profile page ke teen call, Swiggy jaisa

File 01 wala profile page: teen call chahiye (user, orders, recommendations), har ek 300 ms. File 10 ke `Future` me `get()`
bulate hi cashier khada ho jaata hai, aur teen `get()` jodna bhadda lagta hai. `CompletableFuture` Swiggy jaisa hai: teen
dukaan se order kiya aur bola "teeno aa jaayein to ek saath de dena". Chala ke dekha:

```
teeno saath:        user+orders+recs    305 ms
recs atka (5 sec):  user+recs-khaali    503 ms    <- 500 ms pe chhoda, page phir bhi khula
```

**Arpan ki misaal (dukaan pe ladka):** purana ladka (`Future` + `get()`) ek dukaan se saamaan laake mujhe deta, phir doosri
dukaan jaata, phir mere paas, phir teesri. Jo kaam 1 minute ka tha wo 10 minute ka, aur main beech me khada intezaar karta raha.
Smart ladka pehli dukaan se seedha doosri, phir teesri, phir mere paas = `thenCompose` / `thenApply` (jab agli dukaan ko
pichhli ka saamaan chahiye). Aur teeno dukaan ek doosre pe tiki nahi, to teen ladke bhejo, teeno ek saath laut aayein =
`allOf` / `thenCombine` (907 ms -> 310 ms). Shart: teen ladke FREE hon = apna pool (MT 10), warna `commonPool` ke gine-chune ladke.

Kaam ke chaar shabd: `thenApply` result ko badalta hai, bas packing. `thenCompose` tab lagta hai jab agle call ko pichhle ka
result chahiye, jaise Swiggy me pehle order aayega tabhi driver chalega (Stream ke `flatMap` jaisa, CF ke andar CF nahi banta). `thenCombine` / `allOf` alag-alag call saath chalake jodte hain. Aur
`exceptionally` error aane pe fallback value deta hai. `get()` checked exception deta hai aur `join()` unchecked, isliye lambda
ke andar `join()` aasaan hai.

## Prod wala trap

```java
CompletableFuture.supplyAsync(() -> fetchRecs());          // GALAT: commonPool + koi timeout nahi
CompletableFuture.supplyAsync(() -> fetchRecs(), myPool)   // SAHI: apna pool
    .orTimeout(500, MILLISECONDS)                          // atka to 500ms me chhodo
    .exceptionally(ex -> emptyRecs());                     // fallback, page phir bhi khule
```

Pehli galti: apna pool nahi diya, to kaam `ForkJoinPool.commonPool()` pe chalta hai, jo chhota hai aur poore JVM ka saanjha
hai. Usme DB ya API ke intezaar wale kaam daale, to baaki sab async kaam bhi atak jaate hain. Doosri galti: timeout nahi
lagaya, to ek atka hua recs call poora page latka deta hai. Upar ki doosri line dekh: timeout aur fallback ke saath page 500 ms
me khul gaya, bas recs khaali the. Ye wahi soch hai jo payment design me thi (timeout + fallback), aur PR drill ka "bahar ki
call pe timeout".

Teesri galti: `orTimeout` ne caller ko azaad kiya, pool wale thread ko nahi. Chala ke dekha, page 505 ms pe khul gaya par:

```
recs atka      user+khaali     505 ms
pool me abhi bhi busy thread: 1            <- wo 5 sec poore khada rahega
```

Aise 50 atke to poora pool khatam. Isliye HTTP client pe bhi apna timeout (connect + read) lagao, tab thread sach me chhootta hai.

BMS 6b (12-Nov) bhi yahi hai: PSP ke liye ~1 min ki ghadi = `orTimeout`, ghadi khatam to "booking fail, seat abhi tumhari,
dobara pay?" popup = `exceptionally` wala fallback. Page atka nahi, user ko saaf jawab mila.

## Tera project

Usercrud ka `@Async` method `CompletableFuture<X>` lauta sakta hai, aur caller use `thenCombine` se doosre kaam ke saath jod
sakta hai.

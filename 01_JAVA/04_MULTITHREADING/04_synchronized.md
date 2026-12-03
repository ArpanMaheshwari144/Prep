# synchronized: Race Condition Se Bachao

```
KOI POOCHHE TO AISE BOLO:
count-- ek kaam nahi, teen kaam hai: padho, ghatao, likho. Do thread beech me ghus gaye to ek update kho jaata hai = race.
synchronized do kaam karta: ek waqt me ek hi thread andar, aur jo likha wo sabko dikhe. volatile sirf doosra kaam karta hai.
Par ye taala sirf ek JVM ke andar chalta hai; 2 server pe taala DB / Redis pe lagta hai.
```

## Scene: ek parchi, 10 cashier

Godown ki parchi pe likha hai "ghee: 10000". 10 cashier ek saath bech rahe hain, aur har cashier 1000 baar "ek kaato" karta
hai. Aakhir me parchi pe 0 hona chahiye. Chala ke dekha:

```
Bina taala:     bacha ghee: 0     <- is baar kismat se sahi
Bina taala:     bacha ghee: 272   <- 272 dabbe bik gaye par kate nahi
Bina taala:     bacha ghee: 199
synchronized:   bacha ghee: 0     <- har baar sahi
```

Ye isliye hota hai kyunki `ghee--` ek kaam nahi, teen kaam hai: parchi padho, ek ghatao, aur likho. Parchi 10000 se kat-kat
ke neeche aa rahi hai. Maan lo kisi pal parchi pe 500 bacha tha: do cashier ne ek saath 500 padha aur dono ne 499 likha. Isse dabbe do bike, par kata ek. Pehli line dekh: kabhi-kabhi kismat
se sahi bhi aa jaata hai, isiliye ye bug testing me chhup jaata hai aur prod me pakda jaata hai.

`synchronized` parchi pe taala hai. Ek cashier ne parchi uthayi, to baaki line me khade rahenge.

## Khaas baat

`synchronized` do kaam karta hai. Pehla, ek waqt me ek hi thread andar jaata hai. Doosra, jo usne likha wo baaki sab threads
ko dikhta hai. `volatile` sirf doosra kaam karta hai (file 05).

Poori method pe taala mat lagao, sirf zaroori line pe `synchronized (this) { ... }` lagao. Taala jitna chhota hoga, line utni
jaldi chalegi.

`ReentrantLock` wahi taala hai, par control tere haath me hota hai. `tryLock(2, SECONDS)` ka matlab hai "2 second me lock na
mile to chhod do", hamesha intezaar nahi. Iski keemat ye hai ki `unlock()` tujhe khud `finally` me likhna padta hai. Agar
exception aaya aur finally nahi likha, to taala hamesha ke liye phas jaata hai.

```java
lock.lock();
try { count++; } finally { lock.unlock(); }
```

Race se bachne ki do soch hain. Pessimistic: pehle taala lo, phir kaam karo (`synchronized`, DB me `SELECT ... FOR UPDATE`).
Optimistic: bina taale ke koshish karo, aur takkar ho jaaye to dobara karo (CAS, DB me `@Version`).

## Prod wala trap

Spring ka `@Service` bean singleton hota hai, yaani poore app me uska ek hi object hota hai.

```java
@Service
class TransferService {
    public synchronized void transfer(...) { ... }   // poore app ka EK taala
}
```

Ravi aur Priya ke transfer ek doosre se bilkul alag hain, phir bhi dono ek hi line me lagenge, kyunki taala ek hi object pe
hai. Aur agar 2 server chala diye, to har server ka apna taala hoga, aur dono ek doosre ko rokenge hi nahi. Isiliye
e-commerce me ghee ki ginti ka taala Java me nahi, parchi pe lagaya tha (atomic UPDATE aur Redis `DECR`), aur banking me bhi
yahi kiya tha.

PR drill ka double payout (FD close, 12-Nov) bhi yahi race hai: "ACTIVE hai?" padha, phir paisa diya, phir CLOSED likha. Do click
aaye to dono ne ACTIVE padha. Java ka `synchronized` 2 server pe nahi bachata, isliye taala DB pe:
`UPDATE ... SET status='CLOSING' WHERE id=? AND status='ACTIVE'`, 1 row badli tabhi aage.

### Atomic update hai to taala kyun?

Prod me kai server hain, isliye wahan Java ka taala nahi, atomic update: `UPDATE stock SET qty = qty - 1 WHERE id = ? AND
qty > 0`. Dekhna aur karna ek hi kadam me.

Par atomic update ke andar bhi taala hai, bas DB lagata hai aur bahut chhota. Amazon pe 1000 log ek hi iPhone ki row pe
UPDATE bhejein, to DB us row pe ek-ek karke hi chalata hai, par taala sirf us ek update jitna (microseconds) rehta hai, isliye
line dikhti nahi. Asli farak taale ke hone ka nahi, taala kitna bada aur kahan laga, iska hai:

```
synchronized poori method pe  -> padho + bahar ki call + likho, sab ke dauran taala   = lambi line, aur sirf ek server pe
atomic UPDATE (DB)            -> sirf us ek row ke update jitna taala                 = sab server pe, aur jhat se
AtomicInteger (Java, file 06) -> Java me bhi atomic update, CAS se, bina synchronized ke
```

Ek server ke andar ka counter = `AtomicInteger`. Kai server, asli paisa / stock = DB atomic UPDATE ya Redis `DECR`.
`synchronized` = ek JVM ke andar ki chhoti cheezein (memory ka map), paisa / stock pe nahi.

## Tera project

Usercrud ke [`RateLimitController.hit()`](../../07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/RateLimitController.java)
me `public synchronized` lagaya hai. Ek server pe ye chalega. Do server hone pe Redis wala counter chahiye, jo rate limiter
design me banaya tha.

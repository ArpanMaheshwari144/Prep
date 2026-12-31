# BookMyShow: do counter, ek seat ki kahani

Arpan BookMyShow pe Avengers ke pehle show ki seat D5 book kar raha hai. Socho cinema ke do counter hain, dono ek hi
seat bech rahe, aur ek ko doosre ka pata nahi. Kaam: ek seat kabhi do logon ko na bike, aur advance booking wale din
10 lakh ki bheed me bhi jo pay kar raha uska kaam na atke.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +-----------------+                                  +------+     +---------------------+     +-------------------+
   | User            | -------------------------------> |  LB  | --> | Kai counter         | --> | Redis + replica   |
   | seat book karna |                                  +------+     | (app server)        |     +-------------------+
   +-----------------+                                               +---------------------+
                                                                        |            |
                                                              seat map dekhna|            | seat chuni (WHERE FREE)
                                                                             v            v
                                                   +-------------------+   +-----------------------------+
                                                   | Read replica      |   | DB                          |
                                                   | (dekhne wale      |   | parchi = hold, 5 min        |
                                                   |  bahut)           |   | Pay dabaya: PAYMENT_PENDING |
                                                   +-------------------+   +-----------------------------+
                                                                                          |
                                                                                          v
                                                                     +------------------------------------+
                                                                     | PSP (Razorpay)                     |
                                                                     | ghadi ~1 min, chhotu poochhe +     |
                                                                     | webhook                            |
                                                                     +------------------------------------+
                                                                          |                         |
                                                                   SUCCESS|                         | der se kata / fail
                                                                          v                         v
                                                      +------------------------------+   +---------------------------+
                                                      | DB: SUCCESS + outbox         |   | REFUND_PENDING            |
                                                      | (ek saath) -> Ticket service |   | raat ki job -> REFUNDED   |
                                                      +------------------------------+   +---------------------------+
saath me:
  · read replica = dekhne wale bahut, likhne wale kam
  · seat chuni = dekhna + rokna ek query (WHERE FREE), parchi = hold, 5 min umar
  · Pay dabaya = parchi pe PAYMENT_PENDING, umar ruki
  · PSP ~1 min ghadi (30-55 sec + buffer), chhotu status poochhe + webhook
  · SUCCESS = DB me SUCCESS + "ticket banao" ek saath (outbox) --> ticket service
  · der se kata / fail = REFUND_PENDING --> raat ki job --> refund API --> pakke event pe REFUNDED

 1   do log ek saath D5                            ->  dekhna + rokna ek query (UPDATE WHERE FREE, hold)
 1b  DB kaunsa                                     ->  SQL (Postgres / MySQL): ek seat do ko nahi, C > A
 1c  family D5 D6 D7, beech me D7 gayi             ->  teeno ek transaction, ek booking id; ek na mile to rollback
 1d  seat map 1 ghanta khula, D5 bik gayi          ->  design nahi toota: "already booked" / refresh (sirf UI)
 2   parchi laga ke chai peene gaya                ->  parchi ki umar 5 min (hold_until), phir seat FREE
 2b  5 min hi kyun                                 ->  GPay se pay me itna lagta; BMS ka countdown
 2c  umar Redis TTL me kyun nahi                   ->  DB column (ek sach); Redis = ek aur system sambhalo, baad me
 3   parchi phaadne wala chhutti pe                ->  backup job / umar query me hi (FREE ya hold_until nikla)
 4   10 baje 10 lakh log, seat 50 hazaar           ->  server + read replica + line me lagao (virtual queue, token)
 4b  bheed ek saath aaye hi kyun                   ->  mahina pehle booking / pre-download khol do
 4c  bahut log sirf seat dekhte                    ->  seat map Redis se + sync job; faisla hamesha SQL query
 5   token 10 min, parchi bachi                    ->  do ghadi: token = gate, parchi = seat
 5b  9:59 pe seat chuni, 1 min hi mila             ->  4-5 min grace (hold ki apni umar, token se nahi kat-ti)
 6a  Pay 4:30, umar 5:00, PSP jawab 5:20           ->  seat Arpan ki: PAYMENT_PENDING pe umar nahi kat-ti
 6a2 network glitch, Pay do baar                   ->  client ki key (idempotency key), dobara aaye to purana jawab
 6b  PSP chup                                      ->  ~1 min ghadi (30-55 sec + buffer), phir FAILED; seat HELD
 6b2 1 min ho gaya, jawab nahi                     ->  popup: Haan = PSP-2 ka QR, Naa = seat turant khali (EXPIRED)
 6b3 fail ke baad seat kitni der                   ->  sirf popup ka time 1-2 min (Amazon cart), umar nahi badhate
 6b4 seedha doosre PSP pe kyun nahi                ->  paisa do baar kat sakta: pehla FAILED, der se kata to refund
 6c  back daba diya, baad me paisa kata            ->  poll + webhook; der se kata = REFUND_PENDING + refund API
 6c2 kitni der baad kat-ta, pata kaise             ->  "kitni der baad kata" likh lo (late debit, roz ka pattern)
 6c3 GPay ka apna gola, user ne app band kiya      ->  popup hamesha (backend app nahi dekhta); popup timer = seat umar
 6c4 paisa 1 ghante baad kata, user app me nahi    ->  DB me likho, Razorpay se refund; agli baar app khole tab batao
 6d  SUCCESS likha, ticket se pehle server gira    ->  SUCCESS + parchi ek saath (outbox, DB table) + relay
 6d2 payment, ticket do alag service               ->  beech me DB: ticket PENDING row, ticket service padh ke banaye
 6e  bank ne 12 min lagaye, seat Priya ko          ->  payment SUCCESS + booking FAILED: REFUND_PENDING, raat ki job
 6f  purana PENDING ne SUCCESS kaata               ->  likhne se pehle DB dekho (conditional update); DB se sync job
 6f2 PENDING aur SUCCESS ulte order me (15-Nov)     ->  har khabar pe number, 2 ruke jab tak 1 (sequence number)
 6f3 Razorpay PENDING bhejta hi nahi (1-Dec)       ->  PENDING hamara; PSP se sirf SUCCESS / FAILED (webhook / poll)
 6g  "refund shuru" ko "ho gaya" likha             ->  pakke jawab pe hi REFUNDED + stuck refund job (5 din)
 6g2 refund ke do event                            ->  "shuru" = REFUND_PENDING, "poora" = REFUNDED
```

Arpan: NFR wo jo hum engineer ki tarah dekhte: Redis, replica, kai server, load balancer, kuch atke nahi; koi line me aaya aur bahut der khada raha, uski parchi khatam ho gayi aur bina pay kiye chala gaya, 8 minute khade rehne ka fayda hi nahi hua, aisa na ho. Paisa lautana PSP ka kaam hai; hamara kaam bas refund maangna aur DB me hisaab rakhna (REFUND_PENDING, pakka jawab pe REFUNDED).

**Shard pe (Arpan):** BookMyShow me shard nahi, partition kar do. Shard ki ek keemat hai, shard karna matlab apni aisi-taisi karwana. AWS jaise bahut bade platform, ya bank jo sab jagah faila hai, wahan shard keh sakte. BookMyShow India me bahut bada bhi ho to partition kar lo, thoda indexing laga do. Shard bahut alag duniya hai; hum aise hi bol dete "shard kar do", par companiyan 10 baar sochti hain.

**FR dobara, chain dekh ke (Arpan):** FR wo jo BookMyShow asal me karta hai. Chain me har baar seat dekhna, rokna, pay karna, book karna hi ho raha. To FR ke liye dikkat dekhne ki zaroorat nahi: seat dekho, seat hai to book karo, book kiya to paise kaato, paise kate to seat do, bas.

## FR / NFR / Numbers (interview me pehle 2 minute)

```
FR / NFR (ratna nahi, har baar khud nikaalo; dono chhote, max 3-4):
FR   System kya karega? App khol, user ki journey pe chal: kya-kya karta hai.
NFR  System kaise chale? SCALD:
     S  Scalability        kis bheed pe toot sakta (mota shabd, aage baat ke liye)
     C  Consistency        galat cheez na ho (atomic: check aur ghatao ek saath · idempotent: dobara request = ek hi baar)
     A  Availability       band to koi na ho; likho tabhi jab faisla ho: kuch gira to C > A ya A > C, ya ek hissa gira to baaki chalein
     L  Latency            kitna tez
     D  Durability         kho na jaaye
     Chhanni: jo hamare haath me nahi wo NFR nahi. Kafka / Redis NFR me nahi, design me aate hain.
```

BMS pe chala ke:
```
FR   seat dekho · khaali ho to book karo · pay karo
NFR  S  advance booking, 10 baje ~10 lakh log ek saath
     C  do log ek seat na le sakein · kata to seat, seat nahi to refund pakka
     CAP  C > A: ek seat do ko dene se behtar "thodi der baad try karo"
     L  paisa kata ho ya PSP chup ho, user ko saaf jawab jaldi (faltu ghoomta gola nahi)
     refund kab pahunche = PSP / bank ke haath, NFR nahi
```

Pehle sawaal: scope sirf seat dekho / roko / pay / ticket? (city-wise show, recommendation, review, concert baaki interviewer maange to) · seat kitni der HELD? (hamara 5 min; pay nahi to chhoot jaati, kadam 2, 3) · PSP (Razorpay jaisa) ka timeout kitna? (~1 min me na ho to FAILED + popup, kadam 6b; baad me kata to refund, 6e)

```
Numbers sirf jahan faisla badle: advance booking 10 baje ~10 lakh log ek saath, itna hi bahut
        -> line + padhne wali copy (kadam 4)
Shard   nahi: shard ki keemat badi hai, companiyan 10 baar sochti hain. Bada ho to pehle partition + index
API     (Arpan: "teen API bahut hai, aur kuch to hai nahi")
        GET  seat map   -> poori seat mapping lo (kaun khaali, kaun bhari)          (FR 1)
        POST seat book  -> kaunsi seat book ki (seat roko, parchi lagi)             (FR 2)
        POST payment    -> paisa kaato (PSP), kata to seat do                       (FR 3)
```

---

## 1. Do counter, ek seat (dekhna aur parchi lagana ek saath)

Maine D5 chuni aur "book" dabaya, usi second ek aur ladke ne bhi D5 pe book dabaya. Dono ke app ne seat khaali dekhi,
aur dono ko "seat mil gayi" aa gaya. Ye isliye hua kyunki seat dekhna aur seat book karna alag-alag rakha tha, beech
me doosra ghus gaya. To dono ko ek saath rakho. Maan lo do counter hain, main is counter pe, doosra us counter pe, aur
andar ek hi seat bachi. Dono counter ko nahi pata ki doosra bhi wahi seat bech raha. Maine kaha "ek seat chahiye, lo
mere paise". Mere counter wale ne jaake seat pe ek parchi rakh di: "ye Arpan ki seat hai, Arpan iska payment karega,
ye Arpan ko milegi, kisi aur ko nahi." Doosra counter wala dekhta hai "achha, yahan Arpan ki parchi lagi hai, ise main
bech nahi sakta", aur ladke ko bol deta hai "tu ja bhai, seat book ho gayi".

**Asli naam:** dekhna aur parchi ek saath = ek hi query `UPDATE seats SET status = HELD ... WHERE seat = D5 AND
status = FREE`, parchi = hold, doosre counter ko mana = uski query me 0 row badli, "seat chali gayi".
Register = SQL DB (Postgres): data chhota,
aur pay hua to seat + booking + payment teeno ek saath badlein ya koi nahi, ye transaction SQL ka seedha kaam hai.

**Maan lo Arpan ko family ke saath D5, D6, D7 teeno chahiye; counter wale ne D5, D6 pe parchi lagayi, D7 tak pahuncha to usi second doosre counter wale ne D7 pe Priya ki parchi laga di:** Ye almost same hai. D5 D6 D7 ka kaam ek saath hi hoga, alag-alag nahi: dekhna aur rokna teeno ka ek hi baar, beech me koi nahi aa sakta. Agar teeno available hain tabhi book karo. Maan lo mujhe D1 se D10 poora block chahiye, to main beech me khada hoke bolunga "sab sun lo, D1 se D10 meri", ek parchi pe likh dunga aur sab counter wale usi parchi se padhenge. Jaise ek chhotu board leke khada ho gaya: "D1 se D10 book hai, ise koi book nahi karega".
**Asli naam:** "teeno ek saath, beech me koi nahi" = ek transaction (all-or-nothing, UPDATE ... WHERE seat IN (...) AND FREE; ek bhi na mili to rollback, kisi pe parchi nahi), "ek parchi poore block ki" = ek booking id ke neeche saari seat.

**DB kaunsa:** check + book ek hi update me; consistency over availability, ek seat do ko nahi -> SQL, NoSQL nahi.
**Asli naam:** atomic conditional UPDATE, SQL.

**Maan lo Arpan seat map khol ke 1 ghanta baitha, is beech D5 kisi aur ne le li:** design nahi tootta. Seat tab tak hold
jab tak pay nahi; "ye seat book ho chuki" dikha do ya "seat map badal gaya, refresh karo" ka button. Sabko Redis me daal ke
live dikhane ka matlab nahi. **Asli naam:** purana seat map = sirf UI baat, asli roka upar ki ek query.

```mermaid
flowchart TB
    A["Arpan: ek seat chahiye,<br/>lo mere paise"]:::card
    L["Doosra ladka: D5"]:::card
    C1["Mera counter<br/>(server)"]:::card
    C2["Doosra counter<br/>(server)"]:::card
    subgraph EK["DEKHNA + BOOK KARNA EK SAATH"]
        D[("D5 pe parchi: ye Arpan ki,<br/>kisi aur ko nahi (hold)")]:::pill
    end
    X["Doosra counter: parchi lagi hai,<br/>tu ja bhai, seat book ho gayi<br/>(hold)"]:::bad
    A --> C1
    L --> C2
    C1 --> D
    C2 --> D
    D -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Parchi laga ke chai peene chala gaya (5 minute ki parchi)

Maine D5 pe parchi laga di, phir pay kiye bina phone rakh ke chai peene chala gaya, aur kabhi wapas nahi aaya. Ab D5 pe
hamesha ke liye meri parchi, koi aur le hi nahi sakta. To parchi ko bas thodi der ke liye wahin rehne do. Counter wala
dekh raha: "ye payment kar raha, chal main 5 minute tak dekhta hoon. Aa gaya to theek, nahi to hata dunga yahan se."
Usne 5 minute intezaar kiya, main nahi aaya, to parchi phaad ke phenk di. Seat agle ke liye.

**Asli naam:** 5 minute tak dekhta hoon = hold expiry (`hold_until = now + 5 min`), parchi phaad ke phenk di = hold
hata ke seat wapas FREE, pay aa gaya to HELD -> BOOKED.

**Maan lo umar Redis TTL me kyun nahi:** DB column kaafi; Redis abhi early stage, ek aur system sambhalna, gira to
keys ka kya. **Asli naam:** hold_until column, ek hi sach.

**Aur neeche (5 minute hi kyun):** 5 minute isliye kyunki GPay se pay karne me itna waqt lagta; aur BMS sach me aisa karta, ek baar maine timer me pay nahi kiya to seat chali gayi.
**Asli naam:** hold ki umar = aam pay ka waqt; BMS countdown = hold_until.

```mermaid
flowchart TB
    A["Arpan parchi laga ke<br/>chai peene gaya<br/>(hold)"]:::bad
    subgraph PM["PARCHI THODI DER KE LIYE<br/>(hold_until)"]
        D[("Counter wala 5 minute tak<br/>dekhta (hold_until)")]:::pill
    end
    F["Nahi aaya: parchi phaad di,<br/>seat agle ke liye (FREE)"]:::good
    A --> D
    D -- "5 minute, pay nahi" --> F
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PM fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Parchi phaadne wala chhutti pe (chhota bhai, ya parchi pe hi umar)

Parchi phaadne wala counter wala har minute ghoom ke purani parchiyan dekhta hai. Aaj wo chhutti pe hai. Meri parchi
ko 20 minute ho gaye, abhi bhi D5 pe lagi, aur naya aadmi D5 lena chahta hai. Sabse pehli baat, parchi uthane wala
chhutti pe hai to uska ek chhota bhai rakh lo, wo kaam kar lega, ya us din ke liye uska replacement lao. Ya phir hum
us parchi pe hi umar laga dein ki wo apne aap wahan se gayab ho jaaye: parchi 5 minute tak yahan padi hai, 5 minute ke
baad tu hat ja, parchi khatam. Tab naya aadmi aaye to counter khud dekh leta hai ki parchi ki umar nikal chuki,
phaadne wale ka intezaar hi nahi.

**Asli naam:** chhota bhai / replacement = backup safai job (purane HELD ko FREE karta, taaki map pe seat jaldi khaali dikhe), parchi pe hi umar = shart
query me hi: `WHERE status = FREE OR (status = HELD AND hold_until < now)`, phaadne wale ka intezaar nahi.

```mermaid
flowchart TB
    X["Parchi phaadne wala chhutti pe,<br/>parchi 20 minute se lagi<br/>(safai job)"]:::bad
    N["Naya aadmi: D5 chahiye"]:::card
    subgraph DR["DO RAASTE"]
        B(["Chhota bhai / replacement<br/>(backup safai job)"]):::pill
        U(["Parchi pe hi umar: 5 minute baad<br/>apne aap gayab<br/>(hold_until query me)"]):::pill
    end
    OK["Umar nikal chuki: D5 naye ki"]:::good
    X --> B
    N --> U
    U --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. 10 baje 10 lakh log (counter badhao, alag diary, hall jitne andar)

Avengers ki advance booking subah 10 baje khuli. 10 lakh log ek saath app pe toot pade, seat sirf 50 hazaar. Servers
doob gaye, aur jo asli me pay kar rahe the unke page bhi atke. To pehle counter badhao, server badhao. Phir jo sirf
dekhne aa raha uske liye ek alag diary, aur jo kuch hilane aa raha (parchi lagana, pay) uske liye alag diary, primary
aur replica wali cheez. Aur thode-thode log andar jaao, zyada nahi. Sabse pehli baat, cinema ki capacity kitni hai,
utne log andar. Maan lo mere hall me 1000 ki jagah aur saamne 5000 khade, to 1000 andar jaao, baaki 4000 ghar jaao. Aur
wo line me lago: "le bhai, ye teri parchi, tu jaayega, phir agla number tera."

Isi pe ek aur raasta (ek saath aane hi mat do, booking pehle se khol do): bheed ko aane se pehle baant do. Badi film / game me booking ya download pehle khol dete,
to log mahine bhar me dheere-dheere seat lete hain, aur release ke din server pe ek saath bheed nahi aati. Interview me: "Sir, hum
mahina pehle booking khol dete hain, to itna shor aata hi nahi."

**Asli naam:** counter / server badhao = kai BMS Service machine (load balancer ke peeche), kuch hilane wali diary =
SQL primary (saari HOLD / BOOKED query yahin), dekhne wale ki alag diary = read replica (seat map yahan se), capacity
jitne andar baaki line me = virtual queue (waiting room), ye teri parchi agla number tera = token (andar aane ka pass, umar 10 minute). Replica thoda peeche ho to chalega: map
sirf dikhata hai, faisla primary ki query karti hai. Server badhane se line wala kaam nahi hota, kyunki jhagda seat ki
chand rows pe hai, ek row ek hi jagah lock hoti hai; bheed ko register tak pahunchne se pehle hi rokna padta hai.

*Asli company:* Shopify pe ek badi sale (2016) ne poora DB shard gira diya, usi shard ki baaki dukaanein bhi band. Fix: load balancer pe hi checkout ki had, bache logon ko error nahi, line wala page (2017). Padh: https://shopify.engineering/surviving-flashes-of-high-write-traffic-using-scriptable-load-balancers-part-i

**Aur neeche (seat sirf dekhne wale bahut):** Bahut log sirf seat dekhte hain, book nahi karte; unke liye DB pe jaane ka matlab nahi, seat Redis se dikhao. Seat book hui to Redis se hata do, peeche job map saaf karti rahe. Job band ho to bhi dikkat nahi, shart query me hai (hold_until <= now), job bas map saaf karti. Redis sirf dekhne ke liye, faisla hamesha SQL ka: Ravi ko Redis me seat khaali dikh gayi tab bhi kadam 3 wali query chalegi aur SQL bolega seat book ho chuki.
**Asli naam:** seat map Redis cache (book pe hatao + sync job), sach = SQL, faisla conditional UPDATE.

```mermaid
flowchart TB
    U["10 baje 10 lakh log,<br/>seat 50 hazaar"]:::bad
    subgraph LN["CAPACITY JITNE ANDAR, BAAKI LINE ME"]
        W(["Le bhai, ye teri parchi,<br/>agla number tera (token)"]):::pill
    end
    S["Counter badha de, server badha de<br/>(machine badhana)"]:::card
    subgraph DY["ALAG DIARY<br/>(read replica)"]
        P[("Hilane wale ki diary<br/>(primary)")]:::card
        R[("Dekhne wale ki diary<br/>(read replica)")]:::pill
    end
    U --> W
    W --> S
    S --> P
    S --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style DY fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Token khatam, parchi baaki (do alag ghadi)

Line me mera number aaya, andar jaane ka token mila jo 10 minute chalega. Maine 8ve minute pe D5 chuni, to D5 pe 5
minute ki parchi lagi. 10ve minute pe token khatam, par parchi ke 3 minute baaki. Pay kar paaunga? Haan. Humne token
diya, wo andar aa gaya, iska matlab wo authenticate ho chuka, ab koi dikkat nahi. Andar aa gaya, to haan bhai, seat
ruk gayi iske liye. Use utne time me payment karna hai jo uske liye allot hua. Kar diya to theek, nahi to parchi hata
do, seat agle ki.

**Asli naam:** token = sirf gate ka pass, hold = seat ki ghadi (`hold_until`). Do alag ghadiyan: token gate ki, hold
seat ki; pay ka faisla sirf hold ki ghadi karti.

Isi pe ek aur raasta (der se seat chuni to 4-5 min ka grace): koi 9:59 pe seat chune to token ke hisaab se 1 minute hi milega, ye galat baat hai. Seat chunte hi grace (4-5
minute) do: 9ve minute pe chuni to 14 tak pay kar sakta, nahi to bahar. **Asli naam:** grace = hold_until.

```mermaid
flowchart TB
    A["Arpan: token mila (10 min),<br/>8ve minute pe D5 chuni"]:::card
    subgraph G1["GHADI 1: GATE<br/>(token)"]
        T(["Token: andar aa gaya,<br/>authenticate ho chuka"]):::pill
    end
    subgraph G2["GHADI 2: SEAT<br/>(hold_until)"]
        H(["Parchi 5 minute: seat ruk gayi,<br/>utne time me payment<br/>(hold)"]):::pill
    end
    OK["10ve minute token khatam,<br/>par parchi baaki: pay kar paayega<br/>(hold)"]:::good
    A --> T
    T --> H
    H --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G1 fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style G2 fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Pay dabaya, PSP dheema, parchi ki umar nikal gayi (status likh lo)

### 6a. Seat kiski?

Maine 4:30 pe Pay dabaya, PSP dheema. 5:00 pe parchi ki umar khatam, 5:10 pe Priya D5 maang rahi, aur PSP ka jawab
5:20 pe aata hai (Pay ke 50 second baad, 6b ki 30-55 sec ghadi ke andar) "paisa kat gaya". Time ke andar Pay dabaya to seat meri, Priya ko nahi; humne vaada kar diya, warna
consumer court ka case. PSP dheema hai to galti meri nahi, hamari taraf ki hai. To parchi pe status likh lo: pay chal
raha hai, PSP ka jawab baaki. Jab tak ye likha hai, umar badha do, seat kisi aur ko dikhe hi nahi. Ya query me hi daal
do.

**Asli naam:** status likh lo = HELD -> PAYMENT_PENDING (Pay dabate hi), umar badha do = is status pe hold expire nahi
hota (na query na safai job isko chhoote). PSP ka SUCCESS -> BOOKED.

**Maan lo network glitch, Pay do baar dabaya:** Key client hi banayega, server nahi, kyunki request client ki taraf se aa rahi; jaise GPay ke server key banake saath bhejte, hum us key ke hisaab se aage process karte. Wahi key dobara aaye to "process ho rahi" ya "ho chuki" lauta do.
**Asli naam:** client idempotency key (app banaye), server pe key dekh ke purana jawab.

### 6b. Maan lo chhotu (PSP) jawab hi nahi de raha, 1-2 baar jagaya phir bhi chup

PSP do hi haal me hota: haan bola to BOOKED. Dheema hai to 1-2 baar ping, phir bhi chup to booking FAILED dikha do, kyunki
peeche line lagi hai. Par seat mat chhodo: user to pay kar raha, dikkat Razorpay / bank ki taraf se, seat chhodi to galti
hamari. Seat parchi ki bachi umar tak Arpan ki HELD (zyada se zyada popup ka time, 1-2 minute; neeche 'seat kitni der'), wo dobara pay kare (doosre PSP pe); popup pe Naa dabaya to
seat turant agle ki. Jaise do ladke: ek baar-baar mana kar raha, to "chhod, doosra ladka tu ja": ab jo bhi naya pay karne aaye, doosre
PSP pe. Agar dheeme wale ne peeche se paisa kaat liya tha, to wo hamari id se pata chalega (user seedha PSP se baat nahi
karta, beech me hum hain). User ko bolo "paisa kata ho to wapas aa jaayega, dobara pay kar le", baad me kata nikla to
paisa wapas. Hum perfect system ke peeche nahi: PSP hamare bas me nahi, perfect
consistency maango to ticket bik hi nahi sakte; bas user se saaf baat aur paisa wapas.

**Asli naam:** 1-2 baar ping = status check retry (timeout), payment FAILED dikha do, seat mat chhodo = payment attempt FAILED, booking HELD thodi der (popup ka time, FAILED wale update me nayi hold_until), Naa ya time khatam = EXPIRED,
naye log doosre PSP pe = circuit breaker -> PSP-2, hamari id = payment id, baad me kata nikla to wapas
= reconciliation job + refund.

**Ghadi pakki:** ghadi lagbhag 1 minute, 30-55 second + 5 second ka buffer: Razorpay ki taraf hum baithe nahi
reh sakte, peeche aur log hain, aur user khud pareshan hota "seat hui ya nahi, paisa kata ya nahi". Gole ke beech UI pe likho
"tumhara payment process ho raha hai, bank se jawab aate hi batayenge", peeche chhotu Razorpay se poochhta rahe. 1 minute ke
andar paisa kata to seat BOOKED, refund nahi. 1 minute ho gaya aur jawab nahi, to "booking fail hui, paisa kata hoga to wapas
aa jaayega, seat abhi bhi tumhari hai". Saath me UI pe popup:
"pehla payment fail hua, dikkat ho to refund kar denge ya reach out karo; isi seat ko book karna hai to dobara pay karo,
Haan / Naa". Haan = QR dobara khule, is baar doosre PSP ka (Razorpay jaisi doosri service), pay hua to BOOKED. Naa = seat turant khali,
apni jagah wapas. Seat ki umar (TTL) ab nahi badhate (fail ke baad seat sirf popup ke time, 1-2 minute, phir khali), seedha user se poochh lo; 99% Haan dabayega kyunki galti hamari taraf
ki. Har cheez backend se nahi, UI bhi kaam karta. DB me likho: booking fail, paisa kata ho to refund; Razorpay ko bolo "kata ho to
lautao", wo jawab dega "process kar diya", tab hum REFUNDED likhte. 1 minute ke baad aaya "paisa kat gaya" = refund.
**Asli naam:** client timeout ~60 sec, PAYMENT_PENDING UI message + status poll, 1 minute ke andar SUCCESS = BOOKED, baad me
= attempt FAILED + booking HELD + UI popup "dobara pay?" (Haan = PSP-2 ka QR, Naa = turant EXPIRED, hold_until = abhi + popup ka time), der se SUCCESS = REFUND_PENDING + refund API, dobara pay = PSP-2.

**Arpan (seat kitni der, 1-Dec):** Payment fail ke baad seat thodi der hi rukti, popup ka time (lagbhag 1-2 minute), 1-10 minute nahi; uske baad seat doosre ke liye khul jaati. Jaise Amazon cart: cart me daala matlab tumhara nahi, thodi der baad out of stock dikh sakta.

**Asli naam:** payment FAILED wale update me hi hold_until = abhi + popup ka time (ek hi ghadi); Haan dabaya to usi ke andar dobara pay, Naa ya time khatam = seat khali (EXPIRED).

**Aur neeche (doosre PSP pe seedha kyun nahi):** Doosre PSP pe bhejne me paisa do baar kat sakta, use pata nahi pehla pending hai; isliye pehla FAILED likho, baad me kata to refund.
**Asli naam:** failover me double charge ka khatra -> FAILED + der se kata to refund.

**Arpan (Razorpay onboarding partner hai, 30-Dec):** Razorpay apna bhai nahi, uske andar kya chal raha usse lena-dena nahi. SUCCESS bola to hi seat book; sirf gola ghoom raha hai aur seat de di to nuksaan hum jhelenge. Uski books me 10 din tak chalta hoga, hamari seat minute-second me bikti hai: time ke andar aaya to theek, nahi to taala hatao, seat agle ko. 1 minute 20 second pe paisa kata aur seat ja chuki, to seat doosre ki hi, iska paisa refund. Ye baat shuru me requirement me hi pooch lo: "sir, time ke baad paisa kata to kya karein?"

**Asli naam:** PSP ke pakke jawab pe hi BOOKED, taala hatao = hold release (EXPIRED), der se kata = late payment -> REFUND_PENDING, shuru me poochna = late payment policy ek functional requirement.

```mermaid
flowchart TB
    A["Arpan: Pay 4:30, PSP dheema"]:::card
    subgraph SL["PARCHI PE STATUS LIKH LO<br/>(PAYMENT_PENDING)"]
        D[("Pay chal raha, PSP ka jawab baaki:<br/>umar badha do (PAYMENT_PENDING)")]:::pill
    end
    P{"PSP (chhotu)"}:::card
    B["Haan: BOOKED"]:::good
    F["1-2 baar ping, phir bhi chup:<br/>payment FAILED, seat HELD rahe<br/>(dobara pay)"]:::bad
    R["Paisa kata ho to wapas<br/>(payment id, refund)"]:::card
    N["Naye log: doosra ladka<br/>(PSP-2)"]:::good
    A --> D
    D --> P
    P -- "haan" --> B
    P -. "chup" .-> F
    F --> R
    F -.-> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

### 6c. Back dabaya, app band, phir paisa kata: ab?

6b wala gola ghoom hi raha tha, popup aane se pehle hi maine thak ke back daba diya, app band. Thodi der baad Razorpay ne
paisa kaat liya. Mujhe lag raha: paisa gaya, seat bhi gayi.

Razorpay kitni der lega, wo hamare haath me nahi, uska design hai. User ko zyada der nahi rok
sakte, itne me to Doomsday ka poora hall book ho jaayega. To 30 se 55 second gola ghumao, uske
baad saaf bol do: "payment abhi ho nahi pa raha, paisa kata hoga to apne aap wapas aa jaayega, doosre tareeke se pay kar
lo". Doosra pay doosre PSP pe (Razorpay jaisi doosri service), Razorpay pe nahi. Seat mat chhodo, parchi ki bachi umar tak Arpan ki HELD (6b; 1-Dec: popup ka time, 1-2 minute):
peeche picture ki line lagi hai aur log 1 minute bhi nahi rukte, par dikkat hamari taraf ki hai, user ki nahi.

Pehla payment DB me FAILED likh do (booking nahi, wo HELD rehti). Peeche hum khud Razorpay se poochte rahenge, aur uska event bhi aayega (paisa katte hi,
jaise S3 bhejta), hum "mil gaya" bol dete. Baad me pata chala paisa kata tha, to Razorpay ko bolo "is user ka paisa
lautao"; kata tha to wo wapas karega; pakka jawab aaye tab REFUNDED.
Paisa Razorpay ne kaata, lautayega bhi wahi. Badi film pe 3-4 company (Razorpay jaisi doosri service) line me.

**Aur neeche (kitni der baad kat-ta, pata kaise):** 30-55 sec hamare liye hai: itni der peeche chhotu Razorpay se poochhta rahe, phir bhi jawab nahi to payment FAILED maano. User ko zyada nahi latka sakte; Razorpay ne 5 minute baad event bheja to 5 minute khade thodi rahenge. Aise der se katna bahut kam hota hai, aam taur pe 1 minute ke andar jawab aa jaata hai. Baad me paisa kata to Razorpay event bhejega; table me alag column "kitni der baad kata" (jaise Uber me). Isse roz ka pattern dikhega (10 me se 5 user ke har baar 2 minute baad kate).
**Asli naam:** "chhotu poochhe" = status polling, "Razorpay khud bataye" = webhook; "kitni der baad kata" = late debit likh lo (reconciliation).

Aur neeche (UPI app ka apna gola, user back daba de to): GPay se pay kar raha hoon. GPay ka gola hamare server pe nahi, to 1 minute ho ya 10
minute, wo sawaal hi nahi. Back dabaya aur paise kate hi nahi = user khush. Do haal: (1) user app me ruka, 10 second me
"fail" aaya -> wahin popup "seat tumhari, dobara pay karo", dobara pay doosre PSP pe. (2) user ne back daba ke app band
kar diya: 1 minute rokenge (6b wali ghadi), chhotu peeche dekhta, kata to seat book; uske baad khatam (peeche bheed, chhotu 10 minute
busy nahi reh sakta), payment FAILED (booking HELD rehti). Popup phir bhi bhejo, kyunki backend ko pata hi nahi app band hai:
"booking fail, paise kate to wapas, seat abhi tumhari, dobara pay karo". Popup pe timer (1-2 minute (andaza), train booking
jaisa), utni der seat uski; pay kiya to normal booking (Razorpay ne kaata to seat book), timer khatam to seat chhodo.
Paise 2 minute, 10 minute ya 1 ghante baad kate: DB me likh lo, Razorpay ko bolo "kata ho to refund karo", aur user agli
baar app khole tab dikhao "booking fail, paise kate to wapas aa jaayenge".

**Asli naam:** 30-55 sec gola = hamara client timeout,
doosra pay doosre PSP pe = PSP failover
(backup PSP), khud poochte = status poll, event = webhook, "mil gaya" = ack (2xx), baad me kata nikla to lautao =
REFUND_PENDING + raat ki refund job (BMS 6e) + refund API (Razorpay ko bolo lautao), REFUNDED sirf pakke jawab pe.

```mermaid
flowchart LR
    G["30-55 sec gola<br/>(hamari ghadi)"]:::card --> P{"Paisa kata?"}:::card
    P -- "haan: event (webhook)" --> S["Seat BOOKED,<br/>'mil gaya' (ack)"]:::good
    P -. "chup" .-> F["Payment FAILED dikhao, seat HELD:<br/>kata to wapas, doosra pay doosri service pe"]:::bad
    F -.-> R["Baad me kata nikla:<br/>Razorpay lautaye (refund)"]:::pill
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

### 6d. SUCCESS likha, ticket bolne se pehle server gira (SUCCESS + parchi ek saath)

Razorpay ka event aaya "paisa kat gaya", parchi pe SUCCESS likh diya. Ticket banane wale ko bolne hi wale the ki server
gir gaya. Restart ke baad parchi SUCCESS hai, koi chhotu use nahi uthata; paisa kata, ticket kabhi nahi bana.

SUCCESS likhna aur ticket book karna do alag kaam nahi, ek jagah hon. SUCCESS ke saath hi parchi pe likh do "Arpan ne
paisa de diya, D5 book karna hai". Koi bhi aaye, kahin se bhi aaye, parchi dekh ke D5 book kar de. Server gire to bhi
parchi wahin padi.

**Asli naam:** SUCCESS + parchi ek saath = transactional outbox (hamare DB ki table, SUCCESS ke saath ek hi DB transaction me; server gire to bhi row bachi), parchi dekh ke book = relay (wo chhotu jo
outbox ki row padh ke ticket service ko bhejta).

Isi pe ek aur raasta (do service, beech ka dabba, ticket PENDING): payment aur ticket alag service, beech me ek dabba (DB): usme likh do "Arpan ka payment poora, ticket PENDING". Ticket
service gire ya server gire, DB me entry wahin; jo bhi aaye pending padh ke ticket banaye, phir entry hatao.
**Asli naam:** dabba = DB, PENDING wali entry = outbox / pending table ki row, consumer poll + retry.

```mermaid
flowchart LR
    E["Event: paisa kata"]:::card --> T
    subgraph T["EK SAATH (ek DB transaction)"]
        S[("Parchi: SUCCESS<br/>(payment status)")]:::pill
        O[("Parchi: D5 book karna hai<br/>(outbox, DB ki table)")]:::pill
    end
    T --> R["Chhotu parchi padhe<br/>(relay)"]:::card --> K["Ticket bana"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style T fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

### 6e. Bank ne 12 minute lagaye, seat Priya ki, paisa kata (alag haalat + raat ki refund job)

Maine parchi ki umar ke andar Pay dabaya, bank ne 12 minute lagaye. 6a se Pay dabate hi parchi ki umar ruk gayi thi, par 6c
wali 30-55 second ki ghadi nikal gayi, payment FAILED dikha, popup pe maine Naa dabaya,
seat turant khuli, D5 Priya ko mili. 12ve
minute pe event: "Arpan ka paisa kat gaya".

Razorpay kitni der leta, wo hamara design nahi. Hamare haath me itna: Pay dabate hi ek chhotu Razorpay se har kuch
second poochhta rahe, jawab aaye to bata de. Window khatam to seat khul gayi, Priya ne book kar li, ye theek hai. 12-13
minute pe "paisa kat gaya" aaya, to DB me likho: paisa kata, seat nahi, refund dena hai. UI pe "booking fail, paisa 2-3
din me wapas". Raat ki sync job saare baaki refund karegi, warna Razorpay ko bolo "lautao".

**Asli naam:** window khatam = 30-55 sec pe payment FAILED, phir popup pe Naa to seat turant khuli (EXPIRED), chhotu poochta = status poll job, paisa kata seat nahi = payment SUCCESS + booking FAILED (do alag
haalat), refund dena = REFUND_PENDING, raat ki sync job = refund / reconciliation job, lautao = refund API.

```mermaid
flowchart LR
    P["Pay dabaya"]:::card --> C["Chhotu Razorpay se<br/>poochta rahe (status poll)"]:::card
    C -. "~1 min: payment FAILED, popup pe Naa" .-> W["Seat khuli,<br/>Priya ne li"]:::bad
    C -- "12 min: paisa kata" --> D[("DB: payment SUCCESS,<br/>booking FAILED, REFUND")]:::pill
    D --> N["Raat ki job:<br/>Razorpay lautaye (refund)"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

### 6f. Purana PENDING naye SUCCESS ke upar likh gaya (sach ek jagah, haalat sirf aage)

Event aaya SUCCESS, parchi pe likha. 2 second baad chhotu ka purana jawab "PENDING" (SUCCESS se pehle poochha tha, raste
me atka tha) pahuncha aur parchi wapas PENDING ho gayi. Sach ek hi jagah ho, mote register (DB) me. Razorpay ka event
sach hai; jo bhi likhe (event ya chhotu), pehle DB dekhe: SUCCESS hai to purana PENDING phenk de. Parchi pe galat reh gaya to sync
job DB se utha ke parchi theek kare, ulta kabhi nahi.

**Asli naam:** mota register = source of truth (DB), SUCCESS ke upar PENDING nahi = conditional update (sirf tab likho
jab abhi PENDING ho), haalat sirf aage = state machine, DB se parchi theek = reconciliation / sync job.

Isi pe ek aur raasta (PENDING aur SUCCESS order se; 15-Nov ke scene pe, asal me Razorpay PENDING bhejta hi nahi): khabar pe number (PENDING 1, SUCCESS 2); 2 pehle aaye to 1 ka intezaar, phir order se. 1 aaye hi na to
1-2 second baad chhotu Razorpay se pooche "paisa kata?", kata hai to book.
**Asli naam:** sequence number (out-of-order hold), timeout ke baad status poll.

**Arpan (1-Dec): Razorpay PENDING bhejta hi nahi.** PENDING hum khud likhte (Pay dabaya tab); Razorpay se bas itna: paisa kata ya nahi. Kata = SUCCESS, nahi = FAILED, jawab nahi to hamare DB me PENDING hi. Jawab chhotu poll karke laaye ya Razorpay webhook bheje. Der se aaya purana jawab SUCCESS ke upar na likhe, isliye pehle DB dekho.
**Asli naam:** PENDING = hamara status, PSP se sirf final jawab (webhook / status poll), conditional update (haalat sirf aage).

```mermaid
flowchart LR
    subgraph PAY["PAYMENT (paisa)"]
        P1(["PENDING"]):::pill --> S1(["SUCCESS"]):::good
        P1 --> F1(["FAILED"]):::bad
        S1 -. "seat nahi mili" .-> R1(["REFUND_PENDING"]):::pill --> R2(["REFUNDED"]):::good
    end
    subgraph BOOK["BOOKING (seat)"]
        H1(["HELD"]):::pill --> PP(["PAYMENT_PENDING"]):::pill --> B1(["BOOKED"]):::good
        H1 --> E1(["EXPIRED"]):::bad
        PP -. "pay fail (~1 min), popup Haan:<br/>dobara pay (PSP-2)" .-> H1
    end
    PAY ~~~ N["Sirf aage, peeche kabhi nahi:<br/>SUCCESS ke upar PENDING nahi"]:::card
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PAY fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style BOOK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

### 6g. "Refund shuru" ko "refund ho gaya" likh diya, 5 din baad paisa nahi aaya (pakka jawab tak pending)

Raat ki job ne Razorpay ko "lautao" bola, Razorpay bola "refund shuru", aur job ne DB me "refund ho gaya" likh diya. Razorpay
se "refund poora" ka pakka jawab kabhi aaya hi nahi. "Shuru" ka matlab "ho gaya" nahi: pakka jawab aane tak REFUND_PENDING hi likho, paise me galat jawab
kabhi nahi (consumer court me ungli hum pe). Ek job 5 din se purane pending refund nikaale aur Razorpay se poochhe.

**Asli naam:** REFUND_PENDING -> REFUNDED / REFUND_FAILED = refund state (sirf PSP ke pakke jawab pe),
5 din se purane poochho = stuck refund job (reconciliation).

Aur neeche (refund ke do event: shuru, phir poora): paise dekar ladka bheja, wo bole "pahuncha diye", to uske bolne se nahi maante, saamne wale se poochhte.
Waise hi "refund shuru" pe REFUND_PENDING, "refund poora" event pe hi REFUNDED.

```mermaid
flowchart LR
    R["Raat ki job:<br/>Razorpay, lautao"]:::card --> D[("DB: REFUND_PENDING")]:::pill
    D -- "event: refund ho gaya" --> OK(["REFUNDED"]):::good
    D -- "event: fail" --> X(["REFUND_FAILED,<br/>dobara / support"]):::bad
    D -. "5 din se pending" .-> J["Job: Razorpay se poochho"]:::card
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```


---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["User"]):::pill --> LB["LB"]:::card --> C["Kai counter (app server)"]:::card
    C -- "seat map" --> RR[("Read replica")]:::card
    C -- "seat chuni: WHERE FREE" --> DB[("DB: parchi = hold, 5 min")]:::pill
    DB -- "Pay: PAYMENT_PENDING" --> PSP["PSP (Razorpay)<br/>ghadi ~1 min, status + webhook"]:::card
    PSP --> OB["SUCCESS + outbox"]:::card --> T(["Ticket service"]):::good
    PSP -. "der se / fail" .-> RF["REFUND_PENDING<br/>raat ki job -> REFUNDED"]:::bad
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [BMS_HAND_NOTES.md](BMS_HAND_NOTES.md)

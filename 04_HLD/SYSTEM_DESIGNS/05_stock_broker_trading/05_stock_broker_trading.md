# Stock trading: Arpan aur Ravi ki kahani

Arpan TCS ke 10 share 3500 pe kharidna chahta hai, Ravi apne 10 TCS 3500 pe bechna chahta hai. Dono ek-doosre ko
jaante nahi, aur unke jaise lakhon log har second order daal rahe. Kaam: sahi log aapas me milein, paisa aur share
hamesha sahi, aur sauda ho gaya to sabko pata chale. (Chaabi wali baat banking jaisi, live bhaav chat jaisa.)

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
+-------------+     +-----+     +--------------------------------+
| Arpan / Ravi| --> | LB  | --> | order server (IndMoney, kai)   |
| (app, KYC)  |     +-----+     | paisa / share hold             |
+-------------+                 | idempotency key                |
       ^                        +--------------------------------+
       |                                       |   (ek aur raasta: IPO bheed pe yahan Kafka, peeche worker)
       |                                       v
       |                        +--------------------------------+
       |                        | matching engine                |
       |                        | har share ki ek book, 1 thread |
       |                        | book RAM me (tez)              |
       |                        | har order parchi pe (order log)|
       |                        | 3-4 copy, failover             |
       |                        +--------------------------------+
       |                                       |  sauda hua
       |                                       v
       |                        +--------------------------------+
       |                        | trade DB = sach                |
       |                        | Postgres (RDS), ACID, rollback |
       |                        +--------------------------------+
       |                                       |
       |                                       v
       |                        +--------------------------------+
       |                        | Kafka                          |
       |                        +--------------------------------+
       |                           |          |          |
       |                       portfolio    paisa       SMS
       |
       +----- bhaav push: WebSocket + Redis pub/sub (sab GET karein to server baith jaaye)

 1   Arpan Ravi ko jaanta nahi, kaun milaye  ->  beech me ek aadmi, dono ka bhaav theek to sauda (matching engine)
 1b  book dikhti kaisi                       ->  bechne me sabse sasta upar, kharidne me sabse mehenga (best ask / bid)
 2   net gaya, app ne dobara bheja           ->  chaabi ka taala, wahi chaabi dobara = nikal (idempotency key, UNIQUE)
 3   35,000 se do order, chahiye 70,000      ->  EMI jaisa paisa hold (funds block)
 3b  dekhne aur hold ke beech ghus gaya      ->  ek hi query: available >= 35000 to ghatao, 0 row = reject
 3c  DB kaunsa                               ->  paise kate to share aaye: ACID (Postgres RDS); book RAM me, sach DB me
 3d  10 chahiye, 4 mile, 6 baaki             ->  4 abhi + 6 ka hold jaari, ya "sab ya kuch nahi" (partial fill / FOK)
 3e  3500 ka order, market band, bika nahi   ->  order khula, hold jaari, cancel pe wapas (GTC)
 3f  10 share, 2 sell order, 20 bike         ->  share bhi hold; naya nahi, wahi order badlo (modify)
 3g  order khula, 20,000 withdraw            ->  beech se nahi; cancel ya order chhota karke (sirf available se)
 4   4 thread, 10 share 20 me bike           ->  ek share ek line, ek jagah (1 thread per symbol)
 4b  hot IPO, sab ek saath burst             ->  baanto mat, counter jaisi line, engine lakhon / sec (sequencer)
 4c  ek aur raasta: Jio IPO ki bheed         ->  engine se pehle Kafka, bheed wahan ruke, peeche worker, hold jaari
 5   book RAM me, machine mar gayi           ->  RAM se pehle parchi pe likho, dekh ke dobara jamao (order log); 3-4 copy
 5b  ek aur raasta: match ki book            ->  har event likho: light gayi to wapas + kaun kya kab (event log, audit)
 5c  replay me ho chuke trade bhi wapas      ->  mota register dekho, ho chuke hatao (trade DB = sach)
 5d  matching engine hi mar gaya             ->  barabar wala replica promote, gap logs se (hot standby, failover)
 6   sauda pakka, engine sabko call kare     ->  10 ladkon ki fauj (Kafka, har service ka consumer group)
 7   portfolio DB band, paisa kata           ->  ulta nahi; parchi rakho, DB aaye to de do (Kafka retry, PENDING)
 7b  portfolio DB 2 ghante band              ->  replica zinda to padhai wahan; poora band to retry + "thodi der baad"
 8   bhaav har second, 10 lakh screen        ->  follow jaisa khud aaye (WebSocket + Redis pub/sub, poll nahi)
 9   9:15 lakhon order, line atki            ->  chhoti parchi pe dhadadhad (book RAM), baad me batch DB, 3-5 copy
 9b  bheed 10x                               ->  app pe LB + server (horizontal), engine bada (vertical)
 9c  parchi pe match, DB me abhi nahi        ->  "processing" turant, DB ke baad pakka (PENDING -> FILLED)
```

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

Stock pe chala ke (Arpan, 3-Dec):
```
FR   stock khareedo · stock becho · saare stock (bhaav) dikhein
NFR  S  pelam pel scalable (Jio IPO jaisi bheed pe bhi na gire)
     C  ek stock do logon ko na bike (atomic) · paisa do baar na kate (idempotent)
     L  bhaav / cheezein jaldi dikhein
     CAP  C > A: galat sauda se behtar thoda ruk jaana
     graph = feature, FR nahi
```

Pehle sawaal: margin / IPO / mutual fund scope me? (hamara: sirf order + sauda) · 3:30 tak order na bika to? (hamara: agle din bhi khula, hold jaari, cancel pe wapas; kadam 3e) · 10 chahiye, 4 mile? (4 abhi, 6 ka order khula; "sab ya kuch nahi" bole to wahi; kadam 3d)

```
Numbers 50 lakh order roz, market ~6 ghante -> ~250 / sec aam · 9:15 pe jhatka ~10,000 / sec, saare share me bata
        live bhaav: ~10 lakh app khule, har second naya bhaav -> poochhne ki jagah push
```

---

████████████████████████████████████████████████

## Round: Arpan ke shabd + API (dhaancha upar Ek nazar me)

**Round me Arpan (3-Dec):** User app pe aaya, onboard hua, KYC ho gayi. 10 TCS chahiye to aisa thodi ki gaya aur kharid liye: mujhe achha bhaav chahiye, bechne wale ko bhi achha bhaav, to beech me matching engine. Ek nahi, bahut log ek saath khareed rahe, isliye engine RAM me, tez. RAM crash ho to replica hai, failover hai, sach DB me. Matching engine IndMoney ke andar hi, IndMoney ke kai server (replica). India ka app hai, CDN se lena-dena nahi. DB = sach, ACID wala chahiye jisme rollback ho: Postgres (AWS RDS). 10 share 3500 ke: 3500 hold kar lo, taaki wo kahin aur kharch na kare aur paisa do baar na kate. App me glitch ho ya dobara retry ho to idempotency key, order ek hi baar, doosra server reject kare. Lakhon order roz, sab bhaav dekh rahe: har koi GET maarega to DB / server baith jaayega, isliye bhaav feed me push (Twitter jaisa); ek stock poochha to GET. Jio ka IPO aaya, bheed: beech me Kafka rakh do, bheed wahan ruke, user ko dikhate raho, peeche worker kaam karein, paisa hold karte raho; sabko ek saath stock milna hi nahi. Design chhota rakha, itna bada app nahi.

*Technical me:* beech ka aadmi = matching engine (kadam 1) · paisa hold = funds block (kadam 3) · idempotency key (kadam 2) · bhaav push = WebSocket push (kadam 8) · DB = source of truth (kadam 5c, 9c) · IPO bheed pe engine se pehle Kafka = queue se bheed rokna (ek aur raasta; kadam 9 me RAM + batch).

**▸ Maan lo order abhi primary ki RAM me aaya, replica tak pahuncha nahi, aur machine mar gayi**

**Arpan:** RAM sach nahi, sach DB hai. Order pehle DB me, wahan se RAM me rakhte; ulta nahi. Jio IPO pe dhadadhad order aayein to har baar DB pe nahi jaate, nikaal ke RAM me rakh do. RAM fail hui to koi dikkat nahi, sach DB me pehle se hai.

*Technical me:* "pehle DB, phir RAM" = order pehle durable jagah (DB / order log) pe, phir in-memory book; crash pe wahin se dobara jamao (kadam 5 ki parchi wali baat).

```
API     POST  /order           -> khareedo / becho
        GET   /stock/{id}      -> ek stock ka bhaav
        saare stock ka bhaav GET nahi, feed me push (kadam 8)
```

## 1. Arpan ka order Ravi se kaun milayega? (beech ka aadmi)

Arpan aur Ravi ek-doosre ko jaante hi nahi, aur unke jaise lakhon log: koi 3490 pe kharidna chahta, koi 3510 pe
bechna, har second hazaron naye order. To beech me ek aadmi bitha do. Kharidne wale ko behtar bhaav chahiye, bechne
wale ko bhi. Main beech me baitha hoon: Arpan ko is bhaav me chahiye, Ravi ko is bhaav me, dono ka bhaav theek hai to
dono ka sauda kar do. Khatam kahani. Na Arpan ne Ravi ko jaana na Ravi ne Arpan ko, bas beech me ek aadmi baitha tha.

**Asli naam:** beech ka aadmi = matching engine. Har share ki do list (kharidne wale, bechne wale) = order book, aur
dono ka bhaav theek = match (ek bhaav pe do log to jo pehle aaya wo pehle: price-time priority). Paisa aur hold = SQL
DB (Postgres; ek user ka paisa kaatna / hold ek transaction me = ACID). Portfolio (share dikhana) alag service ka DB,
sauda wahan Kafka se pahunchta (kadam 6-7).

**Book dikhti kaisi:** bechne wale me sabse sasta upar, kharidne wale me sabse mehenga upar; 3000 me liya to 3000 ya
upar hi bechega. **Asli naam:** best ask / best bid.

```mermaid
flowchart TB
    A["Arpan: 3500 pe kharidna"]:::card
    R["Ravi: 3500 pe bechna"]:::card
    subgraph BA["BEECH ME EK AADMI"]
        M(["Dono ka bhaav theek?<br/>to aapas me sell / buy<br/>(matching engine)"]):::pill
    end
    OK["Sauda: na Arpan ne Ravi ko<br/>jaana, na Ravi ne Arpan ko"]:::good
    A --> M
    R --> M
    M --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Net gaya, 20 share kharid liye (chaabi)

Arpan ne "Buy 10 TCS" dabaya. Order engine tak pahuncha, par jawab aate waqt net gaya. App ne socha order gaya hi
nahi, dobara bhej diya, 20 share aa gaye, chahiye the 10. To order ke saath ek chaabi lagao, jisse wo dobara ho hi na.
Order server pe aaya, saath me chaabi laaya. Main server hoon, maine us chaabi ka taala khareeda, sab taale me band
kiya aur chaabi apne paas rakh li. 5 minute baad wahi chaabi leke "10 TCS" dobara aaya. Ye to wahi hai jo mere paas
hai, iska taala to main khareed chuka, ghapla hai. Bhai tu nikal, ye chaabi is building me nahi chalegi.

**Asli naam:** chaabi = idempotency key (client_order_id), taala khareeda = pehli baar wali key DB me save
(UNIQUE(user_id, client_order_id)), wahi chaabi dobara aayi = duplicate order reject, purana order hi lautao.

```mermaid
flowchart TB
    A["Net gaya, app ne<br/>Buy 10 TCS dobara bheja"]:::bad
    subgraph CH["EK KEY LAGA DE"]
        K[("Chaabi ka taala khareed liya<br/>(client_order_id, UNIQUE)")]:::pill
    end
    OK["Pehli baar: 10 share"]:::good
    X["Wahi chaabi dobara:<br/>tu nikal is building se"]:::bad
    A --> K
    K --> OK
    K -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. 35,000 se do order (paisa hold)

Arpan ke account me 35,000. TCS ka 35,000 ka order book me pada, abhi match nahi hua. Isi beech usi 35,000 se INFY
ka 35,000 ka order bhi daal diya, dono match ho gaye, chahiye 70,000. To Arpan ko ye paise kharch hi na karne do.
Jaise EMI me hota: log bolte "bank ne mera paisa hold kar rakha, na kharch kar sakta na kahin kar sakta", salary
account pe EMI daal rakhi to wo paisa hold ho jaata hai. Same yahan: order lagte hi paisa hold, ab wo kahin aur kharch
nahi kar paayega, INFY wala order lagta hi nahi.

**Asli naam:** paisa hold = funds block (available se ghata ke blocked me, check aur kaatna ek query me), kharch na kar
paaye = doosra order reject.

**Maan lo Arpan ko 10 TCS chahiye, 35,000 hold; Ravi sirf 4 bech raha, 4 mile, 6 baaki:** Main beech me baitha hoon. Arpan bola 10 TCS chahiye, Ravi sirf 4 bech raha. Yahan design choice hai, FR dekho: kya Arpan ko 10 abhi turant chahiye? Haan to 4 bhi mat do, sauda hi nahi, aur uska hold wapas kar do. Intezaar kar sakta hai to Ravi ke 4 abhi de do, baaki 6 ka hold rehne do; jab koi aur 6 bechne aayega, main use de dunga, Arpan ko kuch karna nahi.
**Asli naam:** "4 abhi, 6 baad me" = partial fill (order PARTIALLY_FILLED, baaki 6 order book me), "10 turant warna nahi" = all-or-nothing (Fill-or-Kill, hold wapas), FR tay kare. Partial me 4 ka paisa kata (14,000), baaki 6 ka hold (21,000) jaari.

**Maan lo Arpan ne 3500 pe 10 TCS ka order daala, TCS 3600 pe hi raha, 3:30 baje market band, order bika nahi, Arpan cancel bhool gaya:** Main beech me baitha hoon. Bechne wale sab TCS 3600 maang rahe, Arpan bola mujhe 3500 ka chahiye, jab koi 3500 pe bechne aaye mujhe de dena. Theek hai, par pehle paise de ja, warna har koi aake bolega "mere liye rakh lena". Din bhar koi 3500 pe nahi aaya, koi baat nahi, paisa hold pe hi rahega, kyunki app usi liye bana hai. Wo order daal ke so gaya to bhi theek. Agle din TCS 4000 pe chala gaya, to saaf baat: lena hai to le, nahi lena to order cancel kar, paisa wapas tere paas. 3500 pe koi bechne aaya to tab de dunga.
**Asli naam:** "jab tak cancel na kare order khula, paisa hold" = GTC (Good Till Cancelled) order, cancel pe hold wapas available me.

**Maan lo Ravi ke paas 10 TCS, usne 3600 pe 10 bechne ka order daala, bika nahi, phir 3650 pe 10 ka doosra order daal diya; dono bik gaye to 20 bech diye:** Ravi ke paas 10 hi share hain to wo 20 kaise bechega, ganit (maths) hi nahi baithta. Ravi mere paas aaya, bola mere 10 TCS bech de, 3600 chahiye; maine uska order likha 3600 ke 10. Ravi dobara aaya, bola bike nahi, 3650 kar de. To main naya order nahi banaunga, usi order ka bhaav 3600 se 3650 kar dunga. App me bhi yahi: bika nahi to Edit karo, bhaav badlo, peeche DB me wahi order update. Bhaav 3600 karo ya 7000, share 10 hi rahenge.
**Asli naam:** "10 share usi order se bandhe" = share hold (holdings block, free se blocked me; doosra sell order reject), "usi order ka bhaav badlo" = modify order (naya order nahi, wahi order update).

**Maan lo order khula (35,000 hold) aur Arpan "withdraw to bank" se 20,000 nikalna chahe:** beech me se nahi, kyunki saamne vaada ho chuka. Ya order
cancel karo (poore 35,000 wapas, phir nikaalo), ya modify karke chhota karo (15,000 ka order, 20,000 free). Paisa uska hai, cancel ka raasta hamesha khula.
**Asli naam:** withdraw sirf available se (balance - blocked), warna reject; cancel = hold wapas available me; modify order = hold chhota.

**Isi pe ek aur misaal (IndMoney):** Maine IndMoney pe Adani ke share kharide; paisa hold dikha, "order processing", aur share agle din mile.
**Asli naam:** funds block + PENDING, asli app me.
**DB kaunsa: SQL ya NoSQL?** Paisa aur share ka mamla hai, consistent chahiye: paise kate to share aaye, dono saath, credit hoga to debit bhi. Isliye ACID wala DB; gire to replica.
**Asli naam:** ACID = SQL (Postgres / MySQL); book RAM me tezi ke liye, sach trade DB me.
**Isi pe ek aur misaal (Maggi ke 10 packet):** Dukaan pe 10 Maggi maangi, mere paas 4 hain. Turant 10 chahiye to "mere se mat le, kisi aur se le", hold wapas; intezaar kar sakta hai to "4 le ja, 6 aayenge to bata dunga".
**Asli naam:** partial fill vs Fill-or-Kill.

```mermaid
flowchart TB
    T["TCS order 35,000<br/>(book me pada)"]:::card
    subgraph HO["PAISA HOLD (jaise EMI me bank)"]
        W[("Arpan ka khaata:<br/>available 0, hold 35,000")]:::pill
    end
    I["INFY order 35,000:<br/>kharch hi nahi kar paaya, reject"]:::bad
    T --> W
    I --> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style HO fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. 4 thread, 10 share 20 me bik gaye (ek line, ek jagah)

9:15 baje bheed, engine tez karne ko 4 thread. Do thread ne ek saath TCS ki book dekhi, dono ko Ravi ke wahi 10 share
dikhe. Ek ne Arpan ko bech diye, doosre ne Mohan ko. Ye aisa hai: mere paas 10 share hain, maine apni ek copy bana di
aur thodi door khada kar diya. Ek ladka mere paas aaya, ek copy ke paas, dono ne 10 khareed liye, 20 bik gaye, galat
ho gaya. To copy ko apne paas kheench lo, mujhme mil ja, yahin khada ho ja. Arpan aaya, Mohan aaya: copy ko bola thodi
der ruk, pehle mujhe bechne de. Arpan ko bech diya, mere paas zero, copy ne bhi zero kar liya, ab Mohan ko mana.
Matlab sabko ek line me, ek hi jagah rakho, alag-alag mat baanto.

**Asli naam:** copy door khadi, dono ne bech diya = do thread ek book pe (race condition), ek line ek jagah = ek share
ki book ek hi thread (single-threaded per symbol). Lock nahi chahiye, aur line ka kram hi "pehle aaya pehle mila".
Cancel bhi isi line me: sauda pehle aaya to "bik chuka", cancel pehle to hold wapas.

**Aur neeche (hot IPO pe sab ek saath burst):** baanto mat, warna race; ek line, counter jaisa "10 share lo, niklo", ek thread,
engine lakhon / sec kar leta. **Asli naam:** per-symbol queue + single thread.

```mermaid
flowchart TB
    X["Copy door khadi: do thread,<br/>10 share 20 me bik gaye"]:::bad
    subgraph EL["SABKO EK LINE ME, EK JAGAH"]
        Q(["TCS ki book ek hi jagah<br/>(ek thread)"]):::pill
    end
    A["Arpan aaya: pehle bech diya,<br/>zero"]:::good
    M["Mohan aaya: mana"]:::card
    X --> Q
    Q --> A
    Q --> M
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Book RAM me thi, machine mari (permanent dabba + parchi)

Tez chalne ko TCS ki book RAM me rakhi. 10:30 baje machine mar gayi, saare order, Arpan ka adhoora 3500 wala order
bhi, RAM ke saath ud gaye. RAM me kyun rakh raha? Ye paise ki cheez hai, RAM udi to kya karoge. Sabko permanent dabbe
me rakho, kaata-jodi main DB me karunga, primary DB me. Wo dheema pade to uski 3-4 copy bana ke rakho, gira to doosri
ya teesri copy hai. Zyada bheed, zyada likhai ho to DB ko alag-alag shard kar do. Aur pehle numbers dekho: aam din
250 / sec, 9:15 pe bhi bheed saare share me bati hui, itni nahi ki ek shard ya ek thread jhel na paaye.

Aur adhoora order: bag pack kar raha, saara saamaan aaya nahi, to poora bag khaali karo aur dobara jamao. Subah ek
parchi banayi, Bangalore ja raha, 10 kapde rakhne hain, 5 ye, 3 ye, jo rakha us pe tick, to-do ki tarah. Bag khaali
kiya to bhi parchi utni ki utni hai, wo dekh ke dobara jama lo.

Isi pe ek aur raasta (RAM me daalne se pehle kahin aur likh lo): RAM fast hai isliye RAM me rakha, par RAM me daalne se pehle kahin aur bhi likh lo. RAM
udi, restart hui, to jo likha hai wo wapas RAM me aa jaayega (order log: pehle log me likho, phir RAM).

**Maan lo replay me wo order bhi aa gaye jo crash se pehle trade ban chuke the:** Arpan ke 10 share Ravi ko bik chuke,
portfolio bhi update. Phir match hue to dobara bikenge. Isliye jo trade pakka hua wo mote register (DB) me likha hai;
replay karte waqt register dekho, jo ho chuke unhe book me mat lagao, sirf khule order wapas. Parchi kaam ki tab hai jab
saath me mota register ho, aakhri sach wahi.

**Asli naam:** permanent dabba = DB (primary), 3-4 copy = replica / standby, tukde = shard (share ke hisaab se), pehle numbers =
numbers se RAM ya DB ka faisla (bahut kam traffic pe DB pe hi chal jaata; RAM + micro-second wala jhanjhat tab jab NSE
jaisi bheed ho), subah se parchi = order log (append-only, sirf jodna), parchi dekh ke bag dobara = log replay
se book wapas, replay pe mota register = trade DB (source of truth), ho chuke trade book me wapas nahi.

**Isi pe ek aur raasta (match ki book: har event likho, audit bhi):** match me ek banda har ball book me likh raha, light gayi to book se wapas kaunsi ball, kitne run
(audit trail bhi). **Maan lo engine hi mara:** engine ki replica, barabar wali promote, gap log se replay.
**Asli naam:** event log + replay, hot standby promote.

```mermaid
flowchart TB
    X["Book RAM me, machine mari:<br/>adhoora order uda"]:::bad
    subgraph PD["PERMANENT DABBA<br/>(DB)"]
        D[("Kaata-jodi DB me<br/>(primary DB)")]:::pill
        C[("3-4 copy<br/>(replica)")]:::card
    end
    L[("Subah ki parchi: to-do, utni ki<br/>utni rehti (order log)")]:::pill
    B["Parchi dekh ke bag<br/>dobara jamao<br/>(order log replay)"]:::good
    X --> D
    D --> C
    L --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Sauda hua, sabko batana (10 ladkon ki fauj)

Arpan aur Ravi ka sauda ho gaya. Khabar kai jagah jaani: dono ke portfolio, paise ka hisaab, SMS, bhaav ki screen.
Engine khud ek-ek ko call kare to SMS dheema hua to engine bhi ruka, 9:15 ki line atki. To main apne paas 10 ladke
ikatthe karunga: tu aa, tu aa, le ye information, sab pakad ke aa ja. Main khud kuch nahi karunga, bas baith ke
instruction di. Tu ye kar, tu ye kar, jab sab ho jaaye to mujhe bata dena.

**Asli naam:** 10 ladkon ki fauj = Kafka (trades topic), har ladka apna kaam = har service ka alag consumer group
(settlement, notification, audit, Price Service), main khud kuch nahi = engine sauda ek baar daal ke aage, line nahi
rukti.

```mermaid
flowchart TB
    E["Engine: main khud kuch nahi<br/>karunga, instruction de di"]:::card
    subgraph FJ["10 LADKON KI FAUJ"]
        K[("Kafka (trades)")]:::pill
    end
    P["Portfolio"]:::card
    H["Paise ka hisaab"]:::card
    S["SMS"]:::card
    B["Bhaav ki screen"]:::card
    E --> K
    K --> P
    K --> H
    K --> S
    K --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style FJ fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Paisa kata, share dikh nahi rahe (sauda ulta nahi, parchi pakdo)

Sauda pakka. Arpan ke portfolio me "10 TCS" likhna tha, us waqt portfolio wala DB band. Paisa kat chuka, share dikh
nahi rahe. Pehle kahin likh lo, hamare paas logs hain. Yahan rollback nahi kar sakte, matching engine ka poora system
hi ye hai ki tumhara match ho gaya. Ab kahein "match nahi hua tha" to wo case kar dega, baat consumer court jaayegi.
To use bata do: abhi service thodi dheeli hai, ghabrao nahi, mail pe ya app me dikha denge jab ho jaayega. Parchi
apne paas rakh lo. 10-15 minute baad DB wapas aaya: le ye meri parchi, ye kaam karna hai, jaldi kar, mere grahak
intezaar kar rahe.

**Asli naam:** rollback nahi = sauda ulta nahi hota, thodi der baad dikha denge = settlement PENDING, parchi apne paas
= message Kafka me pada, DB aate hi retry. Sauda id (trade_id) se pehchana, to dobara chale tab bhi paisa do baar nahi
katta.

**Maan lo portfolio DB 2 ghante band:** read replica zinda to padhna wahan, data dikhta rahe; poora band to retry +
"thodi der baad". **Asli naam:** read replica fallback, retry + PENDING.

```mermaid
flowchart TB
    X["Paisa kata, portfolio DB band"]:::bad
    N["Rollback nahi: match ho gaya,<br/>warna consumer court"]:::bad
    subgraph PA["PARCHI APNE PAAS<br/>(Kafka)"]
        K[("Ye kaam karna hai<br/>(Kafka me message)")]:::pill
    end
    U["Grahak: thodi der baad<br/>dikha denge (PENDING)"]:::card
    D["DB aaya: le meri parchi,<br/>jaldi kar<br/>(retry)"]:::good
    X --> K
    X -.-> N
    K --> U
    K --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. TCS ka bhaav 10 lakh screen pe (chat wala khula taar)

TCS ka bhaav har second badal raha (3500, 3501, 3499), 10 lakh logon ki screen pe live chahiye. Har app har second
poochhe to 10 lakh request har second. Iska design chat me kar chuke, dobara bolne ka fayda nahi, ho gaya: chat wala hi, app ka taar khula
rakho aur bhaav khud bhejo.

**Asli naam:** chat wala hi: khula taar = WebSocket (push), bhaav sab machine tak = Redis pub/sub (channel "TCS"), Price Service = trades
se har share ka ek bhaav / sec. Bhaav kho bhi jaaye to agle second naya, isliye yahan Kafka nahi.

**Kahani:** Salman ka tweet dekhne nahi jaate, follow kiya to khud aata; bhaav bhi WebSocket se khud push.
**Asli naam:** push / pub-sub.

```mermaid
flowchart TB
    P["TCS ka bhaav har second"]:::card
    subgraph CW["CHAT WALA HI (upar kar chuke)"]
        R(["Redis pub/sub"]):::pill
        W(["Khula taar<br/>(WebSocket)"]):::pill
    end
    U["10 lakh app"]:::good
    P --> R
    R --> W
    W --> U
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. 9:15 ki bheed, book DB me, line atki (chhoti parchi + baad me mota register)

Maan lo NSE jaisi bheed hai (Numbers wale ~10,000 / sec nahi, jis pe kadam 5 me DB chuna tha). Subah 9:15 market khula, TCS pe ek second me lakhon order. Har order pe dono kaam: book me sabse achha bhaav dekhna
(padhna), aur naya order jodna ya match ke baad book badalna (likhna). Book DB me hai, har baar kuch millisecond, to
line badhti gayi aur 9:15:01 ka order 9:16 pe match hua. Itna bhaar mote register pe mat daalo, wo thak jaayega. Apne
paas ek chhoti parchi rakho aur dhadadhad usi pe likho: ye aaya, iska match hua, ye hat gaya. Sab ho jaaye to baad me
ek saath mote register pe likh do. Parchi kho gayi to? Uski 3-4-5 copy bana ke rakho, ek gayi to doosri se mil jaayegi.

**Maan lo Ravi ka sauda parchi pe match ho gaya, par DB me abhi gaya nahi:** sach mota register hi hai, parchi sirf
tezi ke liye. Ravi ke liye alag se mote register pe daudne ka fayda nahi. Parchi pe tabhi likho jab sach me maal hai,
koi bechne wala hai. Ravi ko turant "processing" dikha do, aur jab mote register me likh diya, tab app me pakka "sauda
ho gaya".

**Asli naam:** chhoti parchi = order book RAM me (in-memory, micro-second), baad me ek saath = DB me batch write, 3-4-5
copy = standby / replica + order log (append-only, gire to replay). Kam bheed ho to section 5 jaisa DB pe chal jaata;
NSE jaisi bheed pe RAM. Sach = DB (source of truth), "processing" = ACCEPTED / PENDING turant, DB commit ke baad FILLED.

**Maan lo bheed 10x:** LB + zyada server, Kafka scale; engine ko bada karo (vertical), ek share ki line baant nahi sakte.
**Asli naam:** horizontal app, vertical engine.

```mermaid
flowchart TB
    O["9:15: ek second me lakhon order"]:::card
    subgraph CP["CHHOTI PARCHI (dhadadhad likho)"]
        P[("Order book RAM me")]:::pill
    end
    C[("Parchi ki 3-4-5 copy<br/>(standby + order log)")]:::card
    D[("Mota register: sach<br/>(DB, baad me ek saath)")]:::card
    R["Ravi: pehle processing,<br/>DB ke baad pakka"]:::good
    O --> P
    P --> C
    P -- "baad me ek saath" --> D
    D --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["Arpan / Ravi"]):::pill --> LB["LB"]:::card --> O["Order server"]:::card
    O --> H["Paisa / share hold<br/>(funds block)"]:::card
    H --> ME["Matching engine<br/>har share ki ek book, ek thread"]:::pill
    ME --> LOG[("Book RAM me +<br/>har order log me")]:::card
    ME --> TD[("Trade DB (sach)")]:::card
    TD --> K["Kafka"]:::card
    K --> P(["Portfolio · paisa · SMS ·<br/>bhaav screen (WebSocket + pub/sub)"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [STOCK_HAND_NOTES.md](STOCK_HAND_NOTES.md)

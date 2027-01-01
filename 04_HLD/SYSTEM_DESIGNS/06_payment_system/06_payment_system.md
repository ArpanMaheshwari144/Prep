# Payment system: dukaan pe pay ki kahani

Arpan dukaan pe khade ho ke app se 500 pay karta hai. Uska paisa HDFC me, dukaan wale ka ICICI me, aur hamara app na
HDFC ka, na ICICI ka. Kaam: paisa do baar na kate (poori koshish, kata to wapas), beech me gayab na dikhe, aur kuch bhi gire to hisaab mile. (Wallet
ke andar ka hisaab, ek transaction aur ledger, banking wali kahani se aaya.)

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**11 kadam asal me 3 baatein (bolte waqt yahi teen):**
```
1  user ka paisa PSP se aaye      kadam 1, 2, 3, 3b, 4-4e, 5, 6, 6b, 6c
   pehle DB me likho (INITIATED + outbox) -> PSP ko bhejo (payment id = key) -> webhook / chhotu poochhe
   -> PSP chup 3-4 baar to doosra PSP -> kata to DB me likh ke refund.
2  wallet se dukaan ke bank me     kadam 7, 8, 9
   beech me hold (paisa gayab na dikhe) -> fail to saga (sab ulta) -> 2PC nahi (dheema dost rokta).
3  bheed                           kadam 10, 11
   register ke tukde (shard) -> do tukdon ke beech bhi saga.
```

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +------------------+     +-----------------------------+     +-------------------------------+
   | User (Arpan)     | --> | App server (kai)            | --> | DB: SQL                       |
   | Pay dabaya       |     | idempotency key: request    |     | payment: INITIATED / PENDING /|
   +------------------+     | pehle aa chuki to dobara    |     |   SUCCESS / FAILED + time     |
                            | nahi                        |     | outbox: "PSP ko bhejna hai"   |
                            +-----------------------------+     |   (dono ek transaction me)    |
                                                                | ledger (audit)                |
                                                                +-------------------------------+
                                       |                                |
                                       v balance dekhna (reads bahut)   v chhotu outbox padh ke bhejta
                            +-----------------------------+     +---------------------------------------------+
                            | Redis: balance (beech me)   |     | PSP (Razorpay)                              |
                            | badla to pehle invalidate,  |     | webhook bheje, ya chhotu status poochhe     |
                            | phir DB se dobara bharo     |     | 3-4 baar chup = dead mark, agla PSP-2 pe    |
                            +-----------------------------+     +---------------------------------------------+
   do bank = saga (kuch fail to peeche-peeche sab ulta)
saath me:
  · parchi INITIATED pehle apne register me
  · PSP-1 (band / chup to PSP-2) --> HDFC
  · pakka jawab: PSP webhook + status job jo poochhta rahe
  · wallet DB (tukdon me, shard)
  · ledger me hold
  · saga se ulta karo, 2PC nahi
  · "pehle invalidate phir bharo" = cache-aside
  · Redis balance (banking jaisa, Arpan 28-Nov): bahut log sirf balance dekhte, har baar DB nahi; balance badla to pehle
    Redis invalidate, phir DB se dobara bharo. Paisa kaatna-jodna hamesha DB me.

 1   HDFC hamari sunta hi nahi             ->  beech ka bada, uski API (PSP: Razorpay / Juspay)
 1b  DB kaunsa                             ->  paisa = ACID, SQL (Postgres); scale: replica + index pehle, shard aakhir
 2   PSP 30 sec chup, FAILED ya SUCCESS?   ->  apne paas parchi INITIATED, pakka jawab pe hi SUCCESS / FAILED
 3   PSP ka jawab abhi tak nahi aaya       ->  PSP ka event (webhook) + beech me banda poochhta rahe (status job)
 3b  pakka jawab kitne raaste              ->  webhook + status poll + raat ko PSP ki file milao (reconciliation)
 4   INITIATED likha, bhejte server gira   ->  pehle register, phir bhejo; dobara to payment id (idempotency)
 4b  ek aur raasta: likhne se pehle gira   ->  INITIATED + "PSP ko bhejna hai" ek transaction (outbox + relay)
 4c  server kabhi bhi gir sakta            ->  har kadam pe likho: INITIATED -> PENDING -> SUCCESS / FAILED
 4d  net atka, Pay do baar dabaya          ->  phone ki key, server reject (client idempotency key)
 4e  ek key ki do request ek saath         ->  key pe unique constraint, ek hi jeete (atomic check then act)
 5   PSP-1 poora band                      ->  PSP-2 pe bhejo (fallback PSP); PSP-1 pe atke wahin PENDING
 5b  har "fail" pe dobara bheja, 4 message ->  balance kam: khatam; bank band: baad me; PSP band: tabhi PSP-2
 6   PSP-1 chup, mara ya dheema pata nahi  ->  "process ho raha"; down pakka pata ho tabhi PSP-2 (circuit OPEN)
 6b  PSP-2 pe bheja to do baar katega?     ->  30-55 sec phir FAILED + PSP-2; PSP-1 pe bhi kata to wo lautaye
 6c  ek aur raasta: PSP 3-4 baar chup      ->  dead mark (circuit breaker), "3-5 din me wapas"; sale pe 3-4 PSP
 7   wallet se kata, ICICI ne FAILED bola  ->  sab ulta, ledger me ulti line (saga); ek bank hota to ek transaction
 8   2 minute 500 na yahan na wahan        ->  ledger me likho, paise yahan hain (hold); FAILED pe wapas wallet
 9   "sab taiyaar ho?" poochh ke kaato     ->  slow dost se mera paper chhoota (2PC nahi, saga + hold)
 10  Diwali 3,000 / sec, ek register       ->  register ke tukde, har tukda apna likhe (shard)
 10b Diwali pe sab pe pel                  ->  LB + server badhao, padhai read replica pe
 11  wallet tukda 1 me, dukaan tukda 3 me  ->  ladka diary le ke jaaye (saga do shard ke beech)
 12  balance Redis me, Redis gira          ->  sach DB; bheed pe parchi me likho, baad me jodo (Kafka + batch)
```

Arpan: PSP ka FR / NFR se kuch lena-dena nahi, PSP alag cheez hai (HDFC hamara PSP nahi). FR me ek cheez poochh sakte: sab ek bank me rakhein ya do bank me. Ek hi bank me sab ho to wahan transaction, do bank me ho to saga. Hamara design do bank wala, isliye saga likha.
Arpan (do baar katna): Do baar katta hai bhai. PSP / Razorpay ke chakkar me: wahan se jawab na aaye, doosre PSP pe bhej diya, paise kat gaye; ye hum rok nahi sakte. Kabhi user ka net, kabhi Razorpay ka, kabhi bank ka. Isliye "do baar nahi katega" bolna zyada ho jaayega.
Technical me: ek jagah = ek DB transaction (ACID), alag jagah = saga (har kadam ka ulta kadam), 2PC nahi (kadam 9). Double debit = idempotency se kam, par zero ka vaada nahi; reconciliation + auto refund.

## FR / NFR / Numbers / API (interview me pehle 2 minute)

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

Payment pe chala ke:
```
FR   kisi ko bhi pay (dukaan, dost, wallet, bank) · wallet top-up · fail hua to paisa wapas
NFR  S  Diwali pe ~3,000 / sec, ek register nahi jhelega
     C  balance hamesha sahi, galat hisaab nahi · do baar na kate, poori koshish (idempotency); kat gaya to apne aap wapas
     CAP  C > A: galat hisaab se behtar thoda dheema ya kuch der band
     L  user gola zyada der na dekhe: PSP chup to fail dikhao, kata to wapas
     D  har paisa trace ho, kabhi gayab na dikhe
```

Pehle sawaal: dono khaate ek jagah ya alag? (ek = seedha transaction, alag = saga; hamara alag, kadam 7, 9, 11) · PSP (Razorpay jaisa) ka timeout kitna? · credit card scope se bahar

```
Numbers ~1 crore user (50 lakh DAU), aam din kuch sau payment / sec, Diwali pe ~3,000 / sec
        -> aam din bheed badi dikkat nahi, sahi hona badi dikkat · Diwali ka 3,000 / sec ek register nahi jhelega (kadam 10)
        likhai karodon me nahi
DB      SQL: consistency chahiye, likhai bahut nahi, rollback chahiye; do bank = saga
```

**Scope (Arpan, round):** Payment almost banking jaisa, bas yahan alag-alag bank ho sakte.

```
API     POST pay          -> kisko, kitna, idempotency key   -> INITIATED, phir SUCCESS / FAILED
        GET  balance      -> khaata                          -> abhi ka balance (Redis, na mile to DB)
```

---

## 1. HDFC hamari sunta hi nahi (beech ki centralized authority)

Arpan ne "pay 500" dabaya, app ko HDFC khaate se 500 nikalne hain. Par app HDFC ka hissa nahi, HDFC hamari sunta hi
nahi. Har bank se khud judne jaayein to alag manzoori, saalon lag jaayenge. To ek aisa system ho, aisi API jo ye kaam
khud kare. Har bank ke liye alag-alag nahi, sirf ek centralized tareeka, koi centralized authority jo ye kaam khud
kare. Hum bas uski cheez use karein.

**Asli naam:** centralized authority = PSP (Razorpay, Juspay), uski cheez use karna = PSP ki API.
Hamara paise ka hisaab = SQL DB (Postgres; dono taraf ek saath badle = ACID).

**DB kaunsa:** jhukaav consistency pe; SQL ACID deta, yahan NoSQL ki maang nahi (data consistency maangta hai) -> MySQL / Postgres. Scale pehle replica
+ index, shard baad me. **Asli naam:** ACID = SQL, scale ka order.
**Arpan (round):** DB SQL hoga: consistency chahiye, likhai bahut zyada nahi hai, aur rollback chahiye. Aisa nahi ki NoSQL rollback nahi kar sakta, par is data ki maang yahi hai.

```mermaid
flowchart TB
    A["Arpan: pay 500"]:::card
    X["HDFC hamari sunta hi nahi,<br/>har bank se judna = saalon"]:::bad
    subgraph CA["CENTRALIZED AUTHORITY JO KAAM KHUD KARE"]
        P(["Bas uski cheez use karo<br/>(PSP ki API)"]):::pill
    end
    H["HDFC / ICICI / har bank"]:::good
    A -.-> X
    A --> P
    P --> H
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. PSP 30 second se chup (apni parchi)

App ne PSP ko bola "500 kaato", aur PSP 30 second se chup. FAILED dikhaya to Arpan dobara pay karega aur 1,000 kat
sakte. SUCCESS dikhaya to ho sakta paisa kata hi na ho, aur dukaan wala bina paise saamaan de de. To apne paas ek
parchi rakho, jisse dekh sakein PSP pe kya ho raha. Pay dabaya, to parchi pe likh diya: INITIATED ho gaya. Phir
parchi pe likhte raho kya-kya hua: PSP ne ye kara, ab ye kara. Fail hua to FAIL mark, pass hua to PASS mark.

**Asli naam:** parchi = payment table me status, INITIATED / PENDING jab tak pata nahi, pakka jawab aane pe hi SUCCESS
/ FAILED (PSP bahut der chup rahe to kya, wo kadam 6b).

```mermaid
flowchart TB
    A["Pay dabaya"]:::card
    subgraph AP["APNE PAAS EK PARCHI<br/>(payment table me status)"]
        D[("INITIATED ho gaya,<br/>PSP ne ye kara, ab ye")]:::pill
    end
    P["PSP: 30 second chup"]:::bad
    R["Pakka jawab aaya tabhi:<br/>PASS ya FAIL mark"]:::good
    A --> D
    A --> P
    P -. "jawab" .-> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. PSP ka pakka jawab kaise pata chale? (beech ka banda)

Parchi pe jawab ka intezaar hai. PSP ka jawab aaye hi na, to payment hamesha atka rahega. To beech me ek aisa banda bitha do jo humein batata rahe: PSP pe hua ya nahi hua. Wo permanent dono se baat
karta rahe, PSP se bhi aur hamari parchi se bhi: haan bhai hua, nahi hua.

**Asli naam:** PSP khud batata = webhook, beech ka banda = poochne wala job (har minute purane
INITIATED / PENDING uthata, PSP se status poochhta), dono se baat = PSP aur hamare DB ka milaan (raat ko poora
reconciliation, cron job).

```mermaid
flowchart TB
    D[("Parchi: jawab ka intezaar<br/>(PENDING)")]:::card
    P["PSP<br/>(jawab abhi tak nahi aaya)"]:::bad
    subgraph BB["BEECH ME EK BANDA<br/>(poochne wala job)"]
        J(["Hua ya nahi hua, bata do:<br/>dono se permanent baat<br/>(poochne wala job)"]):::pill
    end
    J --> D
    J --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Server INITIATED likh ke gira (pehle register, phir bhejo)

Server parchi pe INITIATED likh chuka tha, aur PSP ko call bhejte waqt hi gir gaya. Restart pe yaad nahi ki call PSP
tak pahunchi ya nahi. Isliye beech me ek register rakho, usme pehle likh lo "initiate hua", phir bhejo. Server gira to
aake dekhega: haan yaar, ye cheez likhi hui hai, chalo PSP se dobara poochte hain, "bata PSP, iska kya hua". Aur agar
dobara bhejna pade to idempotency key laga denge, us key se pata pad jaayega ki do baar hua. Key process ho chuki to
do baar nahi hoga.

**Asli naam:** pehle register me likho, phir bhejo = PSP call se pehle INITIATED commit, aake dekhega = restart pe job
INITIATED utha ke PSP se status poochhe, idempotency key = payment id hi PSP ki idempotency key.

*Asli company:* Airbnb (Orpheus) har payment call 3 hisse me karta: pehle DB me request likho, phir PSP call (DB ko chhue bina), phir jawab + "retry ho sakta ya nahi" likho; 5xx pe retry, galat input pe nahi. Key sirf master DB se padhte, replica peeche ho to retry dobara kaat deta (2019). Padh: https://medium.com/airbnb-engineering/avoiding-double-payments-in-a-distributed-payments-system-2981f6b070bb

**Ek aur raasta (round):** parchi aur DB dono hamare system me: main table me INITIATED aur outbox table me "PSP ko bhejna hai", ek hi transaction me. Server gira to naya server outbox dekh ke bhejega; dobara gaya to PSP ki idempotency key (payment id) do baar nahi kaatne degi.
**Asli naam:** transactional outbox + outbox poller.
**Aur neeche (har kadam pe likho):** pehle DB me INITIATED (+ outbox, ek transaction), PSP ko bheja to PENDING, webhook aaya to SUCCESS / FAILED. Server kisi bhi beech gire, naya server likha hua padh ke wahi se aage.
**Asli naam:** har state DB me commit karke aage, restart pe job INITIATED / PENDING uthaye.

**Maan lo net atka, Arpan ne "Pay" do baar daba diya:** wahi idempotency key, bas ek kadam pehle. Phone "Pay" dabate hi
ek key banaye, dono request me wahi key jaaye. Server pehle key dekhe: pehle aa chuki hai to server khud
reject kar dega. Wahi Chat ka `clientMsgId`, wahi Banking ki key.
**Asli naam:** phone ki key = client idempotency key (app -> server), payment id = server -> PSP ki key. Do teer, dono pe key.

*Asli company:* Stripe me client har charge ke saath Idempotency-Key bhejta, retry pe wahi key; server pehle kar chuka ho to wahi purana result lauta deta, paisa ek hi baar katta. Retry 2^n backoff + jitter ke saath, taaki gire server pe sab ek saath na toot padein (2017). Padh: https://stripe.com/blog/idempotency

*Asli company:* Shopify me key utni der tak unique jitni der retry ho sakta (aam taur pe 24 ghante). Random UUID ki jagah ULID: shuru me time hota, to nayi key index ke aakhir me judti; ek system me INSERT 50% tez (2022). Padh: https://shopify.engineering/building-resilient-payment-systems

**Maan lo ek key ki do request ek saath:** key client banaye; DB atomic constraint, check then act, ek key ek hi baar process.

**Maan lo ek wallet se do ALAG payment ek saath (balance 600, Netflix 500 + UPI 500, alag key):** key alag hai to unique constraint nahi rokega. Arpan (banking kadam 3, wahi dikkat): "dekhna aur kaatna ek hi order me; jisne pehle 600 dekha wo pehle kaat de, ab 100 bache, doosre ko 600 dikhne nahi chahiye." = ek query me check + kaato (`balance - 500 WHERE balance >= 500`), row lock.
**Asli naam:** unique constraint on idempotency key.

```mermaid
flowchart TB
    S["Server"]:::card
    subgraph BR["BEECH ME EK REGISTER<br/>(DB)"]
        D[("Pehle likho: initiate hua<br/>(INITIATED commit)")]:::pill
    end
    P["Phir PSP ko bhejo<br/>+ idempotency key (payment id)"]:::card
    G["Server gira: aake dekha, likha hai,<br/>PSP se dobara poochho"]:::good
    S -- "1. pehle likho" --> D
    S -- "2. phir bhejo" --> P
    G --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. PSP-1 poora band (fallback tareeka)

Aaj PSP-1 poora band, uski har call fail. Dukaan pe log pay kar rahe aur sabka payment ruk raha. Agar PSP-1 band hai,
to unka payment PSP-2 pe bhej do, hamare paas fallback tareeka hai, logon ko intezaar kyun karwana. Aur maan lo PSP-1
band hai lekin kuch log apna status jaanna chah rahe, to unhe thodi der rok do: bhai abhi thoda down hai, aate-jaate
hum tumhe bata denge.

**Asli naam:** PSP-2 = fallback PSP (naye payment), status wale ko thodi der rokna = PSP-1 pe atke payment wahin
PENDING, PSP-2 pe dobara nahi (warna do baar kata); thodi der kitni = kadam 6b dekho.

```mermaid
flowchart TB
    S["Dukaan pe log pay kar rahe"]:::card
    P1["PSP-1 poora band"]:::bad
    subgraph FB["FALLBACK TAREEKA"]
        P2(["Naya payment PSP-2 pe bhej do"]):::pill
    end
    W["PSP-1 pe atke: thodi der ruko,<br/>aate-jaate bata denge (PENDING)"]:::card
    S -.-> P1
    S --> P2
    P1 -.-> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style FB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Maan lo PSP-1 theek hai aur saaf jawab de raha, par hamara code har "fail" pe dobara bhejta hai. Priya ke paas 200, bill 500: chaar baar bheja, chaar message "payment failed":**

**Arpan:** PSP-1 ne jawab de diya ki balance kam hai, to khatam, PSP-2 pe bhejna hi kyun. Bank ka server busy hai to bhi PSP-1, PSP-2 ka matlab nahi, dono usi bank pe jaayenge; bol do "bank busy hai, baad me try karna". PSP khud fail ho tab PSP-2 pe bhejo, wo jawab dega aur paisa kat jaayega. Har baar sirf "fail" nahi dikhana.

**Asli naam:** balance kam / galat PIN = business decline (retry nahi) · bank band = technical decline (baad me) · PSP band = failover PSP-2 pe. PSP ka error code dekho, sirf "failed" nahi.

*Asli company:* Razorpay UPI fail ko inhi do hisson me baant-ta hai, aur bank ke error code ko saaf wajah me badal ke dukaan ko deta hai (2024). Padh: https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/

## 6. Ravi ka top-up, PSP-1 chup, mara ya dheema pata nahi (chhotu ko waqt do)

Ravi ne wallet me 500 top-up kiya, aur PSP-1 30 second se chup. Pata nahi PSP-1 mara hai ya bas dheema, aur Ravi ke
bank se paisa kata ya nahi. Doosra PSP khada hai. Ye aisa hai: chhotu ko 500 de ke bheja, wo laut ke nahi aaya. Ho
sakta hai bhaag gaya, ho sakta hai line me khada ho aur dukaan pe paise de bhi diye hon. Agar pehle se pata hai ki
PSP-1 down hai, to payment wahan jaane hi mat do, seedha PSP-2. Par agar pata nahi aur paise shayad kat chuke hain, to
PSP-2 ko bheja to wo bhi kaat lega. Isliye Ravi ko bolo "tumhara payment process ho raha hai", aur PSP-1 ko saaf bol
do: chhotu, tere paas itna waqt hai, ya haan bol ya naa. Haan aaya to kaam ho gaya; naa aaya to payment FAILED (paisa kata hi nahi); kata tha aur haan der se aaya to Ravi ke paise wapas.
Koi perfect raasta nahi hai, par Ravi ko bekaar me ghanton atka ke nahi rakhna.

**Asli naam:** pehle se pata down hai = circuit breaker OPEN, tab hi fallback PSP-2. Pata nahi kata ya nahi = unknown
state, PENDING (PSP-2 pe nahi, warna do baar katega). Itna waqt, haan ya naa = timeout + status job PSP-1 se poochhe. Par Ravi ko ghanton nahi rokte: 30-55 sec ke baad neeche wala "Maan lo PSP-1 chup" jawab (chain me 6b) (FAILED dikhao + PSP-2, kata nikla to REFUND_PENDING).
Naa to paise wapas = refund (naa aaya to FAILED; baad me kata nikla to refund).

**Maan lo PSP-1 chup hai, Ravi ko ghanton nahi rok sakte, aur PSP-2 pe bhejne se darr hai ki do baar na kat jaaye
(BookMyShow 6c wala hi jawab)**

PSP-1 kitni der lega, wo hamare haath me nahi. Zyada der Ravi ko nahi
rok sakte. To 30 se 55 second rukte hain, phir Ravi ko saaf bolo: "payment abhi ho nahi pa raha, paisa kata hoga to
apne aap wapas aa jaayega, dobara karo". Dobara wala PSP-2 pe. Pehla DB me FAILED, peeche PSP-1 se poochte raho aur
uska event bhi aayega. Baad me pata chala PSP-1 pe bhi kata tha, to PSP-1 ko bolo "is user ka paisa lautao"; bank se
poochhne ka haq PSP-1 ka hai, hamara nahi. Do baar kata bhi to ek wapas.

Diwali jaisi sale pe 3-4 company line me.

**Asli naam:** 30-55 sec = hamara client timeout, pehla DB me FAILED = us koshish ka attempt FAILED (payment ka sach
event / poll se), dobara PSP-2 pe = PSP failover, poochte + event =
status poll + webhook, kata nikla to lautao = REFUND_PENDING + raat ki refund job (BMS 6e) + refund API (Razorpay ko bolo lautao), REFUNDED sirf pakke jawab pe,
3-4 company = backup PSP.

**Ek aur raasta (round):** 3-4 baar poochha, PSP-1 chup, to use dead mark, agli request PSP-2 pe. User ko gola zyada der nahi ghumate: fail dikhao, "kata hoga to 3-5 din me wapas". Baad me PSP-1 bola kata tha, to DB me "do baar kata" likh ke Razorpay ko bolo pehla lautao.
**Asli naam:** circuit breaker OPEN + fallback PSP, REFUND_PENDING + refund API, reconciliation.
**Peeche kab tak (Arpan 11-Dec, Razorpay docs se jaancha):** user ko 60 sec pe jawab de do. Peeche chhotu / webhook bhi hamesha nahi baithta: bank 10 minute tak chup rahe to Razorpay khud payment ko Failed (timeout) bol deta, to final jawab ~10 min me aata hi hai. Uske baad bhi "kata" aaya (late authorisation) to refund. Webhook ko 5 sec me 2xx, kaam peeche; maal sirf payment.captured / order.paid pe. Bank / NPCI ke andar kya hua = Razorpay ka kaam, hamein uska jawab chahiye.

```mermaid
flowchart TB
    R["Ravi ka top-up 500"]:::card
    CB{"PSP-1 pehle se down?"}:::card
    P2["Seedha PSP-2"]:::good
    subgraph CH["CHHOTU KO WAQT DO"]
        PD(["Ravi: process ho raha hai<br/>(PENDING, 30-55 sec tak;<br/>phir neeche wala Maan lo)"]):::pill
        J(["Chhotu: itna waqt, haan ya naa<br/>(timeout + status job)"]):::pill
    end
    OK["Haan: kaam ho gaya"]:::good
    NA["Naa: paisa kata hi nahi, bas FAILED<br/>(kata tha aur haan der se aaya = refund)"]:::bad
    R --> CB
    CB -- "haan, pata hai" --> P2
    CB -- "pata nahi" --> PD
    PD --> J
    J --> OK
    J --> NA
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Dukaan ka paisa ICICI me, wahan FAILED (sab ulta)

Arpan ke 500 hamare wallet me dukaan ke khaate me aa gaye. Ab dukaan wala ye 500 apne ICICI bank me nikalna
chahta hai. ICICI hamara DB nahi, to ek transaction me nahi hoga. Wallet se
kaat liye, aur ICICI me jodte waqt PSP bola "FAILED". To ulta kar do, sab ulta kar do, sab wapas paise bhej do. Maan
le main HDFC bank hoon, bagal wale bank ko bhejne gaya, usne mana kar diya: "nahi bhai, bank band ho gaya, kal aana,
abhi server bekaar hai". Fail ho gaya, baatcheet khatam. To main apne register me sab kaat dunga: maine yahan se paise
liye the, ise wapas kar raha hoon, aur sab wapas paise bhej dunga.

**Asli naam:** sab ulta = saga (fail pe ulta kadam), register me sab kaat diya = ledger me ulti line (mitana nahi, nayi line), wapas paise =
500 wapas dukaan ke wallet me.

Aur neeche (wallet se 2000 Ravi ke ICICI me, ICICI ne FAILED bola): Wallet (hamara DB) aur ICICI alag-alag,
to ek transaction nahi ban sakta: saga, payment nahi hua to peeche jaate-jaate sab rollback. Agar dono ek hi jagah
hote (jaise dono HDFC me), tab ek transaction, fail hua to apne aap rollback.
**Asli naam:** ek DB ke andar = ek transaction / ACID rollback, alag DB = saga (compensation).

```mermaid
flowchart TB
    W[("Dukaan ka wallet: -500")]:::card
    I["ICICI pe PSP: FAILED<br/>(bank band, kal aana)"]:::bad
    subgraph SU["SAB ULTA KAR DO"]
        L[("Register me kaat diya:<br/>yahan se liye the, wapas kar raha<br/>(ledger ulti line)")]:::pill
    end
    B["500 wapas dukaan ke wallet me"]:::good
    W --> I
    I --> L
    L --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SU fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. 2 minute tak 500 kahin nahi (pehle likh lo)

Wallet se 500 kaate, PSP ka jawab aane me 2 minute lage. Us 2 minute me 500 na dukaan ke wallet me, na ICICI me.
Hisaab wala kahega 500 gayab. To sabse pehle kahin likh lo: "wallet se 500 kate". Apne ek log ya ledger me likh lo,
to wo gayab nahi honge. Koi kuch kahe to bata denge: haan bhai, tere paise abhi yahan hain.

**Asli naam:** ledger me likh lo = ledger entry, tere paise abhi yahan = hold (beech ka khaata): SUCCESS pe hold se
nikle, FAILED pe wapas wallet. Har waqt poore hisaab ka jod barabar.

```mermaid
flowchart TB
    W[("Wallet se 500 kate")]:::card
    subgraph LK["SABSE PEHLE KAHIN LIKH LO"]
        H[("Ledger: tere paise abhi yahan hain<br/>(hold, beech ka khaata)")]:::pill
    end
    I["SUCCESS: ICICI"]:::good
    B["FAILED: wapas wallet"]:::card
    W --> H
    H -- "2 minute baad SUCCESS" --> I
    H -- "FAILED" --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Saga ka jhanjhat kyun, sabse poochh lo "taiyaar ho?" (dheema dost)

Kisi ne kaha: saga ka jhanjhat kyun? Sabse pehle wallet, PSP, ICICI sabse poochh lo "taiyaar ho?", sab haan bolein tab
ek saath kaat do aur jod do. Aisa kar sakte hain, lekin maan le ICICI ki service dheemi pad gayi. Mere paas paanch
bande hain, main poochh raha "sab taiyaar ho?". Teesra banda thoda slow hai, chaar taiyaar hain, par ek ki wajah se
sab khade. Ye wahi baat hai: main ek dost ko cheating karwa raha, par wo likhne me bahut slow hai, to uski wajah se
mera bhi paper chhoot jaayega.

**Asli naam:** "sab taiyaar ho?" = 2PC (prepare round), ek slow ki wajah se sab khade = 2PC me ek dheema to sab ruke,
isliye 2PC nahi, saga + hold.

```mermaid
flowchart TB
    C["Sabse poochho: taiyaar ho?<br/>(2PC)"]:::card
    subgraph PB["PAANCH BANDE"]
        A["Wallet: taiyaar"]:::good
        B["PSP: taiyaar"]:::good
        I["ICICI: slow"]:::bad
    end
    X["Ek slow ki wajah se sab khade:<br/>dost ki wajah se mera paper chhoota"]:::bad
    C --> A
    C --> B
    C --> I
    I --> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 10. Diwali pe 3,000 / sec, ek register nahi jhel raha (chhote tukde)

Diwali pe har second 3,000 payment, saare wallet ek hi register (DB) me, register itni likhai nahi jhel pa raha. To
us register ko kaat do, chhote-chhote tukde kar do: le bhai, tu yahan likh, tu ye likh, tu ye likh. Kaam baant diya,
dikkat khatam. Ab aaram se sab apna-apna likh rahe.

**Asli naam:** register ke chhote tukde = shard (account id se, ek insaan ka saara kaam ek tukde pe), tu ye likh = har
shard ka apna likhne wala, likhai bant gayi.

**Maan lo Diwali pe sab pe pel:** LB + read replica + server badhao. **Asli naam:** app scale + read replica.

```mermaid
flowchart TB
    X["Diwali: 3,000 payment / sec,<br/>ek register nahi jhel raha<br/>(DB)"]:::bad
    subgraph KD["REGISTER KAAT DO, CHHOTE TUKDE<br/>(shard)"]
        T1[("Tu yahan likh<br/>(tukda 1)")]:::pill
        T2[("Tu ye likh<br/>(tukda 2)")]:::pill
        T3[("Tu ye likh<br/>(tukda 3)")]:::pill
    end
    X --> T1
    X --> T2
    X --> T3
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. Arpan tukda 1 me, dukaan tukda 3 me (office ka ladka + diary)

Arpan ka wallet tukda 1 me, dukaan ka tukda 3 me. Ek se kaatna, doosre me jodna, do alag register, ek transaction me
nahi hoga. To apne office se ek ladka pakdunga: ye 500 mera hai, us tukde me jaana hai, use de ke aa ja, aur jo hua
mujhe aake bata. Saath me ek diary rakh, usme likh "ye 500 Arpan ne diye, is tukde me dene hain". Beech me koi dikkat
aaye to diary me likhta jaaye kya-kya hua. Hisaab poora hua to theek, nahi to wapas aake mere paise de dega.

**Asli naam:** ladka 500 le ke us tukde me = saga do shard ke beech, diary = saga ka har kadam likha (beech ka khaata,
hold), wapas aake paise = fail pe ulta kadam.

```mermaid
flowchart TB
    T1[("Tukda 1: Arpan ka wallet")]:::card
    subgraph OL["OFFICE KA LADKA + DIARY<br/>(saga)"]
        L(["Ye 500 Arpan ne diye, is tukde<br/>me dene hain: de ke aa, bata<br/>(saga + hold)"]):::pill
    end
    T3[("Tukda 3: dukaan")]:::good
    B["Hisaab poora nahi:<br/>wapas aake paise de dega"]:::card
    T1 --> L
    L --> T3
    L -.-> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style OL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 12. Balance Redis me tha, Redis gira, kharcha gayab (parchi me likho, baad me jodo)

Wallet ka balance Redis me rakha, har payment wahin se kaato. Har 5 minute me ek chhotu DB me likhta hai. Ravi ke 1000
the, 600 kharch kiye, likhne se pehle Redis gir gaya. Balance DB se uthaya to phir 1000.

**Arpan:** Redis to bas cache hai, source of truth DB hai. IPL ka score Redis me chal jaata hai, paisa nahi. Request aayi to Redis saaf karo, DB update karo, phir DB se laake Redis me rakho. Redis gira to DB se utha lega. Dekhne walon ke liye Redis bahut hai, upar se chhota TTL, 30 second.

**Asli naam:** Redis me kaato, DB me baad me = write-behind, paise ke liye mana · Redis saaf, DB, phir Redis = cache invalidation, sach = DB.

**Diwali sale, 1 second me 50,000 payment. Har payment seedha DB pe, DB itna nahi likh paata:**

**Arpan:** Har baar DB me kyun likhna? Ek aadmi ne mere paas 1 lakh rakhe hain aur har ghante aake 1,000 maangta hai. Main har baar thodi jodunga, rough register me likh lunga. 5-6 ghante baad joda, 25,000 nikle, ek baar me 25,000 update. User ko gola kyun ghumana: parchi me likho, "paise kat gaye", aage badho. Tally raat me.

**Asli naam:** rough register = append-only log, disk pe (Kafka): parchi likh gayi tabhi "ho gaya" bolo · ek baar me 25,000 = batch update, DB peeche-peeche.

**Balance raat ko jodoge to 10,000 wala 4,000 teen baar le jaayega:**

**Arpan:** Bagal me likhte jao kitne bache: 10,000 the, itne le gaya, itne bache. FASTag jaisa: toll har gaadi pe bank se nahi poochhta, bank ka server band ho to line lag jaayegi. Pehle se list sab toll ko baant do.

**Asli naam:** bagal me kitne bache = chalta balance; ek customer ka hisaab ek hi banda rakhe (customer id = Kafka partition key), to do parchi ek saath nahi kat-ti; banda gira to naya banda parchi dobara padh ke balance bana le · FASTag = low balance / blacklist wale tag ki list har 10 minute me toll ke server pe (NPCI NETC). List thodi purani ho to chhota nuksaan chalega; bade paise pe nahi.

*Asli company:* Autumn (roz 43 crore request) ne balance Redis me rakha tha, DB me baad me. Redis ki dono copy giri, 40 GB balance gaya. Ab har customer ek Kafka partition, uska ek worker balance memory me rakhta, pehle Kafka me likhta, DB batch me; p99 108 ms se 22 ms. Keemat: ek customer ki bheed apne hi peeche line me (Nov 2026). Padh: https://useautumn.com/blog/moving-credit-deductions-off-redis-and-onto-kafka

```mermaid
flowchart TB
    P["Pay dabaya"]:::card
    subgraph W["EK CUSTOMER = EK BANDA"]
        B{"Bagal me likha:<br/>kitne bache?"}:::pill
        L[("Rough register me line<br/>(Kafka, disk pe)")]:::pill
    end
    OK["Paise kat gaye, aage badho"]:::good
    X["Kam hain: mana"]:::bad
    D[("DB: ek baar me jod ke<br/>(batch)")]:::card
    P --> B
    B --> L
    B -.-> X
    L --> OK
    L -.-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style W fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    A(["Arpan"]):::pill --> S["App server"]:::card
    S --> I[("Parchi INITIATED<br/>pehle apne register me<br/>(DB)")]:::pill
    I --> P1["PSP-1"]:::card
    P1 -. "band / chup" .-> P2["PSP-2"]:::card
    P1 --> B(["HDFC"]):::good
    P2 --> B
    P1 -- "webhook + status job" --> W[("Wallet DB, shard<br/>ledger me hold")]:::card
    W --> SG["Saga se ulta karo<br/>(2PC nahi)"]:::card
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [PAYMENT_HAND_NOTES.md](PAYMENT_HAND_NOTES.md)

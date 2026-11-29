# Payment system: dukaan pe pay ki kahani

Arpan dukaan pe khade ho ke app se 500 pay karta hai. Uska paisa HDFC me, dukaan wale ka ICICI me, aur hamara app na
HDFC ka, na ICICI ka. Kaam: paisa do baar na kate (poori koshish, kata to wapas), beech me gayab na dikhe, aur kuch bhi gire to hisaab mile. (Wallet
ke andar ka hisaab, ek transaction aur ledger, banking wali kahani se aaya.)

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**11 kadam asal me 3 baatein (bolte waqt yahi teen):**
```
1  user ka paisa PSP se aaye      kadam 1, 2, 3, 3b, 4, 5, 5b, 11, 11b
   pehle DB me likho (INITIATED + outbox) -> PSP ko bhejo (payment id = key) -> webhook / chhotu poochhe
   -> PSP chup 4-5 baar to doosra PSP -> kata to DB me likh ke refund. PSP black box, iske aage kuch nahi.
2  wallet se dukaan ke bank me     kadam 6, 7, 8
   beech me hold (paisa gayab na dikhe) -> fail to saga (sab ulta) -> 2PC nahi (dheema dost rokta).
3  bheed                           kadam 9, 10
   register ke tukde (shard) -> do tukdon ke beech bhi saga.
```

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
Arpan  -->  app server  -->  parchi INITIATED (pehle apne register me)  -->  PSP-1 (band / chup to PSP-2)  -->  HDFC
                                    |                                           |
                                    |  pakka jawab: PSP webhook ("mil gaya" ack) + status job jo poochhta rahe
                                    v
                          wallet DB (tukdon me, shard) · ledger me hold · saga se ulta karo, 2PC nahi

 1   HDFC hamari sunta hi nahi                  ->  beech ka bada, uski API (PSP)
 2   PSP 30 sec chup, FAILED ya SUCCESS?        ->  apne paas parchi, INITIATED (payment status)
 3   PSP batana bhool gaya                      ->  beech me banda poochhta rahe (status job)
 3b  PSP ka message raste me kho gaya           ->  event + "mil gaya" (webhook + ack)
 4   PSP-1 poora band                           ->  PSP-2 pe bhejo (fallback PSP)
 5   INITIATED likha, call bhejte server gira   ->  pehle register, phir bhejo; dobara bheja to payment id (idempotency)
 5b  net atka, Pay do baar dabaya               ->  phone ki key, wahi parchi lautao (client idempotency key)
 6   wallet se kata, ICICI ne FAILED bola       ->  sab ulta, paise wapas (saga)
 7   2 minute 500 na yahan na wahan             ->  ledger me likho, paise yahan hain (hold)
 8   "sab taiyaar ho?" poochh ke kaato          ->  slow dost se mera paper chhoota (2PC nahi)
 9   Diwali 3,000 / sec, ek register            ->  register ke tukde (shard)
10   wallet tukda 1 me, dukaan tukda 3 me       ->  ladka diary le ke jaaye (saga do shard ke beech)
11   PSP-1 chup, mara ya dheema pata nahi       ->  "process ho raha"; down pakka pata ho tabhi PSP-2
11b  PSP-2 pe bheja to do baar katega?          ->  30-55 sec phir FAILED + PSP-2; PSP-1 pe bhi kata to wo lautaye
```

**FR / NFR kahan se:** upar ki dikkat chain dekh ke nikale; har line ke aage likha hai wo kis kadam se aayi.
Arpan: PSP ka FR / NFR se kuch lena-dena nahi, PSP alag cheez hai (HDFC hamara PSP nahi). FR me ek cheez poochh sakte: sab ek bank me rakhein ya do bank me. Ek hi bank me sab ho to wahan transaction, do bank me ho to saga. Hamara design do bank wala, isliye saga likha.
Arpan (do baar katna): Do baar katta hai bhai, GPay, PhonePe, Paytm sab pe hota. PSP / Razorpay ke chakkar me: wahan se jawab na aaye, doosre PSP pe bhej diya, paise kat gaye; ye hum rok nahi sakte. Kabhi user ka net, kabhi Razorpay ka, kabhi bank ka. Isliye "do baar nahi katega" bolna zyada ho jaayega, interview me cross-Q ban jaayega; bolo hi mat.
Technical me: ek jagah = ek DB transaction (ACID), alag jagah = saga (har kadam ka ulta kadam), 2PC nahi (kadam 8). Double debit = idempotency se kam, par zero ka vaada nahi; reconciliation + auto refund.

## FR / NFR / Numbers (interview me pehle 2 minute)

```
FR      1  dukaan ko pay (bank se)                                         -> kadam 1, 2, 3, 4
        2  dukaan ka paisa wallet se uske bank me                          -> kadam 6, 7
        3  fail ho to paisa wapas                                          -> kadam 6, 11b
        4  wallet top-up                                                   -> kadam 11
        5  wallet se wallet (Arpan se dukaan)                              -> kadam 10
        6  FR me poochho: dono khaate ek jagah (ek bank / ek register) ya alag?
           Ek jagah = seedha ek transaction. Alag jagah (do bank, do tukde) = saga.
           Hamara design = alag, isliye saga. FR badle to jawab badle.     -> kadam 6, 8, 10
        (pehle sawaal: paisa PSP (Razorpay jaisa) se; PSP black box, uska andar design ka hissa nahi. Timeout kitna rakhein?)

NFR     1  do baar na kaatne ki poori koshish (payment id, idempotency); phir bhi PSP / bank / net ki
           gadbad se kabhi do baar kat sakta. Kata to apne aap wapas: raat ka milaan
           (reconciliation) + refund                                       -> kadam 5, 5b, 11b
        2  paisa kabhi gayab na dikhe                                      -> kadam 7
        3  kuch gire to bhi payment atka na rahe                           -> kadam 3, 3b, 4, 5, 11
        4  har paisa trace ho                                              -> kadam 2, 7
        5  CAP me consistency, availability nahi: paise ka niyam hi consistency hai.
           Availability chuni to wahi hoga jo banking kadam 21 me hua: do jagah ki branch (Mumbai aur doosre desh
           wali) dono ne apne-apne register se 1000 de diye, raat ko balance -1000. Isliye paisa ek hi jagah se
           kate (jahan khaata hai); dheema chalega, galat hisaab nahi. PSP gira to doosri service, par hisaab
           ek hi jagah.                                                    -> kadam 7, 9, 10
Numbers ~1 crore user (50 lakh DAU), aam din kuch sau payment / sec, Diwali pe ~3,000 / sec
        -> aam din bheed badi dikkat nahi, sahi hona badi dikkat · Diwali ka 3,000 / sec ek register nahi jhelega (kadam 9)
```

**Round (FR se ant tak, Arpan ne khud bola):**

**Scope (Arpan):** Payment almost banking jaisa, bas yahan alag-alag bank ho sakte. Credit card scope se bahar. PSP se hamara lena-dena nahi, wo bank aur NPCI ke saath apna dekhta.

**Numbers (Arpan):** 1 crore user, 50 lakh DAU. Likhai karodon me nahi.

**FR / NFR (round me Arpan):**

```
FR      1  kisi ko bhi pay kar sako (wallet se wallet, bank se)
        2  fail hua to paise wapas

NFR     1  do baar na kate, iski poori koshish (idempotency key); phir bhi kat gaya to apne aap wapas
           ("do baar kat hi nahi sakta" bolna zyada, kabhi error aa sakta)
        2  balance hamesha sahi dikhe
        3  kuch gire to dikkat na ho, sab rollback ho jaaye (do bank = saga)
        4  consistency hamesha; availability me thodi dikkat chalegi
        5  user ko gola zyada der nahi: PSP chup to fail dikhao, kata to wapas
```

**Dhaancha (tasveer):**

```
   +------------------+     +-----------------------------+     +-------------------------------+
   | User (Arpan)     | --> | App server (kai)            | --> | DB: SQL                       |
   | Pay dabaya       |     | idempotency key: request    |     | payment: INITIATED / PENDING /|
   +------------------+     | pehle aa chuki to dobara    |     |   SUCCESS / FAILED + time     |
                            | nahi                        |     | outbox: "PSP ko bhejna hai"   |
                            +-----------------------------+     |   (dono ek transaction me)    |
                                                                | ledger (audit)                |
                                                                +-------------------------------+
                                                                        |
                                           chhotu outbox padh ke bhejta v
   +-------------------------------+     +---------------------------------------------+
   | Redis: balance                | <-- | PSP (Razorpay)                              |
   | badla to pehle invalidate,    |     | webhook bheje, ya chhotu status poochhe     |
   | phir DB se dobara bharo       |     | 3-4 baar chup = dead mark, agla PSP-2 pe    |
   +-------------------------------+     +---------------------------------------------+
   do bank = saga (kuch fail to peeche-peeche sab ulta)
```

**Round me Arpan:** FR: kisi ko bhi pay kar sako, wallet se wallet; fail hua to paise wapas. NFR: do baar na kate isliye idempotency key, par "kabhi nahi katega" bolna zyada, kuch bhi ho sakta, kata to wapas; balance hamesha sahi dikhe, kuch gire to dikkat na ho, sab rollback ho jaaye; availability me dikkat chalegi, consistency hamesha. Request pehle hamare server pe, wahan ek key rakh lo taaki pata ho request pehle to nahi aa chuki. DB me INITIATED likho, PSP ko bhejo; PSP webhook bheje ya chhotu poochhta rahe "hua ya nahi", jawab pe SUCCESS ya FAILED. Bahut log balance dekh rahe to Redis beech me, kuch badle to pehle invalidate, phir dobara bharo. DB table me status (INITIATED, PENDING, SUCCESS, FAILED) aur kab kata uska time, audit ke liye ledger. DB SQL: consistency chahiye, likhai bahut nahi, rollback chahiye; NoSQL rollback nahi kar sakta aisa nahi, par data ki maang yahi. Do bank (HDFC se ICICI) to saga. Gola 1 minute bhi nahi ghoomta; PSP dheema to user ko fail dikhao, kata hoga to wapas.

*Technical me:* "server pe key" = idempotency key · "chhotu poochhta rahe" = status poll job · "PSP khud bheje" = webhook · "3-4 baar chup to dead mark" = circuit breaker, "agla PSP-2 pe" = fallback PSP · "pehle invalidate phir bharo" = cache-aside · cross-Q ke jawab = kadam 5 aur kadam 11 me "ek aur raasta".

**API (Arpan):** "API design ka hissa nahi, simple hogi."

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

**Asli naam:** centralized authority = PSP (Razorpay, Juspay), uski cheez use karna = PSP ki API (bank, UPI, card PSP
sambhalta, hum thodi fees dete). Hamara paise ka hisaab = SQL DB (Postgres; dono taraf ek saath badle = ACID).

**DB kaunsa:** jhukaav consistency pe; SQL ACID deta, NoSQL key-value ACID nahi -> MySQL / Postgres. Scale pehle replica
+ index, shard baad me. **Asli naam:** ACID = SQL, scale ka kram.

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
/ FAILED.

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

Parchi pe jawab ka intezaar hai. PSP batana bhool jaaye ya uska message raste me kho jaaye, to payment hamesha atka
rahega. To beech me ek aisa banda bitha do jo humein batata rahe: PSP pe hua ya nahi hua. Wo permanent dono se baat
karta rahe, PSP se bhi aur hamari parchi se bhi: haan bhai hua, nahi hua.

**Asli naam:** PSP khud batata = webhook (sign jaanch ke), beech ka banda = poochne wala job (har minute purane
INITIATED / PENDING uthata, PSP se status poochhta), dono se baat = PSP aur hamare DB ka milaan (raat ko poora
reconciliation, cron job).

**Maan lo PSP ka message raste me kho gaya (BookMyShow 6c wala hi jawab):** PSP ko onboard karte hi bol do "jaise hi
paisa kaato, mujhe ek chhota sa event bhej do", jaise S3 file aane pe event bhejta. Event aaya = paisa kata, hum
"mil gaya" bol dete. Event raste me kho gaya to wo PSP ka HLD hai, hamara nahi; hum uspe nahi tikte, beech wala banda poochhe.

**Asli naam:** event = webhook (PSP callback), "mil gaya" = ack (2xx).

```mermaid
flowchart TB
    D[("Parchi: jawab ka intezaar<br/>(PENDING)")]:::card
    P["PSP<br/>(batana bhool gaya / message khoya)"]:::bad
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

## 4. PSP-1 poora band (fallback tareeka)

Aaj PSP-1 poora band, uski har call fail. Dukaan pe log pay kar rahe aur sabka payment ruk raha. To PSP-1 band hai
to unka payment PSP-2 pe bhej do, hamare paas fallback tareeka hai, logon ko intezaar kyun karwana. Aur maan lo PSP-1
band hai lekin kuch log apna status jaanna chah rahe, to unhe thodi der rok do: bhai abhi thoda down hai, aate-jaate
hum tumhe bata denge.

**Asli naam:** PSP-2 = fallback PSP (naye payment), status wale ko thodi der rokna = PSP-1 pe atke payment wahin
PENDING, PSP-2 pe dobara nahi (warna do baar kata); thodi der kitni = kadam 11b dekho.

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

## 5. Server INITIATED likh ke gira (pehle register, phir bhejo)

Server parchi pe INITIATED likh chuka tha, aur PSP ko call bhejte waqt hi gir gaya. Restart pe yaad nahi ki call PSP
tak pahunchi ya nahi. Isliye beech me ek register rakho, usme pehle likh lo "initiate hua", phir bhejo. Server gira to
aake dekhega: haan yaar, ye cheez likhi hui hai, chalo PSP se dobara poochte hain, "bata PSP, iska kya hua". Aur agar
dobara bhejna pade to idempotency key laga denge, us key se pata pad jaayega ki do baar hua. Key process ho chuki to
do baar nahi hoga.

**Asli naam:** pehle register me likho, phir bhejo = PSP call se pehle INITIATED commit, aake dekhega = restart pe job
INITIATED utha ke PSP se status poochhe, idempotency key = payment id hi PSP ki idempotency key.

**Maan lo net atka, Arpan ne "Pay" do baar daba diya:** wahi idempotency key, bas ek kadam pehle. Phone "Pay" dabate hi
ek key banaye, dono request me wahi key jaaye. Server pehle key dekhe: pehle aa chuki hai to nayi parchi nahi, wahi
purani parchi lauta do. Wahi Chat ka `clientMsgId`, wahi Banking ki key.
**Asli naam:** phone ki key = client idempotency key (app -> server), payment id = server -> PSP ki key. Do teer, dono pe key.

**Maan lo ek key ki do request ek saath:** key client banaye; DB atomic constraint, check then act, ek key ek hi baar process.
**Asli naam:** unique constraint on idempotency key.

**Ek aur raasta (round):** parchi aur DB dono hamare system me: main table me INITIATED aur outbox table me "PSP ko bhejna hai", ek hi transaction me. Server gira to naya server outbox dekh ke bhejega; dobara gaya to PSP ki idempotency key (payment id) do baar nahi kaatne degi.
**Asli naam:** transactional outbox + outbox poller.
**Aur neeche (har kadam pe likho):** pehle DB me INITIATED (+ outbox, ek transaction), PSP ko bheja to PENDING, webhook aaya to SUCCESS / FAILED. Server kisi bhi beech gire, naya server likha hua padh ke wahi se aage.
**Asli naam:** har state DB me commit karke aage, restart pe job INITIATED / PENDING uthaye.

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

## 6. Dukaan ka paisa ICICI me, wahan FAILED (sab ulta)

Arpan ke 500 hamare wallet me dukaan ke khaate me aa gaye. Ab dukaan wala ye 500 apne ICICI bank me nikalna
chahta hai. ICICI hamara DB nahi, to ek transaction me nahi hoga. Wallet se
kaat liye, aur ICICI me jodte waqt PSP bola "FAILED". To ulta kar do, sab ulta kar do, sab wapas paise bhej do. Maan
le main HDFC bank hoon, bagal wale bank ko bhejne gaya, usne mana kar diya: "nahi bhai, bank band ho gaya, kal aana,
abhi server bekaar hai". Fail ho gaya, baatcheet khatam. To main apne register me sab kaat dunga: maine yahan se paise
liye the, ise wapas kar raha hoon, aur sab wapas paise bhej dunga.

**Asli naam:** sab ulta = saga (fail pe ulta kadam), register me sab kaat diya = ledger me ulti line (mitana nahi, nayi line), wapas paise =
500 wapas dukaan ke wallet me.

Aur neeche (wallet se 2000 Ravi ke ICICI me, ICICI ne FAILED bola): Arpan ka account bhi usi ICICI me
ho to badhiya, ek hi transaction me sab, fail hua to apne aap rollback. Worst case: dono ke alag bank, alag DB, to ek
transaction nahi ban sakta; tab saga, payment nahi hua to peeche jaate-jaate sab rollback.
**Asli naam:** ek DB ke andar = @Transactional / ACID rollback, alag DB = saga (compensation).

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

## 7. 2 minute tak 500 kahin nahi (pehle likh lo)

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

## 8. Saga ka jhanjhat kyun, sabse poochh lo "taiyaar ho?" (dheema dost)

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

## 9. Diwali pe 3,000 / sec, ek register nahi jhel raha (chhote tukde)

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

## 10. Arpan tukda 1 me, dukaan tukda 3 me (office ka ladka + diary)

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

## 11. Ravi ka top-up, PSP-1 chup, mara ya dheema pata nahi (chhotu ko waqt do)

Ravi ne wallet me 500 top-up kiya, aur PSP-1 30 second se chup. Pata nahi PSP-1 mara hai ya bas dheema, aur Ravi ke
bank se paisa kata ya nahi. Doosra PSP khada hai. Ye aisa hai: chhotu ko 500 de ke bheja, wo laut ke nahi aaya. Ho
sakta hai bhaag gaya, ho sakta hai line me khada ho aur dukaan pe paise de bhi diye hon. Agar pehle se pata hai ki
PSP-1 down hai, to payment wahan jaane hi mat do, seedha PSP-2. Par agar pata nahi aur paise shayad kat chuke hain, to
PSP-2 ko bheja to wo bhi kaat lega. Isliye Ravi ko bolo "tumhara payment process ho raha hai", aur PSP-1 ko saaf bol
do: chhotu, tere paas itna waqt hai, ya haan bol ya naa. Haan aaya to kaam ho gaya; naa aaya to payment FAILED (paisa kata hi nahi); kata tha aur haan der se aaya to Ravi ke paise wapas.
Koi perfect raasta nahi hai, par Ravi ko bekaar me ghanton atka ke nahi rakhna.

**Asli naam:** pehle se pata down hai = circuit breaker OPEN, tab hi fallback PSP-2. Pata nahi kata ya nahi = unknown
state, PENDING (PSP-2 pe nahi, warna do baar katega). Itna waqt, haan ya naa = timeout + status job PSP-1 se poochhe. Par Ravi ko ghanton nahi rokte: 30-55 sec ke baad neeche wala "Maan lo PSP-1 chup" jawab (chain me 11b) (FAILED dikhao + PSP-2, kata nikla to REFUND_PENDING).
Naa to paise wapas = refund (naa aaya to FAILED; baad me kata nikla to refund).

**Maan lo PSP-1 chup hai, Ravi ko ghanton nahi rok sakte, aur PSP-2 pe bhejne se darr hai ki do baar na kat jaaye
(BookMyShow 6c wala hi jawab)**

PSP-1 kitni der lega, wo hamare haath me nahi, uska design hai. Zyada der Ravi ko nahi
rok sakte. To 30 se 55 second rukte hain, phir Ravi ko saaf bolo: "payment abhi ho nahi pa raha, paisa kata hoga to
apne aap wapas aa jaayega, dobara karo". Dobara wala PSP-2 pe. Pehla DB me FAILED, peeche PSP-1 se poochte raho aur
uska event bhi aayega. Baad me pata chala PSP-1 pe bhi kata tha, to PSP-1 ko bolo "is user ka paisa lautao"; bank se
poochhne ka haq PSP-1 ka hai, hamara nahi. Do baar kata bhi to ek wapas.

Onboard karte waqt PSP-1 se SLA zaroor lo: uptime (jaise 99.9%) aur down hua to kitni der me khabar + theek. Bank kitni
der lega, wo nahi. Diwali jaisi sale pe 3-4 company line me.

**Asli naam:** 30-55 sec = hamara client timeout, pehla DB me FAILED = us koshish ka attempt FAILED (payment ka sach
event / poll se), dobara PSP-2 pe = PSP failover, poochte + event =
status poll + webhook, kata nikla to lautao = REFUND_PENDING + raat ki refund job (BMS 6e) + refund API (Razorpay ko bolo lautao), REFUNDED sirf pakke jawab pe,
onboard pe SLA = uptime SLA + incident response (latency ka nahi), 3-4 company = backup PSP.

**Ek aur raasta (round):** 3-4 baar poochha, PSP-1 chup, to use dead mark, agli request PSP-2 pe. User ko gola zyada der nahi ghumate: fail dikhao, "kata hoga to 3-5 din me wapas". Baad me PSP-1 bola kata tha, to DB me "do baar kata" likh ke Razorpay ko bolo pehla lautao.
**Asli naam:** circuit breaker OPEN + fallback PSP, REFUND_PENDING + refund API, reconciliation.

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

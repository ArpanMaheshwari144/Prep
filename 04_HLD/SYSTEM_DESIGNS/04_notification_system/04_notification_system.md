# Notification system: Arpan ke order ki kahani

Arpan ek shopping app se order karta hai. Order hote hi app use teen jagah khabar bhejti hai: SMS ("order placed"),
email (bill) aur phone pe push ("shipped"). Isi app ka login OTP aur "₹5000 debited" SMS bhi isi system se jaata
hai. Ye khabar bhejne wala system main bana raha hoon. Kaam: order turant ho,
khabar khoye nahi, do baar na jaaye, aur OTP kabhi bheed me na phanse.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
                  +-----------------+        +---------------------------+
  Arpan  ------>  |  LB -> Order    |  --->  |  DB: order + vasiyat      |
  (order)         |  Service        |        |  (outbox) · Postgres RDS  |
                  +-----------------+        +-------------+-------------+
                                                           |  relay
                                                           v
         +--------------------------------------------------------------------+
         |  KAFKA (surang: bas log rakhta, kisi ko call nahi karta)           |
         |  alag line:  OTP (VIP)  |  SMS  |  email  |  push  |  promo       |
         +---------------------------------+----------------------------------+
                                           |  uthao -> bhejo -> TAB commit
                                           v
  +----------------------+      +-------------------------------------------+
  |  pasand (DB)         | <--  |  WORKERS (har line ke apne)               |
  |  saancha (cache)     |      |  parchi: "ho gaya?" (idempotency, Redis)  |
  |  OTP pe nahi padhte  |      |  saanjha had: token bucket (Redis)        |
  +----------------------+      +---------------------+---------------------+
                                                      |  fail: 1, 2, 5 sec + jitter
                                                      v
         +------------------+   +------------------+   +------------------+
         |  SMS company 1   |   |  SMS company 2   |   |  email / push    |
         +--------+---------+   +--------+---------+   +--------+---------+
                  |   band = backup (circuit breaker) · galat number = DLQ
                  v   webhook: sent / fail
         +--------------------------------------------------------------------+
         |  Tracking DB: har khabar sent = false / true                       |
         |  chhotu: der se false pada ho to poochhe / dobara bheje            |
         |  Diwali 1 crore = tukde, parchi pe "kahan tak" (checkpoint)        |
         +--------------------------------------------------------------------+

 1   order khud SMS call kare, button 8 sec        ->  beech me dabba (Kafka): order turant, khabar baad me (async)
 1b  DB me order, Kafka se pehle gira              ->  vasiyat: order + khabar ek transaction (outbox) + relay Kafka ko
 2   ek hi line, bill aadha ghanta baad            ->  har kaam ki alag line (SMS / email / push topic, apna group)
 3   commit se pehle crash, SMS do baar            ->  parchi "ho gaya?" (idempotency: Redis SET NX + DB unique)
 3b  worker uthate hi gira                        ->  bhejo, TAB commit (offset) · DB me sent = false + chhotu
 4   company bole "abhi bheed hai"                 ->  retry line, thodi der baad; OTP retry me gaya = alert
 4b  OTP retry line me 3 ghante                    ->  OTP priority line, umar ke andar hi; umar khatam = mat bhejo, user resend
 4c  Shipped jaane wala, Order placed atka         ->  order ki parchi: dono saath / doosri company; SMS nahi to email
 5   SMS company poori band                        ->  3-4 company: circuit OPEN = backup, HALF-OPEN "theek hai?"; galat number DLQ
 5b  company 30 sec chup                           ->  SLA "30 sec me haan / na"; OTP turant backup, ek hi code; sale ruk sakti
 5c  lakhon worker har second dobara               ->  1, 2, 5 sec + aage-peeche (backoff + jitter), dheeme ko kam kaam
 5d  OTP receipt nahi, umar 2 min                  ->  umar ke saath bhejo (validity), naya OTP ya wahi nayi umar se
 6   20 worker 300 / sec, had 100                  ->  saanjha dabba (token bucket, Redis), bachi khabar line me wait
 7   "OK" bola, SMS pahuncha nahi                  ->  OK = le liya (ACCEPTED); company baad me bataye (webhook) -> Tracking DB
 7b  DELIVERED kabhi aaya hi nahi                  ->  chhotu poochhe (status poll), na mile to FAILED + backup
 7c  Tracking DB kaunsa                            ->  likhna bahut: Cassandra · ek aur raasta: Postgres RDS (rollback)
 8   1 crore offer, 40 lakh pe crash               ->  turant 202, tukde Kafka me, kai worker, parchi pe "kahan tak" (checkpoint)
 8b  5 crore promo ke peeche OTP                   ->  serious ki line alag (Kafka me priority nahi = alag topic + group)
 9   har SMS se pehle saancha DB se                ->  saancha apne paas (template cache); pasand DB se (purani copy = galat SMS)
 9a  raat 2 baje promo                             ->  bhejne se pehle pasand: channel on? quiet hours?
 9b  OTP worker bhi pasand padhne DB pe            ->  OTP seedha bhejo, pasand sirf promo pe
```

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

Notification pe chala ke (Arpan, 4-Dec round):
```
FR   ghatna hui (Arpan ne order kiya) -> uski pasand ki jagah khabar: SMS / email / push
     unsubscribe maano (offer wale band); order / OTP jaisi zaroori khabar to jaayegi hi
     user ki pasand (preference) yaad rakho
NFR  S  bheed me bhi chale; aage SMS worker aur peeche sab atka, aisa na ho
     C  OTP do baar na jaaye (idempotent) · koi khabar khoye nahi
     A  jaahir
     L  jaldi jaaye, mota 100-300 ms (SMS company dheemi ho to alag baat)
```

Pehle sawaal: kaunse channel (SMS / email / push; WhatsApp FR me hai?) · OTP ki umar kitni? (2 min, kadam 5d) · promo raat ko jaaye? (quiet hours, kadam 9)

```
Numbers 10 crore user, roz ~5 crore ko bhejna (DAU 5 crore)
        SMS company ki had 100 / sec (-> kadam 6) · Diwali campaign = 1 crore log ek saath (-> kadam 8)
```

```
API
POST /order                       ghatna (order) -> DB + outbox (Order Service)
GET  /users/{id}/preferences      pasand: SMS / email / push, unsubscribe
PUT  /users/{id}/preferences      pasand badlo / unsubscribe
POST /provider/sms                bahar ki SMS company ko bhejna (worker)
POST /webhook/delivery            company batati: sent / fail (kadam 7)
```

Arpan: FR wo jo app ka kaam hai. OTP jaisa zaroori pehle jaaye, umar khatam ho to mat bhejo, crore logon ko ek saath offer, ye sab NFR hain: pehle FR bani, FR me dikkat aayi, aur wo cheez NFR me jodi.
Technical me: FR = kya karta (functional), NFR = kitna achha / kis shart pe karta (priority, TTL, delivery tracking).

---

## 1. "Place Order" 8 second ghooma (beech ka dabba)

Order Service khud DB me order likhta, phir khud SMS, email, push company ko call karta. SMS company dheemi, har call
8 second, to button 8 second ghoomta. Aur SMS company band ho to order hi fail dikhta, jabki DB me likha ja chuka. To
beech me ek dabba rakh lo. Wo dabba kahe: aao bhai aao, sab mere paas aa jao, koi dikkat nahi. Main sabko store kar
lunga aur dheere-dheere aaram se sabko bhejta rahunga. Order Service khabar dabbe me daal ke turant "order ho gaya"
bol deta.

**Asli naam:** beech ka dabba = queue (Kafka, khabar disk pe, worker / consumer gira tab bhi khoti nahi), aaram se bhejna =
async, order turant.

**Maan lo DB me order likh diya, Kafka me daalne se pehle server gira:** order ho gaya, SMS kabhi nahi aayega. To Kafka
wala outbox: order ke saath hi likh do "ye khabar daalni hai", jaise baap marne se pehle vasiyat likh jaata. Beech me
gira to baad me koi utha ke Kafka me daal dega.
**Asli naam:** outbox (hamare DB ki table; order + khabar ek hi DB transaction me, server gire to bhi row bachi), relay (runner) outbox se Kafka ko bhejta.

```mermaid
flowchart TB
    O["Order Service:<br/>Place Order 8 second ghooma"]:::bad
    V[("Vasiyat: order ke saath likh de<br/>main ye khabar daalunga<br/>(order + outbox)")]:::card
    R["Baad me koi utha ke daal dega<br/>(relay)"]:::card
    subgraph BD["BEECH ME EK DABBA<br/>(Kafka)"]
        K(["Aao bhai, sab mere paas,<br/>aaram-aaram se bhejta rahunga<br/>(Kafka)"]):::pill
    end
    C["SMS / email / push company"]:::good
    O --> V
    V --> R
    R --> K
    K --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. SMS ke peeche bill atka (sabki alag line)

Dabbe me ek hi line thi, SMS, email, push sab ek ke peeche ek, aur ek worker / consumer. SMS company 8 second le rahi, to email
aur push company theek hote hue bhi bill aadhe ghante baad mila. To line alag-alag kar do, sabki apni line. Jaise
ladies ki alag line, gents ki alag, bachchon ki alag; airport security, mandiron me bhi aise hi hota. Har line apne
log khud sambhal le. Ab SMS dheema hua to sirf SMS line rukti, bill apni line se nikal jaata.

**Asli naam:** sabki alag line = SMS, email, push ka alag topic (beech me ek Notification Service: order ki khabar Kafka
se utha ke teen line me daalta), apni line sambhalna = har topic ka apna consumer group (worker alag-alag badha sakte:
sale me push ke 100, SMS ke 20).

```mermaid
flowchart TB
    X["Ek hi line: SMS ke peeche<br/>bill aadhe ghante baad"]:::bad
    subgraph AL["SABKI LINE ALAG (ladies, gents, bachche)"]
        S1[("SMS ki line")]:::pill
        E1[("Email ki line")]:::pill
        P1[("Push ki line")]:::pill
    end
    S2["Apni line sambhale<br/>(consumer group)"]:::card
    E2["Apni line sambhale"]:::card
    P2["Apni line sambhale"]:::card
    X --> AL
    S1 --> S2
    E1 --> E2
    P1 --> P2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Ek "order placed" do baar (parchi)

SMS worker / consumer ne khabar uthayi, SMS Arpan ke phone pe pahunch gaya, par Kafka ko commit karne se theek pehle crash.
Dobara chala, Kafka ne wahi khabar phir di, SMS do baar. OTP ya "5000 debited" pe hua to banda ghabra jaayega. To
parchi rakh lo apne paas. Kaam ho gaya to likh liya aur kahin rakh liya. 10 din baad wahi khabar dobara aayi, parchi
dekhi: ye to ho chuka, chhod do. Kabhi bhi kuch ho jaaye, parchi hai.

**Asli naam:** parchi = idempotency. Khabar ki id (jaise 999:sms) ka "ho gaya" record Tracking DB me (id pe unique: Postgres me unique constraint, Cassandra me `IF NOT EXISTS`; wahi row jisme baad me ACCEPTED / DELIVERED), bhejne se
pehle check, mila to skip. Ek chhoti khidki fir bhi bachti: SMS chala gaya aur "ho gaya" likhne se pehle hi crash, to wo
ek baar dobara ja sakta. Parchi is khidki ko bahut chhota kar deti, poora band nahi karti; ye kabhi-kabhar wala dohra
maan ke chalte.

**Parchi kahan:** Redis me map jaisa, chhota TTL; map me hai to skip. **Maan lo Redis gira:** replica, aur DB me event id pe unique constraint (dobara aaya to DB reject); Redis sirf tez raasta, single point of failure nahi.
**Asli naam:** Redis SET NX + TTL, DB me event id pe unique constraint (asli pehra; Cassandra ho to IF NOT EXISTS).

**Maan lo worker ne Kafka se OTP uthaya aur bhejne se pehle hi gir gaya:** Kafka ek surang hai, use nahi pata andar ki bike ka kya hua; wo kahin aur kuch likhta nahi, bas log rakhta hai. Worker OTP uthaye, bheje, TAB commit kare. Beech me gira to commit hua hi nahi, Kafka wahi OTP agle worker ko de dega. Ek aur raasta: DB me `sent = false / true`, chhotu der se false wale dobara bheje.
**Asli naam:** Kafka broker sirf log rakhta (bahar call nahi) · offset commit processing ke BAAD (at-least-once) · do baar gaya to parchi (idempotency) · chhotu = reconciliation job.

```mermaid
flowchart TB
    W["SMS gaya, commit se pehle crash:<br/>wahi khabar dobara aayi"]:::bad
    subgraph PZ["PARCHI ZINDABAAD<br/>(idempotency)"]
        P{"Parchi dekho:<br/>ye kaam ho gaya?<br/>(idempotency)"}:::pill
    end
    S["Haan: dobara nahi"]:::good
    B["Nahi: bhejo, parchi pe likho<br/>(idempotency)"]:::good
    W --> P
    P -- "haan" --> S
    P -- "nahi" --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PZ fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. "Abhi bheed hai, baad me aana" (thodi der baad dobara)

Company ne OTP pe error lautaya: "abhi bheed hai, baad me try karo". Chhod do to OTP kabhi nahi milega, aur turant
baar-baar bhejo to company pe bojh aur peeche ki saari SMS line ruki. To use alag rakh do, thodi der baad try karenge;
zaroori kaam hai to rakh lunga (OTP ho to uski umar ke andar hi, neeche).
Jaise main papa se 100 rupaye maangne gaya aur papa busy hain, to thodi der ruk jaata hoon, baad me jaata hoon. Pattern
yahi: koi bhi dikkat aayi to likh lo, kahin daal do, line mat roko. Par galat number pe 3 ghante baad bhi kuch nahi
hoga, use dobara ghumaana bekaar. Wo kaise pehchanein, agle kadam me.

**Asli naam:** alag rakh ke thodi der baad = retry queue (ruk ke dobara, wait badhta jaata), main line nahi rukti.
Dikkat aayi to likh lo, kahin daal do = queue / parchi / retry ka ek hi pattern.

**Maan lo OTP line me atka, der se nikla, tab tak bekaar:** OTP zaroori hai to uski umar ke andar use bhejna hi bhejna hai: priority line se bhejo, priority line bhi bhar gayi to 3-4 priority line kar do, jaise hospital me hota hai. Par OTP ki umar khatam ho gayi to use bhejo hi mat, rok do, uska koi matlab nahi. App pe neeche 60 second ka timer chalta hai (60, 59, 58...), tab tak OTP nahi aaya to "Resend OTP" ka button aata hai, user dobara maang lega. Kabhi-kabhi 2 OTP ek saath bhi aa jaate hain, wo chalta hai. Aur OTP hamari taraf se nikal gaya par SMS company ke paas atak gaya, to wahi shart jo company se pehle tay ki thi (kadam 5): "30 second me nahi bhej paaye to mat bhejna, hume bata do".
**Asli naam:** OTP = priority queue (bheed pe 3-4 line = partition / worker / consumer badhao), umar ke andar retry. Umar khatam = line se nikalte waqt drop, bhejo mat (expiry check). App pe resend timer (60 sec) -> user naya OTP maange. SMS company ke paas atka = unki taraf validity period (kadam 5 ki shart).
OTP retry line me gaya matlab kuch toota: turant alert, aur Arpan ke phone pe "hamari taraf se gadbad, theek kar rahe". Teen baar thode antar pe
try, phir doosri SMS company (failover, kadam 5).

**Maan lo "Order placed" SMS bheed me atka (retry line), aur "Shipped" push jaane ko taiyaar hai; aise hi gaya to Arpan ko pehle Shipped dikhega:** Ek parchi rakhunga: Arpan ka order placed, chhotu ko bheja. Chhotu wapas nahi aaya, to parchi pe likha SMS abhi gaya nahi. Order pack hokar ship hua, parchi pe likha, par mujhe pata hai placed abhi gaya nahi. Chhotu aaya, bola SMS company bheed me hai. To ek saath bhej do: "aapka order placed aur ship ho gaya". Interviewer bole alag-alag dikhao, to retry mat karwao, placed wala doosri SMS company ko de do, phir shipped. SMS nahi ja raha to bagal me email wala khada hai, confirmation ek baar to chala jaayega.
**Asli naam:** "order ki parchi" = har order ka status (order id pe), "pehle wala gaya nahi to dono saath" = khabar milana (coalesce, kram bachao), "doosri SMS company" = failover (kadam 5), "email wala" = channel fallback.

Isi pe ek aur raasta (ek company nahi, teen-chaar, phir WhatsApp / email): SMS company ek nahi, teen-chaar; ek fail to doosri, teesri. Sab fail to WhatsApp se, wo
bhi nahi to email se. Ek cheez fail hui to poora system nahi atakta. Order placed app pe to dikh hi jaayega; customer ko
farak nahi padta SMS aaya ya email. SMS company down hai to DB me likh lo "abhi gaya nahi", wapas aayi to dobara bhejo.
**Asli naam:** multi-provider failover, channel fallback (SMS -> WhatsApp -> email), in-app status, pending record + retry.

```mermaid
flowchart TB
    C["Company: abhi bheed hai,<br/>baad me try karo"]:::bad
    subgraph PB["PAPA BUSY HAIN, THODI DER RUKO"]
        R[("Alag cheez me rakh do<br/>(retry queue)")]:::pill
    end
    T["Thodi der baad try:<br/>OTP gaya"]:::good
    L["Peeche ki SMS line chalti rahi"]:::good
    C --> R
    R -. "thodi der baad" .-> T
    C --> L
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. SMS company poori band (teen-chaar company + VIP line)

Har call 30 second latki phir fail, saare worker / consumer atke, retry line phoolti ja rahi, Arpan ka OTP nahi aaya. To ek
company nahi, teen-chaar company rakh lo, ek band to doosri. Aur OTP important hai: bank OTP, transfer OTP, Uber ka
OTP. Unki priority alag kar do, jaise mandir me VIP darshan, VIP ko jaldi.

Band hai kaise samjhun: SMS bheja, fail, apni parchi me note kiya. Doosra fail, teesra fail. Ab jo fail hue unhe backup
se bhejo. Backup se chal gaye aur main pe 2-3, 5-6 baar fail, matlab main company band hai: ab traffic backup se guzaaro.
Beech-beech me main ko try karo: "tu theek hai? chal raha?" Nahi chala to backup chalta rahega, chal gaya to wapas
main pe. Aur backup bhi wahi fail bole, to dikkat company me nahi, phone number me hai: use seedha alag dabbe me daal
do, retry me nahi, koi dekhe, number galat hai to hatao.

**Asli naam:** teen-chaar company = failover (backup provider), VIP darshan = OTP ki alag priority line (topic),
2-3 / 5-6 baar fail to backup = circuit breaker OPEN, "tu theek hai?" = HALF-OPEN, chal gaya = CLOSED, backup bhi fail =
DLQ (dead letter queue).

**Maan lo SMS company 30 second tak chup (timeout), backup se bheja, par pehli ne bhi bhej diya tha:** timeout = pata
nahi gaya ya nahi, error nahi. Company se pehle hi tay: 30 second me haan / na, uptime kitna; kam hai to doosri company,
aur backup. Phir bhi timeout to faisla lo: OTP hai to turant backup se, 2 OTP chale gaye to chalega, bas dono me ek hi
code. Sale ka message hai to thoda ruk jao, 15-30 second late se kiska kya chhoota.
Aur pakka ek hi OTP chahiye to company se terms me tay: "30 second me nahi bheja to apni taraf fail maan lo, mat bhejna,
aur hume fail wapas bata do", phir hum turant doosri company pe.
**Asli naam:** SLA + timeout threshold, failover, idempotent OTP (same code dono SMS me), priority ke hisaab se retry;
ek hi OTP chahiye = message validity period (TTL) + failure callback. Par ye rok sirf
company ki line tak: SMS Jio / Airtel tak chala gaya to wapas nahi; isliye "ek hi code" bhi saath.

```mermaid
flowchart TB
    F["SMS company band:<br/>fail, fail, fail"]:::bad
    subgraph CB["FAIL NOTE KARO, 2-3 BAAR FAIL TO BACKUP"]
        N(["Fail apni parchi me likho<br/>(circuit breaker)"]):::pill
        H(["Beech-beech me main ko:<br/>tu theek hai?"]):::pill
    end
    B["Backup company<br/>(teen-chaar extra)"]:::good
    V["OTP: VIP darshan,<br/>alag line"]:::card
    D["Backup bhi fail: number galat<br/>(DLQ, investigate)"]:::bad
    F --> N
    N --> B
    H -.-> F
    V --> B
    B -.-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Maan lo SMS company ka server chup, aur lakhon worker / consumer fail hote hi har second dobara bhej rahe, company theek hi nahi ho
pa rahi:** use theek hone ka mauka do. Pehle 1 second ruko, phir 2, phir 5, aur thoda aage-peeche, taaki sab ek saath na
toot padein. Aur ek company pe mat tiko: 2-3 company aur rakho. Jaise chhotu dheema pada to 3-4 chhotu aur; dheeme ko kam
kaam, baaki me baanto. Company ke server hum nahi badha sakte, apni taraf se aur company khadi kar lete hain.

**Asli naam:** 1, 2, 5 sec ruk ke = exponential backoff, aage-peeche = jitter, 2-3 company = multi-provider failover,
dheeme ko kam kaam = weighted routing (circuit breaker ke saath).

**Maan lo OTP ki receipt (phone tak pahuncha) nahi aayi, umar 2 minute:** pehle FR me tay ki WhatsApp / email pe OTP
ja sakta hai ya nahi (WhatsApp ke apne niyam, alag flow). SMS me operator ko umar ke saath bhejo, atka to wahin mare.
Screen pe timer: "2 minute baad dobara maango". 2 minute tak success nahi aaya to OTP nahi gaya. Har OTP ka record DB me
(Arpan, 101, umar 2 min), to do raaste: 101 phaad ke naya OTP nayi umar ke saath, ya wahi 101 nayi umar ke saath dobara.

**Asli naam:** umar = validity period (TTL), timer = resend cooldown, success nahi = delivery receipt nahi, record = OTP
store (code + expiry), naya = regenerate, wahi nayi umar se = resend with refreshed TTL, WhatsApp = FR pe channel failover.

## 6. Company ki had 100 / sec (saanjha dabba)

20 worker / consumer apni raftaar se, sab milake 300 / sec, company 429 de rahi aur block ki dhamki. Har worker / consumer ko sirf apni
ginti pata. Main company ko nahi bol sakta ki had badha do, unhe baaki bhi dekhna hai, aur apni SMS company banana
impossible. To ruk-ruk ke bhejo, peeche lambi kataar lage to koi dikkat nahi, burst ek saath na jaaye. Aur ginti
saanjha kar lo: 10 log apna-apna kaam kar rahe, tumne kitna kara? +2, tumne +3. Ek dabba jisme ye ginti likhi ho, sab
usi se guzrein. Main beech me baitha hoon: tune bhej diya, tu bhi bhej raha? Nahi, tu ruk.

**Asli naam:** had apni taraf se = rate limit, saanjha dabba = shared token bucket (Redis, 100 token / sec, sab worker / consumer
wahi se token lete), token nahi mila = khabar line me wait, khoti nahi.

**Isi pe ek aur raasta (pehla jawab, har worker ki apni had):** Har worker / consumer pe rate limit: had ko workers me baant do, har ek 10 bheje, baaki line me ruke; lambi line koi dikkat nahi.
**Asli naam:** had / N har worker ko (static split); worker kam-zyada hon to bigadta, isliye shared token bucket.

```mermaid
flowchart TB
    X["20 worker / consumer apni raftaar:<br/>milake 300/sec, company ki had 100"]:::bad
    subgraph SD["SAANJHA DABBA (sab usi se guzrein)"]
        B[("Tune ek bhej diya? Tu nahi bhejega<br/>(Redis, 100 token/sec)")]:::pill
    end
    C["SMS company: had me"]:::good
    L["Ruk-ruk ke: lambi kataar,<br/>koi dikkat nahi"]:::card
    X --> B
    B --> C
    B -.-> L
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Company ne "le liya" bola, SMS pahuncha hi nahi (le liya ke baad)

Company ne turant OK bola, maine record me SENT likha. Par Arpan ka phone network se bahar, SMS pahuncha hi nahi, aur
support bolta "humne to bhej diya tha". Asal me company ka OK matlab: tera SMS le liya, abhi bheja nahi. Phir company
dheere-dheere aage badhegi aur kuch der baad khud batayegi: bhej diya ya nahi bheja. Do hi raaste, teesra nahi. Sent
hua to apni parchi me "sent", fail hua to "fail".

**Asli naam:** le liya = ACCEPTED (SENT nahi), company baad me batati = webhook (signature jaanch ke), sent ya fail =
DELIVERED / FAILED, apni parchi = Tracking DB (Cassandra: har message ek row, bahut likhna, JOIN nahi).

**Maan lo company ne "le liya" bola, phir DELIVERED / FAILED kabhi aaya hi nahi:** Payment wala beech ka banda, cron job jaisa. Ek chhotu ACCEPTED pe atke record dekhta rahe; kuch der baad bhi jawab nahi aaya to company se khud poochhe "is SMS ka kya hua". Wahan se bhi kuch na mile to FAILED maan ke backup se bhej do.
**Asli naam:** "beech ka banda, cron job" = status poll job (har kuch minute, ACCEPTED + purane record utha ke company ki status API se poochhe), "kuch na mile to FAILED" = timeout ke baad fail maan ke failover (kadam 5): doosri SMS company, wahi code (naya nahi). WhatsApp pe OTP sirf tab, jab FR me WhatsApp channel ho; uske apne niyam aur alag flow hain, to ye pehle FR me tay (channel failover). Payment kadam 3 jaisa.

**DB kaunsa:** consistency nahi chahiye, ~5 TB, likhna bahut padhna kam -> Cassandra jaisa NoSQL, zaroorat pe shard.
**Asli naam:** write-heavy = Cassandra.
**Ek aur raasta (Arpan, 4-Dec round):** SQL, AWS RDS Postgres jaisa: consistency chahiye, gadbad pe rollback; data bahut JSON / bahut bada ho to Mongo ki taraf.
**Asli naam:** SQL = transaction + rollback; zyada write pe Cassandra.

```mermaid
flowchart TB
    W["SMS worker / consumer"]:::card
    C["Company: le liya,<br/>abhi bheja nahi (ACCEPTED)"]:::card
    subgraph LB["EK TIME KE BAAD COMPANY BATAYEGI"]
        H(["Do hi raaste: sent ya fail<br/>(webhook)"]):::pill
    end
    P[("Apni parchi me likh lo<br/>sent / fail<br/>(Tracking DB)")]:::good
    W --> C
    C --> H
    H --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. Diwali: 1 crore ko offer (tukde + moti diary)

Ek khabar "1 crore users ko offer bhejo". Ek worker / consumer ne list nikaali, loop me bhejne laga, 40 lakh pe crash. Dobara
chala to loop shuru se, 40 lakh ko do baar, aur kaam ek worker / consumer pe atka, baaki khaali. To thoda todo. 20, 30, 50 worker / consumer
me baant do, sabko alag range: tu yahan se yahan tak. Jo bheje gaye unhe turant DB me mark karo. 1 crore Redis me
nahi rakhunga, Redis ko befaltu nahi bharna, apni moti diary hai, usme karte jao. Jaise 10 logon ko kaam diya: tu iske
ghar ja, tu iske ghar, parchi pe likhte raho ye ghar ho gaya. Kal koi bimaar pada to parchi dekho: 10 me se 7 ho gaye,
backup tu aa ja, baaki 3 tu bhej de.

**Asli naam:** tod ke range = campaign tukde (chunks), turant DB me mark = checkpoint (DB), baaki 3 backup = crash pe
wahin se. Mark ke baad aur marne ke beech wale kuch log dobara aa jaayein, to kadam 3 wali parchi (idempotency)
rokti: isko bhej diya tha? Haan, to dobara nahi.

**Maan lo 5 crore promo usi line me, aur ek user ka OTP uske peeche, 40 minute late:** hospital jaisa, serious patient
100 logon ki line me peeche khada. Serious ki line alag karo, parchi wale apni line me aaram se aate rahein.
**Asli naam:** OTP / order ki alag priority line (topic + apne worker / consumer), promo alag topic; promo kitna bhi lamba ho, OTP pe asar nahi
(kadam 5 wali VIP line). Kafka me message priority nahi hoti, isliye priority = alag topic + alag consumer group, warna OTP SMS peeche atkenge.

**Maan lo campaign ka button hi atka:** campaign service turant 202, DB me campaign row (id, kisko, template), 10 hazaar
ke tukde Kafka me, kai fan-out worker parallel, opt-out hatao, provider ki raftaar se.
**Asli naam:** 202 Accepted, chunked fan-out.

```mermaid
flowchart TB
    O["1 crore ko Diwali offer"]:::card
    subgraph TD["THODA TODTE HAIN: ALAG RANGE"]
        T1["Tu yahan se yahan<br/>(worker / consumer 1)"]:::card
        T2["Tu yahan se yahan<br/>(worker / consumer 2)"]:::card
        TN["... worker / consumer 50"]:::card
    end
    D[("Moti diary: ye ghar ho gaya<br/>(DB checkpoint)")]:::pill
    B["Koi bimaar: 10 me se 7 ho gaye,<br/>backup baaki 3 bheje"]:::good
    O --> T1
    O --> T2
    O --> TN
    T1 --> D
    T2 --> D
    TN --> D
    D --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Har SMS pe DB, OTP dheema (ek saancha apne paas)

Arpan ne settings me chuna "offer wale SMS mat bhejo". Har SMS se pehle worker / consumer DB se user ki pasand aur message ka
saancha padhta. 1 crore SMS = 1 crore query, DB ki saans phooli. Wo baar-baar wahi cheez padh raha hai, use apne paas
rakh lo. Diwali pe sabko ek hi offer, "Diwali 50% off". Mote register pe baar-baar kyun jaun? Ek saancha apne paas,
bas naam badalna hai, bhejta ja. Par user ki pasand uski settings hai, wo DB me hai, DB se hi uthayenge; crore users
ki setting cache me kaise rakhenge. OTP itna late nahi hoga, kyunki OTP ki apni line, apne worker / consumer aur rate limit
pehle se hain. Baad me naap ke lage ki faltu queries bahut badh gayi, tab sochunga pasand bhi cache me rakhun.

**Asli naam:** ek saancha apne paas = template cache (saancha badla to key DELETE), pasand = user preference DB se
(taazi, cache nahi), queries badhi tab = naap ke hi preference cache. OTP ki apni line = OTP ki alag priority line (kadam 5).

**Maan lo Diwali ki bheed se DB ki saans phooli, aur OTP worker / consumer bhi pasand padhne usi DB pe gaya, OTP 40 second late:**
OTP ka worker / consumer DB me pasand padhne jaaye kyun? Offer thodi bhej rahe. Seedha OTP bhejo. Pasand sirf offer pe dekho.
**Asli naam:** OTP pe preference check skip (OTP opt-out nahi hota), OTP path pe pasand (preference) wala DB nahi, line ke saath DB se bhi alag.

**Maan lo SMS band tha phir bhi raat 2 baje chala gaya:** bhejne se pehle channel on + quiet hours bhi dekho.
**Asli naam:** opt-in + quiet hours check.

**Aur neeche (pasand DB se hi kyun):** Pasand user kabhi bhi badal sakta hai; ek ghante pehle band ki aur purani copy se padha to SMS chala jaayega, aur wo bolega "maine to band kar rakha tha, kyun aa raha". Isliye pasand DB se.
**Asli naam:** cache me rakhi pasand purani ho sakti (opt-out ke baad bhi SMS), sach DB.

```mermaid
flowchart TB
    subgraph AP["APNE PAAS RAKH LO"]
        T(["Ek hi saancha: Diwali 50% off,<br/>bas naam badlo (template cache)"]):::pill
    end
    OF["Offer worker / consumer"]:::card
    OT["OTP worker / consumer"]:::card
    PD[("User ki pasand<br/>(settings, DB)")]:::card
    S["OTP seedha bhejo:<br/>DB se lena-dena nahi"]:::good
    T --> OF
    OF -- "sirf offer pe" --> PD
    OT --> S
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## Poora raasta ek nazar me (OTP ki line, company, receipt, failed line)

Tasveer sirf SMS ka raasta dikhati hai; email / push ki apni line kadam 2 wali hi hai.

```mermaid
flowchart TB
    O["Order Service:<br/>order placed, shipped"]:::card
    LG["Login / payment:<br/>OTP maanga"]:::card
    MK["Marketing:<br/>Diwali offer"]:::card
    B["Notification Service:<br/>khabar ki kism dekh ke line tay"]:::card
    subgraph PRL["PROMO LINE (dheemi)"]
        PR[("Diwali offer")]:::card --> WP["apna worker / consumer"]:::card
    end
    subgraph TRL["OTP LINE (VIP)"]
        TR[("OTP")]:::pill --> WT["apna worker / consumer"]:::pill
    end
    subgraph SVL["ORDER KHABAR (SMS / email / push)"]
        SV[("order placed, shipped")]:::card --> WS["apna worker / consumer"]:::card
    end
    C1["SMS company 1<br/>(chup ho to 1, 2, 5 sec ruk ke + jitter)"]:::card
    C2["SMS company 2, wahi code<br/>(WhatsApp sirf FR me ho to)"]:::pill
    OK(["DELIVERED<br/>(operator ki receipt)"]):::good
    EX(["Umar khatam: bhejo mat,<br/>user resend dabaye"]):::bad
    DL[("Galat number / backup bhi fail:<br/>alag line (DLQ)")]:::bad
    O --> B
    LG --> B
    MK --> B
    B --> PR
    B --> TR
    B --> SV
    WP --> C1
    WT --> C1
    WS --> C1
    C1 --> OK
    C1 -. "receipt nahi / chup" .-> C2
    C2 --> OK
    C2 -. "umar tak bhi nahi" .-> EX
    C2 -. "galat number" .-> DL
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PRL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style TRL fill:#141a29,stroke:#f5c542,color:#f5c542
    style SVL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

Notes (Arpan ke shabd) = [NOTIFICATION_HAND_NOTES.md](NOTIFICATION_HAND_NOTES.md)

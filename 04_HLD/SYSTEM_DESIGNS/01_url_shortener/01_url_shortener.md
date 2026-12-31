# URL shortener: token counter ki kahani

Ek token counter hai. Log aate hain aur bahut lamba pata likhi chit dete hain ("amazon.in/products/xyz/...").
Counter wala unhe chhota token deta hai, jaise aB3x9. Kaam: jo bhi token dikhaye, use lamba pata turant mile, aur do
logon ko kabhi same token na mile.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +------------------+     +---------------------------+     +---------+     +---------------------------+
   | Client           | --> | App server (4-5)          | --> | Redis   | --> | Cassandra                 |
   | apna local cache |     | apna local cache          |     +---------+     | ring, khud copy (3),      |
   +------------------+     | counter service andar hi  |                     | quorum W + R > N          |
                            +---------------------------+                     +---------------------------+

 1   do logon ko same token                 ->  ek line ka counter, kabhi repeat nahi (ginti; random / hash = collision)
 1b  Delhi-Mumbai ne wahi link chhota kiya  ->  har baar naya token, ek lambe ke kai chhote
 1c  do log bilkul ek hi pal me             ->  aakhri pehra: code pe unique constraint (INSERT IF NOT EXISTS)
 2   10 arab pe token lamba                 ->  number plate jaise character bhi (base62, 7 character = 62^7 ~3.5 lakh crore)
 3   har baar mota register palatna         ->  chhota register pehle (cache, Redis); beech me Kafka nahi
 3b  server ki memory me kyun nahi          ->  restart pe saare link gaayab; pakki jagah DB, tez ke liye Redis
 3c  chhota register (Redis) gira           ->  copy (replica); dono gire to seedha DB se (fail open)
 3d  copy bhi giri, bheed seedha DB pe      ->  garam link pehle Redis me, baaki thodi der roko (load shedding)
 4   chhota register bhar gaya              ->  umar (TTL) ya jo kab se poochha nahi gaya use hatao (LRU)
 5   7 baje 1,000 log mote register pe      ->  ek chhota ladka jaaye, baaki ruke (single flight, lock)
 6   ladka raste me gir gaya                ->  ladke ki timeline (lock TTL); tab tak purani info (soft / hard TTL)
 7   5 counter, dono ne "10" diya           ->  har counter ki apni range (1-100, 101-200 ...)
 7b  counter range ke beech 400 pe crash    ->  bache number bekaar, 62^7 kaafi, app chalta rahe (gap chalta)
 8   90 TB, ek almari me nahi               ->  tukde, hash se baanto, same token usi tukde pe (sharding)
 8b  DB kaunsa                              ->  Postgres -> DynamoDB -> likhai bahut to Cassandra (key-value)
 8c  10vi almari, mod se sab badle          ->  gol chakkar, sabse paas wali / toofan me shelter (consistent hashing)
 8d  ek aur raasta: state se kaato          ->  Delhi ka Delhi me, register pe thappa (geo shard, shard ka record)
 8e  Mumbai wala, Delhi register kaise      ->  token me state code, bada bhai list se bheje (shard id prefix, router)
 8f  ek aur raasta: ring nahi, mod rakhna   ->  hall ke pehle se kate hisse, almari baad me (logical shards)
 9   almari 3 me aag                        ->  3 copy + "haan" ka intezaar (replica, ack W=2)
 9b  poori building / shehar me aag         ->  copy alag jagah, central authority aage bheje (zone, coordinator)
 10  dost ne C se padha, "nahi mila"        ->  do me likho, do se padho (quorum, W + R > N)
 10b ek aur raasta: copy peeche chal rahi   ->  link banate hi Redis me bhi daal do (write-through)
 11  cricket token viral, register atka     ->  register ki photocopy 10-100, baant do (Redis replica)
 11b 1 crore log, 1 crore chakkar           ->  counter wale ki apni parchi (local cache)
 11c 7 baje photocopy ki umar khatam        ->  umar badhao, jitter, chupchaap doosri parchi (stale), phir backoff
 11d 50 counter, 50 ladke                   ->  ek ladka sabke liye, laake sabke kaan me (distributed lock, coalescing)
 11e ek aur raasta: Redis tak aane mat do   ->  local cache + us link ka alag Redis (hot key isolation), copiyan ring
 12  dhokhe wali site, token band karna     ->  token radd + dene se pehle kaali list (Google Safe Browsing)
 12b ek aur raasta: banate waqt hi          ->  chupke se khol ke dekho, gandi to mat do (create-time check, reject)
 12c log phone wale pate pe ja rahe         ->  phone me likhne mat do (302 + no-store, 301 nahi)
 12d band link pe chetavni / tracking       ->  302 = har click hamare paas: warning page + dashboard
 12e har click ginna, user ruke nahi        ->  peeche Kafka + worker, fail to DLQ (async click events)
 13  machine se har second hazaar chit      ->  pattern dekh ke gate pe bhaga do (WAF block)
 13b pakadne me 3-4 chakkar, laakhon chit   ->  had har aadmi pe, office WiFi pe nahi (rate limit userId, 429)
 13c bina login link, userId hi nahi        ->  login lagao; nahi to IP pe dheeli had, IP ban, desh block (WAF)
 13d ek script 1 lakh link le gaya          ->  bodyguard: abnormal to roko, jail (gateway anomaly check, ban)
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

URL pe chala ke:
```
FR   lamba link do, chhota lo · chhota kholo to lambe pe pahunch jao
NFR  S  crore-on link jama hon, data saal-dar-saal badhe, tab bhi chale (kholna bahut, banana kam)
     C  do logon ko kabhi same token na mile · ek token = ek hi lamba link
     A  link kholte waqt system band na ho (thoda purana chalega, band nahi)
     L  kholna turant
     D  jo link bana wo kabhi na khoye
     dhokhe wala link = scope ka sawaal, poochho; NFR nahi
```

Pehle sawaal: link theek site ka hai ya nahi, ye bhi dekhna hai? (haan bole to kadam 12) · user ke purane link chahiye? (haan to GET user ke links bhi)

```
Numbers 1 saal ~1 TB -> system badhega -> 4-5 saal ~60-90 TB (andaza) -> ek almari me nahi, tukde (kadam 8)
        padhna : likhna poochho (100 : 1? 50 : 50?), usi se tay kahan kya
DB      Postgres -> had paar to DynamoDB -> likhai bahut to Cassandra (JSON hona wajah nahi; neeche Arpan ka tareeka)
```

**Numbers (Arpan, interview me aise bolunga):** Seedha "90 TB" nahi bolunga, wo poochhega "ye number kahan se aaya?". Pehle: "sir, ek saal me ~1 TB maan raha hoon". Wo haan bole, phir: "system dheere-dheere scale karega, har saal user badhenge, to 4-5 saal me 60-90 TB tak soch raha hoon". Wo kahin theek kare to theek, haan bole to badhiya; andaza hai, high level. Phir poochhunga: "sir, padhna aur likhna kis ratio me, 100 : 1 ya 50 : 1?". Wo bole 100 : 1, to main kahunga "aap keh rahe padhna bahut zyada hai, to main isliye ye chunta hoon": apni soch bataunga, seedha jawab nahi.

**DB (Arpan):** Data key-value hai, JSON type, ye shuru se pata. Par isse seedha MongoDB / DynamoDB lene ka matlab nahi, Postgres bhi JSON rakh leta. Shuru me Postgres (AWS RDS, koi jhanjhat nahi). Data shuru me 1 TB nahi aata: 50 lakh, phir 1 crore, 10 crore, 50 crore. Data badha to replica / sharding, par kab tak; ek had ke baad Postgres kam pada to DynamoDB; wo bhi kam pada, likhai bahut, to Cassandra. Cassandra apne aap me bahut bada DB, apna cluster, apni machine, sambhalna bada jhanjhat; 50 lakh user pe Cassandra le ke baithe to dikkat.

**Asli naam:** scope sawaal = malicious URL check (poochho) · read : write ratio poochho · Postgres JSONB · data / likhai badhne pe hi DB badlo (Postgres -> DynamoDB -> Cassandra), shuru me nahi.

**Padhna ya likhna, kaun bhaari? (Arpan, 13-Dec round):** Yahan dono barabar bhaari. Likhna bhaari, kyunki link kabhi ghatenge nahi: link expire bhi nahi kar sakte, kya pata kab kisi ko chahiye, to data hamesha badhta rahega. Padhna bhaari, kyunki koi link viral hua to us pe pelam pel log. Likhai ke liye Cassandra, padhai ki bheed ke liye Redis / local cache (kadam 11).

**Do DB (Arpan, 13-Dec round):** System itna bada ho gaya to DB tod do. Link wali cheez (token -> lamba link) Cassandra me; user ki jaankari (kitne link banaye, kitne token use kiye) ek SQL DB (Postgres) me, jo rate limit me bhi kaam aaye (kadam 13).

**Asli naam:** write-heavy (data kabhi nahi ghatta) + read-heavy (hot / viral link) · links Cassandra me, user metadata / quota Postgres me (polyglot persistence).

```
API     POST  lamba URL          -> chhota token
        GET   /{token}           -> 302, lamba URL pe bhejo
        (FR maange to)  GET user ke purane links
```

**API (Arpan):** Mostly do hi API: POST aur GET. User ko aur kuch dekhna ho (kitne link banaye) to aur API, wo FR pe tika.

&nbsp;

---

## 1. Do logon ko same token (ek line ka counter)

Counter wala token apne man se bana raha tha, kuch bhi chhota likh deta, aur ek din do alag logon ko same token de
diya. To uska token ek line wala kar do: abhi number 9 hai to agla 10. Ye ban gaya to aage badhao, phir ye ban gaya to
aage badhao, isliye number kabhi repeat nahi hoga. Counter kar do, counter service. Random ya hash me do logon ko same
code mil sakta, har baar DB me jaanchna padta; counter me ye dikkat hi nahi.

**Asli naam:** ek line me, aage badhao = counter (har link ko agla number), kabhi repeat nahi = takrav kabhi nahi, random / hash = collision + DB check.

**Maan lo do log ek hi pal me aayein:** upar se ek pehra aur: DB me code pe unique, "insert if not exist", jo DB me
apne aap atomic hai.
**Asli naam:** unique index / constraint on code.

**Maan lo do log same lamba link chhota karein (Delhi, Mumbai):** dono ko alag code, ek ke do link chalte, dikkat nahi;
counter aage hi chalega.
**Asli naam:** same long URL = naya code, lambe link pe dedup nahi.

```mermaid
flowchart TB
    L["Log: lamba pata likhi chit"]:::card
    subgraph CW["COUNTER WALA (ek line me)"]
        N(["abhi 9 hai to agla 10,<br/>ban gaya to aage badhao<br/>(counter service)"]):::pill
    end
    T["Har aadmi ko alag token,<br/>number kabhi repeat nahi"]:::good
    L --> N
    N --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Counter 10 arab pe, token lamba (number plate jaise character bhi)

Saal bhar me counter 10 arab pe pahunch gaya, token "10000000000", 11 character, aur lamba hota jaayega. Number wahi
rakhna hai par token chhota chahiye. To gaadi ki number plate dekho: "DL 3C AB 1234" me sirf number nahi, character bhi
hain. DL 3C, phir 4C, 5C, phir 5D, phir A, AB ke baad CB, aise aata rahega. 1 2 3 4 ki jagah combination bana lo, aur
7 character hon to kaafi combination ho jaate hain.

**Asli naam:** number plate jaise character bhi, combination = base62 (0-9, a-z, A-Z), 7 character, kaafi combination =
62^7, ~3.5 lakh crore code.

```mermaid
flowchart TB
    N["Counter 10 arab pe:<br/>token 10000000000 (11 character)"]:::bad
    subgraph NP["GAADI KI NUMBER PLATE JAISA"]
        A(["DL 3C, 4C, 5C, 5D ...<br/>sirf number nahi, character bhi<br/>(base62: 0-9 a-z A-Z)"]):::pill
    end
    T["7 character = kaafi combination<br/>(aB3x9..)"]:::good
    N --> A
    A --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style NP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Har baar mota register palatna (chhota pehla register)

Token lene wale kam aate, par token dikha ke pata lene wale bahut, har second 1 lakh. Counter wala har baar mota
register palat ke dhoondhta, isliye line ruk jaati. Aur kuch token din me hazaar baar aate. To mota register to rakho,
koi dikkat nahi, par ek chhota pehla register bhi rakh lo, usme wahi baar-baar wale token. Jo log bahut baar poochhne
aa rahe, wo wahin se chale jaayenge.

**Asli naam:** chhota pehla register = cache (Redis), mota register = DB (Cassandra: likhai bahut, data bas code -> link, na join na transaction, par 90 TB kai
machine me baantna hai, isliye NoSQL key-value), bahut baar
poochhe jaane wale = garam / baar-baar padhe link. Pehle Redis, nahi mila to DB se laake Redis me rakho (cache-aside).

**Maan lo server ki memory me hi rakh lo:** server restart hua to saare link gaayab, isliye pakki jagah DB, tez padhne
ko alag Redis. **Maan lo Redis gira:** copy (replica); copy bhi giri to fail open, sab DB se, itne me Redis wapas khada.
**Asli naam:** memory volatile -> durable DB; Redis replica; fail open (cache bypass).

**Aur neeche (beech me Kafka kyun nahi):** Beech me Kafka nahi lagega. Kafka producer-consumer ke liye, cheez aage bhejne ke liye; yahan DB ka bhaar uthane wala dabba chahiye, to cache.
**Asli naam:** read path pe cache, queue nahi.
**Aur neeche (copy bhi giri, bheed seedha DB pe):** Redis ki copy bhi giri aur saari bheed DB pe aane lagi, to load shedding: jo link garam hain unhe pehle Redis me bharo, baaki ko thodi der roko.
**Asli naam:** load shedding + garam keys pehle warm-up.

*Asli company:* Grab me cache gadbad hui to saari read DB pe giri, retry ne aur bigaada. Fix: DB se pehle token ka budget, token na mile to turant mana, kam zaroori request DB tak jaati hi nahi (Nov 2026). Padh: https://engineering.grab.com/shared-merchant-data-service

```mermaid
flowchart TB
    U["Har second 1 lakh log:<br/>token dikhao, pata do"]:::card
    C["Counter wala<br/>(app server)"]:::card
    subgraph RG["DO REGISTER<br/>(Redis + DB)"]
        R[("Chhota pehla register<br/>(baar-baar wale token, Redis)")]:::pill
        D[("Mota register<br/>(sab token, DB)")]:::card
    end
    U --> C
    C -- "pehle yahan" --> R
    C -. "yahan nahi to" .-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style RG fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Chhota register bhar gaya (kise hatayein)

Chhota register bhar gaya aur naya token likhna hai, to kisi purane ko hatana padega. Hamare paas tareeke hain: time
laga do ki ye token itni der tak register me rahega, uske baad hata do. Ya jo sabse kam use hua, jo ab poochha hi nahi
ja raha, wo hatao, kyunki wo likha hi kyun ja raha hai.

**Asli naam:** itni der tak rahega, phir hata do = TTL, jo poochha hi nahi ja raha, hatao = LRU.

```mermaid
flowchart TB
    R["Chhota register bhar gaya,<br/>naya token likhna hai<br/>(Redis)"]:::bad
    subgraph KH["KISE HATAYEIN"]
        T(["Time laga do: itni der rahega,<br/>phir hata do (TTL)"]):::pill
        L(["Jo poochha hi nahi ja raha,<br/>wo hatao (LRU)"]):::pill
    end
    N["Naye token ki jagah ban gayi"]:::good
    R --> T
    R --> L
    T --> N
    L --> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. 7 baje 1,000 log mote register pe (chhota ladka)

Ek mashhoor token ka waqt theek 7 baje khatam hua aur wo chhote register se hat gaya. Usi pal 1,000 log wahi token le
ke aaye, aur saare ek saath mote register pe toot pade. To mere paas ek chhota ladka hai, main use bolunga: bhai
chupchap bhaag ke ja, mote register se wo information nikaal ke la aur chhote register me rakh de. Baaki sab yahin ruk
jaayenge. Fatafat la, khatam kahani, ho gaya kaam.

**Asli naam:** ek ladka jaaye, sab yahin ruken = lock (single flight), la ke chhote register me rakh de = DB se laake
Redis bharna. Isse stampede rukta hai.

```mermaid
flowchart TB
    U["7 baje 1,000 log wahi token<br/>(chhote register se hat gaya)"]:::bad
    subgraph CW["COUNTER WALA<br/>(app server)"]
        K(["Chhota ladka: bhaag ke ja,<br/>baaki sab yahin ruko<br/>(single flight)"]):::pill
    end
    D[("Mota register<br/>(DB)")]:::card
    R[("Chhota register me rakh de<br/>(Redis)")]:::good
    U --> K
    K -- "sirf ek" --> D
    D --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Ladka raste me gir gaya (ladke ki timeline)

Ladka bhaaga aur raste me gir gaya, kabhi wapas nahi aayega, aur baaki 999 "ladka laayega" soch ke ruke khade hain.
Yahan thoda decision lena padega, kyunki main intezaar kab tak karunga? Main us ladke ki timeline rakhunga: itni der
tak nahi aaya to 999 me se ek ko bolunga, bhai le idhar aa, mote register se information la ke de de, mera ladka pata
nahi kahan gaya. Aur tab tak logon ko purani information de sakte hain, baad me update kar denge.

**Asli naam:** ladke ki timeline, nahi aaya to agla = lock TTL (umar khatam to lock khulta, agla le leta), purani
information do, baad me update = soft / hard TTL (soft nikla to purana turant do, peeche se naya lao).

**Ek aur jawab (Arpan, 13-Dec round):** Ek chhotu ki jagah 2-3 chhotu bhejo. Phir bhi gira to bheed me se ek aadmi utha ke
bhejo. Par 5-6 ek saath gire to dikkat chhotu me nahi: pehle dekho DB / server theek chal rahe ya nahi. Wahan dikkat hai to
ye outage hai: traffic roko, investigate karo, wo alag cheez hai.
**Asli naam:** thodi redundancy (ek se zyada fetch), lock ki umar khatam to agla fetch kare, kai fail = DB / server health
check, phir outage handling (circuit breaker / traffic roko).

```mermaid
flowchart TB
    L["Ladka raste me gira,<br/>kabhi wapas nahi aayega<br/>(single flight)"]:::bad
    subgraph TL["LADKE KI TIMELINE"]
        T(["Itni der tak nahi aaya?<br/>(lock TTL)"]):::pill
    end
    A["999 me se ek aadmi:<br/>mote register se la ke de<br/>(DB)"]:::good
    P["Tab tak logon ko purani information,<br/>baad me update (soft TTL)"]:::card
    L --> T
    T --> A
    T -.-> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. 5 counter, dono ne token "10" diya (apni-apni range)

Ek counter se bheed nahi sambhli, to 5 counter khol diye. Har counter apni ginti 1, 2, 3 chala raha, isliye counter 1
aur 2 dono ne apne 10ve aadmi ko token "10" de diya. To paanchon ko range me baant do: tu 1 se 100 karega, tu 101 se
200, tu 201 se 300, tu 301 se 400. Aise sabko range me baant dunga.

**Asli naam:** apni-apni range = counter range (beech ka counter har app server ko number ka dabba deta, dabba khatam hone pe hi agla maangta, to us pe bojh bhi nahi), 5 counter =
kai app server + aage load balancer.

**Maan lo counter range ke beech (400 pe) crash:** us range ke baaki number bekaar, par 62^7 (~3.5 trillion) hain,
koi farak nahi, app chalta rahega.
**Asli naam:** range ke bache number = gap, counter wapas nahi maangta.

*Asli company:* Twitter ne kai machine ke takraav ka doosra hal nikala, Snowflake: har ID me machine ka number daal do (time + machine + counter), to do machine kabhi same number nahi deti aur beech ke counter se poochhna nahi padta (2010). Par ye 64 bit ka number base62 me ~11 character banta hai, hamare 7 character token ke liye range hi theek. Padh: https://blog.x.com/en/engineering/announcing-snowflake

```mermaid
flowchart TB
    X["5 counter, sab apni ginti 1, 2, 3:<br/>do ne token 10 diya"]:::bad
    subgraph RN["APNI-APNI RANGE"]
        direction LR
        C1["Counter 1: 1 se 100"]:::card
        C2["Counter 2: 101 se 200"]:::card
        C3["Counter 3: 201 se 300"]:::card
        C4["Counter 4: 301 se 400"]:::card
        C1 ~~~ C2 ~~~ C3 ~~~ C4
    end
    OK["Same token kisi ko nahi"]:::good
    X --> RN
    RN --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    linkStyle 0,1,2 stroke-width:0px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style RN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. 90 TB, ek almari me nahi aata (tukde, hash se baanto)

5 saal me mote register me itne token, 90 TB, ki wo ek almari me aata hi nahi, aur bharta hi jaayega. To shard kar do,
chhote-chhote tukde bana do: 10 TB ke 9 tukde, aur sab tukde alag-alag almari me. Aur hash se baanto, ki token aaya
to is tukde pe gaya, phir same aaya to phir usi tukde pe.

**Asli naam:** chhote tukde, alag almari = shard, hash se baant do, same aaye to usi tukde pe = code ke hash se
machine tay.

**DB kaunsa:** Cassandra, kyunki likhai bahut hai; link pelam pel ban rahe, aur yahan poori consistency chahiye bhi nahi, nature of data hi aisa hai: key-value pair (token -> lamba link). MongoDB, DynamoDB, Cassandra jaisa; Cassandra 90 TB ke liye bhi aaram se scale ho jaayega, saalon tak dikkat nahi. Aur Cassandra apne andar copy (replica) aur node wali consistency khud sambhalta, hamein zyada lena-dena nahi.
**Asli naam:** key-value + bahut likhai + saalon ka data = Cassandra (wide-column, apne aap replica + scale). Cassandra kyun: data key-value, likhai bahut, aur data me bank jaisi consistency (paisa nikaalna, transaction) chahiye hi nahi.

**Maan lo almari phir kam padi, 10vi lagani hai:** ye Cassandra khud sambhalta hai. Token ke hash se tukda wahi tay
karta, nayi machine lagao to apne aap thoda data baant deta, baaki apni jagah. Mod se sab token idhar-udhar ho jaate,
isliye almariyan gol chakkar me; hash jahan gire, uske sabse paas wali almari.
**Asli naam:** hash % N ki dikkat -> consistent hashing (ring).

**Isi pe ek aur misaal (toofan me paas wala shelter):** Gaadi chala raha hoon, toofan aaya, to sabse paas wala shelter dhoondhunga. Waise hi token ring pe ghoom ke sabse paas wali almari me jaata hai. 10vi almari aayi to sirf uske aas-paas ke token hilte hain, saari almari dobara nahi baantni padti.
**Asli naam:** consistent hashing, sirf pados ki keys move.

**Isi pe ek aur misaal (10 logon ki chain, Arpan 13-Dec round):** 10 log haath pakad ke gol chain banaye khade hain. 10ve aur 1st ke beech ek naya aadmi aaya, to bas wo do log haath chhodte hain, naya beech me jud jaata hai, poori chain disturb nahi hoti. Waise hi nayi machine E ko D aur A ke beech lagaya to sirf wahi do hilti hain; naya link B aur C ke beech gira to chupchaap wahin baith jaata hai.
**Asli naam:** hash ring, nayi node aane pe sirf pados ki keys move.

```mermaid
flowchart TB
    T["Token aB3x9<br/>(90 TB, ek almari me nahi aata)"]:::card
    H(["Hash se baanto:<br/>same token, same tukda"]):::pill
    subgraph SH["10 TB KE 9 TUKDE, ALAG-ALAG ALMARI (shard)"]
        direction LR
        A1[("Almari 1<br/>(shard)")]:::card
        A2[("Almari 2<br/>(shard)")]:::good
        A9[("... Almari 9<br/>(shard)")]:::card
        A1 ~~~ A2 ~~~ A9
    end
    T --> H
    H -- "aB3x9 hamesha yahin" --> A2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    linkStyle 0,1 stroke-width:0px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur raasta (hash ki jagah state ke hisaab se):** mote register ko state ke hisaab se kaato (Delhi, Punjab, UP), har register pe
thappa. Trade-off: dhoondhne me time lagega, isliye tabhi jab sach me bahut zaroorat ho. Token me state ka chhupa code (01 = Delhi); beech ka bada bhai shuru ke 2 digit list se mila ke sahi register
pe bheje.
**Asli naam:** geo-partition, shard id ID ke andar, router / shard map.

*Asli company:* Instagram ne bhi shard ka number ID ke andar hi rakha: 64 bit = time + shard number + ginti, alag ID server nahi, Postgres khud banata. Padh: https://instagram-engineering.com/1cf5a71e5a5c

**Isi pe ek aur raasta (ring nahi, mod hi rakhna; Arpan 19-Dec):** shaadi me 800 soche, aaye 200; poora hall pehle din
se liya to khaali hall ka kiraya. To aisa hall jiske hisse pehle se kate hain, paisa utna jitna use kiya: 200 aaye to ek
hissa khula, aur aaye to agla hissa. Sabka bill ek saath nahi.
**Asli naam:** logical shards: pehle din hi bahut saare chhote hisse, token ka hissa = hash % hisse (ye ginti kabhi nahi
badalti, to token ka hissa kabhi nahi badalta); shuru me ek almari pe kai hisse; nayi almari aayi to kuch POORE hisse
utha ke wahan, bas "hissa kis almari pe" ki chhoti list badli. Kaam ka tab jab DB khud ring na chalaye (Postgres /
MySQL); Cassandra ye khud karta.

*Asli company:* Notion ka ek Postgres bhar gaya to yahi kiya: pehle din hi bahut saare logical shards, kai hisse ek almari pe; almari badhe to poore hisse uthao, hissa kabhi nahi badalta (2021). Padh: https://www.notion.com/blog/sharding-postgres-at-notion

```mermaid
flowchart TB
    T["Token aB3x9"]:::card
    H(["hash % hisse:<br/>aB3x9 hamesha hissa 17"]):::pill
    M["Chhoti list:<br/>hissa 17 kis almari pe?"]:::card
    subgraph OLD["PEHLE"]
        A1[("Almari 1<br/>hisse 1-20")]:::card
    end
    subgraph NEW["NAYI ALMARI AAYI"]
        A2[("Almari 2<br/>hisse 11-20 utha ke")]:::good
    end
    T --> H --> M
    M -- "pehle" --> A1
    M -- "ab (sirf list badli)" --> A2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style OLD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style NEW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Almari number 3 me aag (copy + acknowledge)

Almari number 3 me aag lagi, uske saare token jal gaye. To ek almari mat rakho, unhi ki copy bana do: 3 gir gayi to
uski ek aur copy hai. Par isme dikkat ye ki copy thodi peeche ho sakti hai, to acknowledge wala kar lo: "haan bhai
maine likh liya, tu acknowledge bhej". Jab tak acknowledge nahi aata, tab tak pakka nahi.

**Asli naam:** almari ki copy = 3 copy (replica, alag machine), acknowledge aaye tab pakka = quorum write (W=2).

```mermaid
flowchart TB
    F["Almari 3 me aag lagi"]:::bad
    W["Naya token likho"]:::card
    subgraph CP["ALMARI KI COPY<br/>(replica)"]
        A[("Copy A: likh liya")]:::good
        B[("Copy B: likh liya")]:::good
        C[("Copy C: thodi peeche")]:::card
    end
    OK(["Acknowledge aaya:<br/>haan bhai maine likh liya,<br/>tab pakka (W=2)"]):::pill
    F -. "copy hai" .-> CP
    W --> A
    W --> B
    W -.-> C
    A --> OK
    B --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Aur neeche (poori building / shehar me aag to; central authority):** copy Lajpat Nagar, ISBT, Kashmiri Gate me; beech ki authority pehle likhe phir sabko bheje,
uski bhi ek copy. Copy peeche chale to baad me update. Save hi fail ho gaya (crash, rollback) to user ko "link bana nahi, dobara banao"; ek-do number bekaar gaye to naya number, arabon hain.
**Asli naam:** central authority = coordinator (request leta, ring me aas-paas ki copies ko bhejta), copy peeche = async
lag, authority gire to koi aur coordinator.

## 10. Dost ne C se padha, "nahi mila" (do se padhwao)

Teen copy A, B, C hain. Arpan ne naya token banaya, A aur B ne haan bola, C peeche reh gaya. Turant dost ne token
dikhaya, aur counter wale ne C se padha, "nahi mila". Humne do pe likha, to do se hi padhwao, single-single se nahi:
B aur C se, ya A aur C se. Ek copy peeche reh bhi gayi to atleast ek ke paas to hai, C nahi hai to B ke paas hai.

**Asli naam:** do se hi padhwao = R=2, ek ke paas to hai = W + R > 3, isliye ek copy hamesha common.

**Isi pe ek aur raasta (link banate hi Redis me):** Link banate hi use Redis me bhi daal do. Copy peeche chal rahi ho to bhi dost ka click Redis se mil jaayega, "nahi mila" nahi aayega.
**Asli naam:** create pe hi cache me likho (write-through), replica lag se bachav.

```mermaid
flowchart TB
    W["Arpan ka naya token"]:::card
    subgraph CP["TEEN COPY<br/>(replica)"]
        A[("A: haan")]:::good
        B[("B: haan")]:::good
        C[("C: peeche, nahi mila")]:::bad
    end
    D(["Dost ka token: do se hi padhwao<br/>(B + C), single-single se nahi"]):::pill
    W --> A
    W --> B
    W -.-> C
    D --> B
    D --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. Cricket ka token viral (register ki photocopy + counter ki parchi)

Cricket match ka token viral, 1 crore log ek saath. Sab counter wale us token ke liye ek hi chhote register ki taraf
bhaag rahe, aur wo itna dheema ki uske baaki token bhi atke. Sabko wahi token chahiye, to ek hi register kyun? Uski
photocopy bana do aur divide kar do, 10 kar do, 100 kar do, bheed bant jaayegi.

**Asli naam:** chhote register ki photocopy, divide = Redis replica (garam key ki padhai copies me bant-ti).

**Maan lo copy 10 ho ya 100, par har baar counter wale ko kursi se uth ke register tak jaana padta, 1 crore log, 1
crore chakkar:** to counter wale ko bolo, ye information tu apne paas rakh le, baar-baar uth ke kyun ja raha. Ek
chhoti parchi pe uska token aur pata likh le aur kursi pe baith ja. Roz 100 log wahi information maangein aur wo
pachaas kadam door ho, to har baar wahan jaane ki jagah apne page pe likh lo. Ab koi poochhe to "le bhai, teri
information ye rahi", dobara kahin jaana hi nahi padta.
**Asli naam:** counter wala apne paas parchi rakhe = local cache (app server ki memory me garam link kuch second).

**Maan lo wahi cricket token roz garam, photocopy 7 pe 7 baje umar khatam, aur purani information to mit chuki:** aisa
token ek saath khatam hi mat hone do: nazar rakho, umar badhate raho (+60, +60), 10 photocopy ki umar alag. Photocopy 7
pe sab ruko, ladka mote register se laaye. Purani ke liye chupchaap ek aur parchi apne paas; asli mite to wo do, ladka
nayi laaye to purani phaad do. Counter wale ki apni parchi pe chhoti umar. Ladka gira to doosra; backoff tab jab 10
ladke bhi na aayein (mota register gira).
**Asli naam:** hot key TTL extend (refresh-ahead), TTL jitter, stale copy (soft / hard TTL, stale-while-revalidate; kadam 6
wali purani information yahi), local cache short TTL, DB down pe retry with backoff (ladka gira to thoda ruk ke
doosra, phir thoda zyada ruk ke teesra, 1, 2, 4 sec; bombard nahi). Jitter = upar wali "photocopy ki umar alag" (+1, +2); retry ke intezaar me bhi thoda aage-peeche jod sakte.

**Maan lo 50 counter, har counter wale ne apna ladka bheja, mote register pe 50 ladke:** saamne ek banda sabko rokta,
sirf ek ladka jaata, ek hi information to laani hai.
**Asli naam:** distributed lock (saajha lock, Redis me ek key + umar); kadam 5 ka ladka ek counter ka ho to 50 ladke jaate.
**Isi ki doosri kahani:** 3-4 counter phans gaye to ek chhotu jaaye, information laake baaki chhotuon ke kaan me daal de, wo apne register me khud update kar lein; 3 chhotu ek saath nahi jaayenge.
**Asli naam:** request coalescing (ek fetch, baaki ko wahi jawab), saajha lock ke saath.

```mermaid
flowchart TB
    U["Cricket ka token viral:<br/>1 crore log ek saath"]:::bad
    subgraph CW["COUNTER WALA<br/>(app server)"]
        P(["Apni parchi, kursi pe hi<br/>(local cache)"]):::pill
    end
    subgraph PC["CHHOTE REGISTER KI PHOTOCOPY (10, 100)"]
        R1[("Photocopy 1<br/>(Redis replica)")]:::good
        R2[("Photocopy 2<br/>(Redis replica)")]:::good
    end
    U --> P
    P -. "parchi me nahi<br/>(local cache)" .-> R1
    P -.-> R2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style PC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur raasta (Redis tak aane hi mat do: local cache + alag dabba):** garam link server ke paas (local cache), aur uska alag Redis dabba + 1-2 copy, taaki
IPL ki bheed me baaki logon ke link na atkein.
Ye consistent hashing nahi: link badal nahi raha, bas Redis ki copiyan ek ring me, aas-paas koi gira to agli copy pe.
**Asli naam:** hot key isolation, hot key replicas.

**Isi pe ek aur misaal (bank ke bahar RBI ka notice, Arpan 13-Dec round):** RBI ka notice aaya, sabko pata chala "bank jaake
padh lo". Jahan 100 log hone chahiye the wahan laakhon aa gaye, bank chhota sa, aur notice badal hi nahi raha. Bank manager main
notice ki 10-15 copy bank ke bahar deewar pe chipka dunga, asli copy andar. Log gate pe hi padh ke chale jaayenge.
**Asli naam:** local cache / server cache (Redis tak bhi mat aane do); link badalta nahi (immutable), isliye copy safe.

## 12. Dhokhe wala pata, log phone se seedha (token radd + phone me likhne mat do)

Kisi ka idea tha ki har aadmi pata apne phone me hi likh le, counter pe aaye hi nahi. Hafte baad pata chala ek token
ka pata dhokhe wali site ka hai, use band karna hai, par log seedha phone wale pate pe ja rahe. To token radd kar do,
ki ab wo galat site pe nahi jaayega. Aur aage se pehle hi dekh lo: user ko dene se pehle khud check karo ki jo wo bana
raha wo theek hai, galat ho to banane se hi mana kar do aur token radd.

**Asli naam:** token radd = code band (DB me "band" nishaan, aur chhote register se bhi hatao, warna TTL tak purana pata
deta rahega), dene se pehle khud check = kaali list
(Google Safe Browsing).

**Isi pe ek aur raasta (radd karne ki jagah banate waqt hi jaanch, library ki kitaab):** link banate waqt hi chupke se kholo, jaise kitaab library me rakhne se pehle
dekhte; gandi nikle to mat do.
**Asli naam:** create time pe URL safety check (reputation / kaali list).

**Maan lo token radd kiya, par log counter pe aa hi nahi rahe, phone me likha pata seedha khol rahe:** pehla khayal:
unke phone ka cache radd kar do, to agli request seedha hamare paas aayegi. Par phone uske haath me hai, main use mita
nahi sakta. To phone pe likhne hi mat do. Likhega nahi to wo har baar hamare counter pe aayega, aur hum use theek
token de denge. Agar phone wali dikkat hai to uske phone me likhna hi mat do, saaf baat hai. Aam taur pe phone ke
cache ko TTL laga ke invalidate kar sakte.
**Asli naam:** phone me likh le = 301 (browser cache, hamesha ke liye), phone me likhna hi mat do, har baar counter pe aaye = 302 + `Cache-Control: no-store` (save hi mat karna; 301
nahi; har click hamare paas, control hamare paas), phone cache pe TTL = browser cache ki umar.

**302 ka doosra fayda:** har click hamare paas aata hai, to link track karke dashboard bana sakte. **Maan lo har click
ginna hai:** user ko turant link do, ginti peeche Kafka / worker se; fail ho to dead letter queue, baad me theek.
**Asli naam:** click tracking / analytics, async click events (Kafka -> consumer), DLQ.

**Aur neeche (band link pe chetavni):** 302 isliye ki har click pehle hamare paas aata hai, to band ya dhokhe wale link pe chetavni ka page dikha dete. 301 hota to browser yaad rakh leta aur seedha dhokhe wali site pe le jaata.
**Asli naam:** 302 = har click server se, warning page dikha sakte; 301 = browser cache, control khatam.

```mermaid
flowchart TB
    T["Dhokhe wali site ka token"]:::bad
    subgraph CW["COUNTER WALA<br/>(app server)"]
        K(["Dene se pehle khud check<br/>(kaali list)"]):::pill
        R(["Token radd kar do"]):::pill
    end
    PH["Phone me likhna hi mat do:<br/>har baar counter pe aaye (302)"]:::good
    T --> K
    T --> R
    R --> PH
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 13. Machine se har second hazaar chit (gate pe bhaga do + har aadmi pe had)

Ek aadmi ne machine laga di, har second hazaar chit, sab nakli ya dhokhe wale pate. Counter ka number faltu khatam ho
raha, register bhar raha, aur asli log atke. To jaanch padtaal karo ki script lagi hai. Ek-do baar, teen baar, chaar
baar, phir pattern pata lag jaata ki ye banda har baar yahi drama karke chala jaata hai. To us bande ko rok do, kamre
me ghusne hi mat do, bahar gate pe hi bhaga do.

**Asli naam:** pattern pata lag jaayega, gate pe bhaga do = WAF block.

**Maan lo pakadne me 3-4 chakkar lagte, tab tak wo laakhon chit de chuka, to shuru se har aadmi ke liye kya niyam:**
yahan thoda pench hai. Had ek aadmi pe rakhenge, group pe nahi, kyunki ek office ke log ek hi WiFi se aate, sab asli
hain, unko token dena hai. To per user had: ye ek banda hai, ek baar me 5 hi lagayega, usse zyada nahi.
**Asli naam:** per user had, group pe nahi = rate limit user pe (IP pe nahi), office ka WiFi = ek IP ke peeche kai
asli user, 5 se zyada nahi = had paar pe 429.

**Maan lo bina login ke bhi link banta, script har second hazaar link bana rahi, userId hai hi nahi:** sabse pehle
login laga do, bina login link nahi, isse dashboard / tracking bhi chalega. Login nahi rakhna to tracking bhool ja, aur
IP pe had lagao: IP ki had thodi zyada, userId ki thodi kam. Script hazaar link nahi bana paayegi. Baar-baar aaye to IP
ban. Naye-naye IP se phir bhi aaye to peeche investigate karo, aur ek hi desh se aa raha to us desh ko thodi der WAF ki
block list me daal do.
**Asli naam:** login laga do = auth zaroori (tab userId pe had + tracking), bina login IP pe dheeli had = anonymous
rate limit per IP, IP ban, desh block = WAF block list / geo-block.

**Isi pe ek aur raasta (bodyguard: kuch bhi abnormal to roko):** ek aadmi script chala ke 1 lakh link le gaya, pata hi nahi laga. To gate pe bodyguard
khada karo: kuch abnormal lage (script, ek aadmi laakhon request, ek IP se 1000 ek saath) to rok do; baar-baar aaye to
jail, dobara nahi aayega. AWS ke gateway pe hi rok do, phir block list me.
**Asli naam:** API gateway / WAF pe rate limit + anomaly check, jail = IP / user ban.

```mermaid
flowchart TB
    S["Machine: har second hazaar chit"]:::bad
    L["Asli log (office ka WiFi bhi)"]:::card
    subgraph GT["GATE"]
        W(["Pattern pata laga:<br/>gate pe hi bhaga do (WAF)"]):::pill
        H(["Har aadmi pe had: ek baar me 5<br/>(per user, group pe nahi)"]):::pill
    end
    C["Counter wala<br/>(app server)"]:::good
    S -. "roka" .-> W
    L --> W
    W --> H
    H --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["User"]):::pill --> LB["LB"]:::card --> C["Kai counter (app server)<br/>har counter ki apni range"]:::card
    C -- "naya token" --> T["number -> chhota token<br/>(base62)"]:::card
    T --> M[("Mota register<br/>Cassandra, tukdon me, 3 copy")]:::card
    C -- "token se pata" --> R[("Chhota register<br/>Redis cache")]:::pill
    R -. "na mile" .-> M
    R --> L(["Lamba pata -> 302"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [URL_HAND_NOTES.md](URL_HAND_NOTES.md)

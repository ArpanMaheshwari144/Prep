# Yelp search: 5 km ke andar burger

Ravi raat 10 baje app kholta hai aur "burger" likhta hai. Use aas-paas ke burger wale restaurant chahiye, galat spelling
pe bhi, aur band dukaan "Closed" dikhe. Restaurant ki asli jaankari (naam, menu, khula / band) Postgres me hai, search
Elasticsearch karta hai.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd).

**Pehle se aaya:** Elasticsearch (inverted index, typo, ranking, "DB sach, ES copy") = [Foundations 12](../../FOUNDATIONS/12_elasticsearch_search.md)
· aas-paas ka gola (geohash) = [Uber](../15_uber/15_uber.md) · badlaav pe event = file upload ka S3 event. Neeche sirf naya.

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +-----------------+     +------+     +---------------------+
   |  User (Ravi)    | --> |  LB  | --> |  Yelp server (3-4)  |
   |  lat / long     |     +------+     +---------------------+
   +-----------------+                     |               |
                                           v               v
                              +-------------------+   +------------------------+
                              |  Elasticsearch    |<--|  DB: AWS RDS Postgres  |
                              |  search + aas-paas|   |  dukaan, menu, time,   |
                              +-------------------+   |  rating (writes kam)   |
                                       ^  event       +------------------------+
                                       +-- badlaav aate hi

   CDN: restaurant ki photos / menu paas ke shehar se (US bhi bahut bada)

saath me:
  · Elasticsearch = search ki copy (aas-paas + text + sort) --> pehle 10
  · badlaav aate hi change event (+ raat ki job, jo chhoota wo bhi)
  · Postgres = asli sach (naam, menu, khula / band)

 1   "burger" pe 8 sec, "burgr" pe zero          ->  aas-paas (geohash) + Elasticsearch, galat spelling bhi (geo filter, fuzzy)
 1b  aas-paas kam restaurant mile                ->  hexagon ka ghera bada karte jao, phir rating se sort (H3 k-ring)
 1c  DB kaunsa                                   ->  writes kam, NoSQL nahi: AWS RDS Postgres = asli sach, search ES pe
 2   Burger Singh band, search me abhi bhi       ->  Postgres aur ES sync, band dukaan "Closed" dikhe, Zomato jaisa (DB -> search sync)
 3   dopahar ka naya burger, ES ko raat 2 baje   ->  badlaav aate hi event ES ko + raat ki job jo chhoota (change event, reconciliation)
 3b  Kafka chahiye?                              ->  numbers dekh ke: 10-20 hazaar seedha sambhle, Kafka nahi; 1 lakh peak pe socho
 4   300 m wali 4.6 star 15ve number pe          ->  sort user chune (rating / doori), server sort kare, phone ko pehle 10 (pagination)
 5   10 user "11 baje", 1 user "9 baje"          ->  maalik ka likha sach, nahi to saare saal ke review (owner-verified > crowdsourced)
```

**Arpan ka nichod:** "Yelp = Uber aur search ka mixture. Aas-paas ka salon / restaurant dhoondho, rating padho, wahan chale jao ya contact karo. Uber me driver chalta, yahan dukaan khadi rehti; isliye bas aas-paas + search."

Arpan: Koi bhi kuch dhoondhe to use aas-paas ka search milna chahiye, jaise Zomato karta; kisi ne kuch dhoondha aur mil gaya aas-paas ki range me, geo filter wahi. Iska FR simple hi hai, aas-paas ka dhoondha mila, bas. Yelp chhota hai, FR / NFR bhi chhote hi banenge. Kadam 1 aur 4 FR me, 2 aur 3 NFR me.
Technical me: FR = geo search (fuzzy bhi) + sort; NFR = DB aur search ka sync (Closed badge, change event + raat ki job).

**FR / NFR (interview me pehle 2 minute):**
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

Yelp pe chala ke (Arpan, 2-Dec):
```
FR   kuch bhi search karo, aas-paas ki cheezein dikhein (chhota app, bas yahi)
NFR  S  bahut saare user aayein to app na gire
     C  jhooth na dikhe: address / dukaan ki jaankari sahi
     A  system available rahe
     L  search tez ho
     jhootha review = hamare haath me nahi, NFR nahi
```

**Numbers (Arpan):** Zomato jaisa aas-paas dhoondhne wala app, worldwide nahi (US me). Ek area me 10-20 hazaar log ek saath search,
itna server sambhal leta; 5 lakh faltu number.

**Round me Arpan:** Yelp aas-paas dhoondhne wala app hai, Zomato jaisa. Writes kam hain, trillion writes nahi; isliye NoSQL ki zaroorat nahi, AWS RDS Postgres. Search ka kaam Elasticsearch karega. Ravi lat / long bhejega, aas-paas ke hexagon dekhenge (Uber jaisa), kam mile to ghera bada karte jayenge, phir rating se sort. Yelp Google reviews jaisa hai: users rating aur review se jaankari theek karte rehte. DB me update hua to event Elasticsearch ko.

*Technical me:* "event bhej do ES ko" = change event (DB -> search index sync) · "hexagon bada karte rahenge" = ring badhana (H3 k-ring) · "users ki rating se data theek" = crowdsourced data.

**API (Arpan):** "API yahan koi lambi kahani nahi: user search POST karega, saath me uske coordinates; GET se apne result."

```
API     POST search   -> "burger" + Ravi ke coordinates (lat / long)
        GET  results  -> aas-paas ke, sort kiye hue, pehle 10
```

---

## 1. "burger" pe 8 second, "burgr" pe zero (aas-paas + Elasticsearch)

Abhi sirf Postgres hai, 50 lakh restaurant, har ek ke naam aur menu me "burger" dhoondhna (LIKE '%burger%') 8 second,
aur "burgr" likha to ek bhi result nahi. Ravi ka latitude longitude lo, uske aas-paas ke restaurant hi dekho, jaise Uber
me karte. Text dhoondhna Elasticsearch ka kaam: kuch bhi likho, sahi option de deta, "burgr" pe bhi burger.

**Asli naam:** aas-paas = geo filter (geohash / radius), text = Elasticsearch (inverted index) (bana-banaya: AWS OpenSearch / Elastic Cloud; hum sirf sikhate kya aur kaise dhoondhna, Foundations 12), galat spelling pe bhi =
fuzzy search (typo tolerance).

```mermaid
flowchart TB
    X["Postgres LIKE '%burger%': 8 sec,<br/>burgr pe zero"]:::bad
    subgraph G["AAS-PAAS + ELASTICSEARCH"]
        GF(["Ravi ki lat / long:<br/>aas-paas ke restaurant (geohash)"]):::pill
        ES(["Elasticsearch: kuch bhi likho,<br/>sahi option (fuzzy)"]):::pill
    end
    X --> GF
    GF --> ES
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Burger Singh band, search me abhi bhi (Postgres -> ES sync, "Closed" dikhao)

Burger Singh ne aaj ke liye dukaan band ki (chhutti), Postgres me "closed", par ES ke paas purani jaankari. Postgres aur ES ko sync karo.
Dukaan search se gayab nahi hoti; Zomato jaisa, aati hai par "Closed" dikhti hai.

**Asli naam:** DB -> search index sync (Postgres sach, ES search ki copy), status field (Closed badge), thodi der ES
peeche = eventual consistency.

```mermaid
flowchart TB
    P[("Postgres: Burger Singh closed")]:::card
    X["ES ke paas purani jaankari:<br/>search me abhi bhi khula"]:::bad
    subgraph G["POSTGRES -> ES SYNC"]
        C(["Search me aaye, par<br/>'Closed' dikhe"]):::pill
    end
    P -.-> X
    P -- "sync" --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Dopahar ka naya burger, ES ko raat 2 baje pata (badlaav pe event)

Sync job raat 2 baje chalti; paas wale Burger Point ne dopahar 1 baje joda "Paneer Burger", shaam 8 baje search me nahi. Postgres me badlaav aate hi
ek event bhejo jo ES ko update kare, jaise S3 ka "file aa gayi" event. Raat wali job bhi chalti rahe, jo event chhoota
wo pakde. Yahan queue / Kafka nahi; Kafka numbers dekh ke: ek saath ~20 hazaar seedha sambhal jaata, Kafka tab
jab peak pe lakh log ek saath aayein (Arpan).

**Asli naam:** change event (Postgres me badlaav hua to event), raat ki job = reconciliation.

```mermaid
flowchart TB
    X["Sync raat 2 baje: dopahar ka<br/>Paneer Burger shaam ko nahi"]:::bad
    subgraph G["BADLAAV PE EVENT"]
        E(["Postgres me aate hi<br/>change event -> ES"]):::pill
        J(["Raat ki job: jo chhoota<br/>wo pakde"]):::pill
    end
    X --> E
    X --> J
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. 300 meter wali 4.6 star 15ve number pe (sort user chune, server kare)

200 restaurant mile, screen pe 10. User sort chunta hai: doori se ya rating se. Sort server karta hai saare 200 pe, phone
ko wahi pehle 10 jaate jo sort ke baad upar aaye. Naam me burger ho ya menu me, sab aate hain, bas neeche-upar.

**Asli naam:** sort param (rating / doori), server-side sort (Elasticsearch me) + pagination.

```mermaid
flowchart TB
    X["200 mile, 300 m wali 4.6 star<br/>15ve number pe"]:::bad
    subgraph G["SORT USER CHUNE"]
        S(["Doori se ya rating se:<br/>server saare 200 pe sort"]):::pill
    end
    T(["Phone ko pehle 10"]):::good
    X --> S
    S --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Burger Singh ka time: 10 users "11 baje", 1 user "9 baje" (pehle maalik, phir review history)

Yelp me dukaan wala apna page claim karke (phone / email se verify) time aur menu khud badal sakta hai. Maalik ne time
daala hai to wahi sach: DB me likho, change event, Elasticsearch update; users ki baat peeche. Maalik ne nahi daala to
sirf aakhri ek user ya zyada users pe mat jao: 2023 se 2026 tak ke saare review dekho (sardi me jaldi band jaisa farak
bhi), jo sabse theek lage wo time dikhao.

**Asli naam:** source ki priority (owner-verified > crowdsourced), review history se time nikalna.

**Yelp me do raaste (net se jaancha):** (1) maalik apna page claim karta hai, phone / email se verify hota hai, uske baad time aur menu khud badal sakta hai, jab chahe dobara. (2) jis page ko maalik ne claim nahi kiya, uspe users "Edit Business" se badlaav bhejte hain.

```mermaid
flowchart TB
    X["10 users: 11 baje<br/>1 user: 9 baje"]:::bad
    subgraph G["KAUN SACH"]
        O(["Maalik ne daala?<br/>haan -> wahi, DB + event + ES"]):::pill
        H(["Nahi -> 2023-2026 ke saare review<br/>(mausam ka farak bhi)"]):::pill
    end
    T(["Ravi ko sahi time"]):::good
    X --> O
    O --> H
    O --> T
    H --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Wrap

Ravi ki jagah se aas-paas ke restaurant (geo filter) -> Elasticsearch me text, galat spelling pe bhi (fuzzy) -> asli sach
Postgres, ES uski copy: badlaav aate hi change event, raat ki job chhoota pakde; band dukaan "Closed" -> sort user chune,
server saare pe kare, phone ko pehle 10; time ka jhagda: pehle maalik, phir review history.

---

## Poora dhaancha ek nazar me

```mermaid
flowchart LR
    R(["Ravi: burger"]):::pill --> S["Server"]:::card
    S --> E[("Elasticsearch<br/>aas-paas + text + sort")]:::good
    E --> T(["Pehle 10"]):::pill
    P[("Postgres<br/>asli sach")]:::card -- "badlaav pe change event<br/>+ raat ki job" --> E
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

---

Notes (Arpan ke shabd) = [YELP_HAND_NOTES.md](YELP_HAND_NOTES.md)

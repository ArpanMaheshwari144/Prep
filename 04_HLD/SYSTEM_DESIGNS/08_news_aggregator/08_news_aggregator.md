# News aggregator: Arpan News ki kahani

Arpan ne apni news app kholi, "Arpan News", Inshorts jaisi. Apna koi reporter nahi. Khabar bahar ki 5000 site
(NDTV, Times, Cricbuzz) se aati hai. Kaam: subah app khule to taazi khabar, apni pasand ki, ek baar, turant.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
                        +------------------------------+
  site (100 -> 10k) --> | kai chhotu (fetcher)         |
                        +------------------------------+
                                     |
                                     v
                        +------------------------------+
                        | Kafka -> worker / consumer   |
                        | link se dupe hatao           |
                        +------------------------------+
                           |            |             |
                           v            v             v
                +----------------+ +-----------+ +---------------+
                | DB: khabar     | | Redis:    | | Elasticsearch |
                | Postgres ->    | | har       | | (search)      |
                | likhai badhi   | | category  | +---------------+
                | to Cassandra   | | ki parchi |
                +----------------+ +-----------+
                   |                    ^
     saal purani -> S3 archive          |
                                        |
  User --> LB --> server (kai copy) ----+    Postgres: login + pasand
           pehli baar DB se · naya user = sab mila ke feed

 1   5000 site, khabar aayegi kaise                ->  chhotu, sab utha ke dabbe me (fetcher, DB)
 2   chhotu akela, ek chakkar 3 ghante             ->  bahut chhotu + khabar pehle se parchi me (kai fetcher, Redis)
 2b  site band ya bahut dheemi                     ->  har site parallel + timeout + circuit breaker; peeche queue
 2c  site 10 min baad wapas aayi                   ->  thoda-thoda load, phir poora (half-open); tab tak doosra source
 2d  DB kaunsa                                     ->  Postgres (title, URL theek); FR me write-heavy to Cassandra
 2e  chhotu 7 ki 100 site, wo mara                 ->  "main zinda hoon" band to site baaki me (heartbeat, coordinator)
 2f  chhotu 7 ka net atka, dono wahi site uthayein ->  thodi der ruko (lease); purana lauta to malik nahi (fencing)
 3   ek khabar 40 baar, shabd alag                 ->  bada aadmi "dobara hai, hatao" + wordings milao (dedup)
 3b  paanch source pe ek hi khabar                 ->  "pehle dekha?" ka tez jawab (Bloom filter) + category tag
 3c  do chhotu wahi link utha laaye              ->  link hi key, pehle se hai to doosri phenko (URL dedup)
 4   bada aadmi akela, 1 min ek khabar             ->  chhotu Kafka me daal ke chale, peeche workers; dupe best effort
 5   Ravi cricket, Priya tech, 9 baje 1 crore      ->  category me baanto + kai server, LB
 5b  chunav ke din sab ek hi khabar padh rahe      ->  primary pe hit bekaar, copy se padhwao (read replica)
 5c  Priya ki teen category, EK feed               ->  pasand ek parchi pe, shabdon se tag lagao; bina login aam feed
 5d  chhotu sirf pasand wali laaye?                ->  nahi, saari laaye; chhaantna peeche (classification baad me)
 6   Priya pehli baar aayi / site band             ->  DB se, phir parchi me (cache-aside); site band = retry + backoff
 6b  parchi khaali, lakhon log ek saath            ->  ek hi request DB jaaye, baaki parchi ka intezaar (single flight)
 7   9:05 ki iPhone khabar purani parchi me nahi   ->  aate hi feed me + milaan (push on write, check job)
 8   50 lakh alag parchi, 10 crore likhai          ->  saari tech khabar ek parchi (category feed, ek key)
 8b  ek aur raasta: pehle har user ki feed me push  ->  1 lakh tak chalega; 50 lakh x 20 = 10 crore / min, tab ek parchi
 9   iPhone launch, 10 lakh/sec, dabba 1 lakh      ->  dabbe badhao + cricket dabbon me tech ki copy (hot key copies)
10   A me khabar, refresh pe B se gayab            ->  do me likho, do se padho (quorum: 3 me W=2, R=2)
11   DB me likhi, parchi se pehle worker mara      ->  status rakh, agla adhoora kaam poora kare (state, outbox)
12   6 mahine, table mota, purani koi nahi padhta  ->  FR me kab tak; raddi nikaal ke alag (retention, archival S3)
13   "Kohli century" pe 8 sec gola                 ->  Elasticsearch: alag dabba (inverted index), andar uska kaam
13b  ES kya deta                                   ->  likhte hi index update (async); ES sirf id, khabar DB se
13c  headline alag-alag shabdon me                 ->  sabki jad nikaalo (analyzer), 5 paper ek saath (clustering)
13d  feed me dikhi, search me 20 sec nahi          ->  dual write ya peeche (async indexing); fail to alert + reindex
```

**FR / NFR kahan se:** hawa se nahi aate. Upar ki dikkat chain dekh ke nikale; har FR / NFR line ke aage likha hai wo kis kadam ki dikkat se aayi.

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

News pe chala ke (Arpan, 5-Dec):
```
FR   khabar padhna: bina login aam khabar, login pe apni pasand ki category
     category se chhaantna · search ("Kohli", spelling galat ho to bhi)
     user khabar daal nahi sakta
NFR  S  user 1000 se 50 lakh, site 100 se 10,000 ho jaayein to bhi na toote
     C  ek khabar alag shabdon me do baar chalega; wahi link do baar nahi
     A  jaahir
     L  feed pehle se taiyaar, turant dikhe
```

Pehle sawaal (notes se): purani khabar kab tak rakhni hai (kadam 12).

```
Numbers 1 crore user, 40-50 lakh roz (Arpan) · subah ~6000 / sec, badi khabar (iPhone launch) pe 10 lakh / sec (kadam 9)
        nayi khabar ~1 / sec = roz ~86 hazaar -> padhna bahut zyada, likhna kam: padhne ka raasta tez, likhna peeche chal sakta
        (Arpan: number tabhi bolunga jab seedha ho; ulta hisaab beech me nahi)
```

---

## Round: Arpan ke shabd + API (dhaancha upar Ek nazar me)

**Round me Arpan (5-Dec):** FR simple hai: user aaya, khabar padhi. Login nahi to jo khabar mile wo padhe; login hai to apni pasand ki (tech wagairah), uski feed waise ban jaati. Category se chhaant sakta, khabar daal nahi sakta. NFR SCALD se: scalable (1000 se 50 lakh user, site badi hon to bhi na toote, hang na ho); consistency ka matlab ye nahi ki ek khabar do baar na dikhe: Times of India ne "Kohli ki shaandaar century", NDTV ne "England ke khilaf Kohli ki century", dono dikh sakti; available bhi aur consistent bhi; latency kam, feed taiyaar. 1 crore user, 40-50 lakh roz. Andar: har jagah se khabar laani, ek chhotu nahi, 10 site to 3-4-5 chhotu, kal 20 to aur; sabse poochh ke laao, achha paragraph banao, feed me push. Chhotu ruke nahi: Kafka me daal ke chala jaaye, worker / consumer peeche feed banayein. Dupe hatana bada kaam, har koi apne hisaab se chhaapta, thoda hi hatega. Search ke liye alag dabba Elasticsearch, "Kohli" ki spelling galat ho to bhi khabar aaye. Naya banda aaye to khaali feed nahi: sab mila ke dikhao (Tesla, iPhone ki chhoot), taaki pakka grahak bane; saal bhar wala to apni feed paata. LB, kai server, cache (browser, server, Redis). DB: shuruaat Postgres (AWS RDS); user ki login, pasand Postgres me. Khabar badhe (10 se 100 se 200 site) aur likhai bahut ho to JSON me: DynamoDB (AWS khud sambhale) / MongoDB, aur bahut likhai pe Cassandra.

*Technical me:* chhotu = fetcher (kadam 1, 2) · Kafka + worker (kadam 4) · dedup (kadam 3) · Elasticsearch, fuzzy (kadam 13) · naya user = cold start, aam / trending feed (kadam 5c) · DB (kadam 2d).

**▸ Maan lo 50 lakh tech wale, har ek ki apni feed, har minute 20 khabar: kitni likhai?**

**Arpan:** Do raaste. Twitter jaisa har user ki feed me push; ya khabar ek jagah likh do, sab wahin se padhein, kyunki Ravi aur Priya dono tech wale, iPhone 18 ki khabar dono ke liye same. Twitter me har ek ki follow list alag, news me category sabki same. Pehle seedha raasta (push) sochte, phir numbers dekh ke neeche aate: 100, 1000, 1 lakh log tak push aaram se; 50 lakh pe 10 crore, to Redis me ek parchi. Sab companiyan aise hi badalti.

*Technical me:* 50 lakh x 20 = 10 crore likhai / minute (har user push) vs 20 (category feed, ek key) (kadam 8).

**▸ Maan lo do chhotu ek hi Cricbuzz se wahi khabar, wahi link utha laaye**

**Arpan:** Worker dekhe: same link, same khabar. Link ko key bana lo; dono same to ek baar feed me, doosri phenk do.

*Technical me:* URL dedup (url UNIQUE / key) (kadam 3).

**▸ Maan lo har second ek khabar aaye, subah 50 lakh padhein: likhna zyada ya padhna? DB kab badle?**

**Arpan:** User ki taraf se padhna hi padhna (Netflix jaisa, wo daal nahi sakta), uske liye Redis. Hamari taraf likhna. Shuruaat 100 site, Postgres aaram se; Cassandra chalana mehnga. Site 5000-10,000 hon (NY, Russia, Australia ki khabar) aur likhai sach me bahut ho tab DynamoDB / Cassandra, data pe depend. Aur saal purani khabar (2022 ki Kohli century) koi nahi padhta: delete nahi, S3 me archive, DB se hatao.

*Technical me:* read-heavy (user) + Redis; 1 khabar / sec = roz ~86 hazaar, Postgres le leta; Cassandra tab jab likhai hazaron / sec (kadam 2d) · archival S3 (kadam 12).

```
API     GET  /feed                    -> bina login aam, login pe pasand ki
        GET  /feed?category=tech      -> ek category
        GET  /search?q=kohli          -> Elasticsearch se
        POST /signup                  -> account
        POST /me/categories           -> pasand ki category
```

---

## 1. Khabar aayegi kaise? (chhotu + dabba)

NDTV, Times, Cricbuzz jaisi 5000 site kabhi bhi khabar daalti hain. Ravi 9 baje khole to 8:55 wali "India ne match
jeeta" dikhe. Apna reporter nahi hai, to ek dabba rakh lete hain jo har jagah se khinchega. Maine apne ladke se bola:
chhotu, main in jagahon se news padhta hoon, saari khabar utha ke ek dabbe me daal de, main wahan se padh lunga.

**Asli naam:** chhotu = fetcher (har site se khabar khinchne wala), dabba = DB (Postgres; khabar ek row: title, url,
category, time; consistency chahiye, isliye SQL se shuru. FR me likhai bahut aaye (hazaron fetcher, har minute update) tab
Cassandra; dono saath bhi chal sakte).

```mermaid
flowchart TB
    S["5000 site: NDTV, Times, Cricbuzz"]:::card
    subgraph CH["CHHOTU<br/>(fetcher)"]
        C(["Saari khabar utha ke<br/>dabbe me daal de (fetcher)"]):::pill
    end
    D[("Dabba (DB)")]:::card
    R["Ravi: wahan se padh lunga"]:::good
    S --> C
    C --> D
    D --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Chhotu akela, chakkar 3 ghante (bahut chhotu + taiyaar parchi)

Chhotu akela, 5000 site, ek site pe 2 second, to ek chakkar 3 ghante. 8:55 wali khabar 11 baje pahunchi. To bahut
saare chhotu rakh lo. Aur khabar pehle se taiyaar rakho, ek chhoti parchi me, sab wahin se padh lein. Jaise akhbaar me
saari khabar ek saath aati hai, jo achha lage padh lo.

**Asli naam:** bahut chhotu = kai fetcher ek saath (parallel), chhoti parchi = Redis me taiyaar feed (sorted set, time
ke kram me, aakhri 500).

**Maan lo chhotu 7 ke paas 100 site thi, aur wo beech me mar gaya:** Ye Twitter ke worker / consumer 7 jaisa hai. Har chhotu thodi-thodi der me bolta rahe "main zinda hoon". Kuch der tak awaaz nahi aayi to main samajh jaata hoon chhotu 7 gaya, aur uski 100 site baaki chhotuon me baant deta hoon. Is tarah koi site bina dekhe nahi chhoot-ti.
**Asli naam:** "main zinda hoon" = heartbeat, "main site baant deta" = coordinator (chhotuon ko kaam baantne wala, load balancer nahi), kaam ka reassignment (lease khatam to doosra le).

**Maan lo chhotu 7 ka net 20 second atka, mara nahi tha, site turant chhotu 12 ko di, ab dono wahi 100 site utha rahe:**
ekdam se mat do, thodi der ruko, net aaya to chhotu 7 wapas. Nahi aaya to chhotu 12 aage chalaye, aur chhotu 7 laute to
wo dobara malik nahi, leader wali baat (purana leader wapas aaye to leader nahi banta).
**Asli naam:** lease / heartbeat timeout + fencing (naye malik ka bada number / epoch, purane ki baat nahi maani jaati).

**Maan lo koi site band / bahut dheemi:** har site ka fetch parallel, timeout + circuit breaker, peeche queue backlog jhele.
**Asli naam:** per-source timeout + circuit breaker.

**Aur neeche (site wapas aayi to):** Site 10 minute baad wapas aayi to ekdam poora load nahi daalna; pehle thodi-thodi request, chal gayi to dheere-dheere poora. Tab tak doosre source se khabar le aao.
**Asli naam:** circuit breaker half-open, dheere-dheere load badhao.

```mermaid
flowchart TB
    X["Chhotu akela: ek chakkar 3 ghante,<br/>8:55 wali 11 baje<br/>(fetcher)"]:::bad
    C["Bahut saare chhotu<br/>(kai fetcher)"]:::card
    D[("Dabba (DB)")]:::card
    subgraph CP["CHHOTI PARCHI, PEHLE SE TAIYAAR<br/>(Redis feed)"]
        P[("Akhbaar jaisi: sab yahin se padhein<br/>(Redis feed)")]:::pill
    end
    R["Ravi"]:::good
    X -.-> C
    C --> D
    C --> P
    R --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Ek khabar 40 baar (bada aadmi)

50 chhotu ho gaye. Ravi ki feed me ek khabar 40 baar: 2 chhotu ek hi Cricbuzz se laaye, 38 alag site se alag shabdon
me. To chhotu ke paas ek bada aadmi rakho: "ye dobara hai, hatao, pehle aa chuki". Par "India jeeta, Kohli ki century"
aur "Kohli ki shaandaar century, India jeeta" me shabd alag hain, hubahu wala check nahi pakdega. To wordings dekh lo:
dono me Kohli, century, India, jeeta hai, to same khabar, hata do; nahi to rakh lo.

**Asli naam:** bada aadmi = dedup, hubahu same = url UNIQUE + title ka hash, wordings dekh lo = near-duplicate check
(SimHash). Perfect nahi, trade-off maana (matlab se milana = ML, scope se bahar).

**Doosri baat:** paanch source pe ek khabar to ek hi laao; Bloom filter se repetition rokna, category tag.
**Asli naam:** Bloom filter (dedup), tags.

**Maan lo do chhotu wahi link laaye (Arpan, 5-Dec):** link hi key, dono same to ek baar feed me, doosri phenko.
**Asli naam:** URL dedup (url UNIQUE).

```mermaid
flowchart TB
    C["50 chhotu: ek khabar 40 baar<br/>(fetcher)"]:::bad
    subgraph BA["CHHOTU KE PAAS EK BADA AADMI<br/>(dedup)"]
        H(["Ye dobara hai, hatao<br/>(hubahu: hash)"]):::pill
        W(["Wordings dekh lo: Kohli, century,<br/>India, jeeta = same (near-duplicate)"]):::pill
    end
    D[("Dabba: khabar ek hi baar<br/>(DB)")]:::good
    C --> H
    H --> W
    W --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Bada aadmi akela, chhotu line me khade (Kafka + workers / consumers)

Bada aadmi akela, har khabar ko hafte ki 5 lakh khabron se milata, 1 minute ek khabar. Line lambi, 8:55 wali 10:30
pe. Chhotu ko faltu khada mat karo. Khabar Kafka me daalo (stadium wali kahani) aur chhotu apna kaam karta rahe.
Peeche workers / consumers dupe hata ke feed / DB / Redis me rakhte rahenge. Aur har dupe nahi hatega, kabhi aa jaayega, jaise
Instagram feed me bhi aata.

**Asli naam:** isme daal, chalta rahe = Kafka (chhotu = producer), peeche workers = consumer group, har dupe nahi
hatega = dedup best effort, trade-off maana. Laana aur likhna alag: ek site atki to baaki nahi rukti, dabba dheema to
chhotu nahi rukte, bheed line me khadi rehti, khoti nahi.

```mermaid
flowchart TB
    C["Chhotu: faltu khada mat kar,<br/>daal aur kaam karta reh (producer)"]:::card
    subgraph SK["STADIUM WALI KAHANI"]
        K[("Kafka")]:::pill
        W(["Peeche workers dupe hataate<br/>(consumer group)"]):::pill
    end
    D[("Dabba (DB)")]:::card
    P[("Parchi (Redis feed)")]:::card
    N["Har dupe nahi hatega,<br/>jaise Instagram feed"]:::card
    C --> K
    K --> W
    W --> D
    W --> P
    W -.-> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Ravi ko cricket, Priya ko tech, aur 9 baje 1 crore (category + manage karne wala banda)

Ravi ko cricket chahiye, Priya ko tech, par sabki ek parchi. Aur 9 baje 1 crore log ek saath. To khabar category ke
hisaab se baant do, jise jo pasand wahi do. 1 crore ke liye bahut saare server, aur ek banda jo sabko manage kare: tere
pe 10 load, tere pe 5, agli request tere paas.

**Asli naam:** category me baant = har khabar pe category, user ki pasand DB me, manage karne wala banda = load
balancer, server = stateless Feed Service (server kuch yaad nahi rakhta, parchi Redis me hai, to koi bhi server kisi ka
bhi kaam kar de).

**Maan lo Priya ne teen category chuni (tech, cricket, business), use EK feed chahiye:** teen alag parchi bekaar. Ek
parchi pe sabki pasand. Khabar aate hi shabdon ki list se thappa (tech / cricket / business; kabhi galat bhi lagega).
Khabar sabke liye ek hi, pasand dekh ke us category ki ek parchi se (har user ki alag feed nahi, kadam 8), app kholte hi turant; neeche
scroll pe aur load. Login hai to pasand ki, login nahi to aam khabar.
**Asli naam:** user preference store, keyword-based classification, category feed (kadam 8), pagination / infinite scroll,
logged-out default / trending feed.

**Aur neeche (chunav ke din sab ek hi khabar padh rahe):** Server badhao, aage LB. Yahan likhna kuch nahi, sab wahi result padh rahe, to primary pe hit bekaar, replica se padhwao.
**Asli naam:** read replica.
**Aur neeche (chhotu kya laaye):** Chhotu ko sirf pasand wali khabar nahi bolunga, wo saari laata; chhaantna peeche, phir pasand se feed.
**Asli naam:** fetcher pasand nahi dekhta, category baad me (ingest ke baad classification).

```mermaid
flowchart TB
    U["9 baje 1 crore log"]:::card
    subgraph MB["EK BANDA JO SABKO MANAGE KARE<br/>(load balancer)"]
        LB(["Tere pe 10 load, tere pe 5,<br/>agli request tere paas<br/>(load balancer)"]):::pill
    end
    F1["Server 1"]:::card
    F2["Server 2"]:::card
    P[("Category me baant do:<br/>Ravi cricket, Priya tech")]:::good
    U --> LB
    LB --> F1
    LB --> F2
    F1 --> P
    F2 --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style MB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Priya app kholti hai: site pe jaaye ya parchi se de? (pehli baar DB, phir parchi)

Priya app kholti hai. Chhotu site pe jaata hai ya parchi se deta hai? Parchi worker / consumer banata (chhotu sirf khabar Kafka me daalta, kadam 4). Naya banda aaya,
pehle din pasand poochi: tech. To pehli baar DB se laao (thoda time chalega) aur parchi me rakh do. Roz tech hi dekh
raha to wahi pehle se saamne rakho, pasand badle to DB se.

Aur jis site se khabar la rahe wo band ho to 5 sec, 10 sec baad dobara try; na khule to chhodo, baaki site chalti
rahengi.

**Asli naam:** pehli baar DB, phir parchi = cache-aside, 5 sec, 10 sec baad dobara = retry + backoff, ek site band =
baaki pe asar nahi.

**Aur neeche (parchi khaali aur lakhon log ek saath):** Sab DB pe nahi jaayenge: ek hi request DB jaaye, saari khabar la ke parchi me rakh de, baaki ruk ke parchi se le lein.
**Asli naam:** cache stampede -> single flight / lock.

```mermaid
flowchart TB
    P["Priya app kholti hai"]:::card
    subgraph DP["PEHLI BAAR DB, PHIR PARCHI<br/>(cache-aside)"]
        D[("Pehle din pasand: tech,<br/>DB se laao (thoda time)")]:::card
        R[("Parchi me rakh do: roz tech<br/>to wahi saamne<br/>(Redis feed)")]:::pill
    end
    S["Site band: 5 sec, 10 sec baad try,<br/>na khule to chhodo, baaki chalti"]:::card
    P --> D
    D --> R
    P --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Parchi 8 baje bani, 9:05 iPhone ki khabar (aate hi feed me + milaan)

Priya ki parchi 8 baje bani. 9:05 iPhone ki khabar DB me gayi. 9:10 Priya ko parchi se purani feed mili, iPhone nahi.
To nayi khabar aate hi tech walon ki feed me daal do. Aur milaan: har tech wale ki parchi me aaj ki badi khabar hai na?
Chhoot gayi to DB se le ke seedha feed me.

**Asli naam:** aate hi feed me = likhte waqt push, milaan = check job.

```mermaid
flowchart TB
    W["9:05 iPhone ki khabar"]:::card
    D[("Dabba (DB)")]:::card
    subgraph AH["AATE HI TECH WALON KI FEED ME"]
        P[("Tech parchi<br/>(Redis feed)")]:::pill
    end
    J(["Milaan: aaj ki badi khabar hai na?<br/>chhooti to DB se feed me (check job)"]):::pill
    W --> D
    W -- "aate hi" --> P
    J --> P
    J --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. 50 lakh tech wale, sabki alag parchi (ek tech parchi)

50 lakh tech wale, har ek ki apni parchi, har minute 20 khabar = 10 crore likhna, workers / consumers peeche. Worker / consumer pe faltu load
kyun? Sab tech wale hain, sabko same khabar; Tesla launch hua to sabke liye hai, aisa nahi Arpan ke liye hai Ravi ke
liye nahi. 50 lakh alag parchi bekaar. Saari tech khabar ek parchi me, app khule to wahin se.

**Asli naam:** ek tech parchi = category ka ek feed (har category ki ek key, ~20 key), likhna ek baar, padhte waqt user
ki pasand se. Har user ki alag feed (twitter jaisi fan-out) yahan faltu.

**Ek aur raasta (Arpan, 5-Dec):** pehle seedha raasta, har user ki feed me push (Twitter jaisa); 100 se 1 lakh log tak chalta. 50 lakh pe 50 lakh x 20 = 10 crore likhai har minute, tab ek parchi. Twitter me follow list har ek ki alag, news me category sabki ek.
**Asli naam:** fan-out on write (chhoti bheed) -> category feed (badi bheed).

```mermaid
flowchart TB
    X["50 lakh alag parchi:<br/>10 crore likhna, bekaar<br/>(Redis feed)"]:::bad
    W["Worker / consumer: ek baar likho"]:::card
    subgraph ET["SAARI TECH KHABAR EK PARCHI ME<br/>(category ka ek feed)"]
        T[("Tesla launch sabke liye")]:::pill
    end
    A["Arpan"]:::good
    R["Ravi"]:::good
    X -.-> W
    W --> T
    A --> T
    R --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style ET fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. iPhone launch, tech dabba 10 lakh / sec (dabbe badhao ya cricket dabbe me copy)

Tech parchi ek dabbe me. 9 baje iPhone launch, 10 lakh request / sec, dabba (maan lo) 1 lakh sambhalta. Cricket wale dabbe
khaali. Do tareeke: tech ke dabbe badha do, ya kal match nahi to cricket wale dabbon me bhi tech parchi daal do, aadhi
request wahan se. World Cup hota to cricket dabba chahiye tha. Teeno aapas me baant lo.

**Asli naam:** dabbe badha do = aur Redis node, par us pe bhi tech ki copy (ek key ek hi node pe rehti, akela node
load nahi baant-ta), cricket dabbe me tech ki copy = garam key (hot key) ki copies alag Redis node pe, load baant (app khud har copy me
likhta, isliye agla kadam quorum).

```mermaid
flowchart TB
    F["9 baje iPhone launch:<br/>10 lakh / sec, tech dabba 1 lakh<br/>(Redis node)"]:::bad
    subgraph DT["DO TAREEKE: TEENO AAPAS ME BAANT LO"]
        A[("Tech ke dabbe badha do<br/>(Redis node)")]:::pill
        B[("Cricket dabba (kal match nahi):<br/>isme bhi tech parchi")]:::pill
    end
    F --> A
    F --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 10. iPhone khabar sirf A me, refresh pe gayab (do me likho, do se padho)

Tech parchi 3 dabbon me. iPhone khabar sirf A me pahunchi. Priya ko A se dikhi, refresh pe B se gayi to gayab. To
garam khabar do-teen dabbon me daalo. A ke paas hai, B ke paas nahi, to B bhi rakhe. Do me likho, do se padho: A-B,
A-C, B-C, koi bhi do.

**Asli naam:** do me likho, do se padho = quorum, N=3, W=2, R=2 (W + R > N, isliye jo bhi do padho, kam se kam ek me
taaza). Redis copies khud ye nahi karti; app do me likhe aur do se padhe (Cassandra jaisa DB ye khud karta).

**Isi pe ek aur misaal (aunty aur teen bande):** Teen bande A, B, C. Khabar sirf A ko di, aunty B se poochh ke chali gayi, B ke paas thi hi nahi. A-B dono ko di to aunty C se poochh gayi. Isliye do me rakho, do se poocho: aunty kisi bhi do se poochhe, ek ke paas jawab zaroor.
**Asli naam:** quorum, 3 me W = 2, R = 2.

```mermaid
flowchart TB
    W["Garam khabar"]:::card
    subgraph TD["TECH PARCHI 3 DABBON ME<br/>(quorum)"]
        A[("Dabba A: hai<br/>(Redis node)")]:::good
        B[("Dabba B: hai<br/>(Redis node)")]:::good
        C[("Dabba C: abhi nahi<br/>(Redis node)")]:::card
    end
    P["Priya"]:::card
    W -- "do me likho" --> A
    W --> B
    P -- "do se padho" --> B
    P --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. Worker / consumer DB me likh ke mara, khabar kisi ko nahi dikhi (status)

Worker / consumer ne khabar DB me likhi, parchi me daalne se pehle mar gaya. Doosra worker / consumer DB me dekh ke dupe samjha, hata di.
Khabar kisi ko nahi dikhi. Gadbad parchi se pehle hui. DB se pehle mara to dikkat nahi, doosra daal dega, dupe check +
unique constraint hai. To ek status rakho: "DB me daali", "parchi me daali". Beech me gira to agla status dekh ke kaam
aage badha dega. Ek tarah ki logging.

**Asli naam:** status = khabar ka state (SAVED -> IN_FEED), agla worker / consumer adhoora kaam poora karta; DB se pehle gira to
url UNIQUE bacha leta; logging = outbox wali soch (outbox = DB ki table, kaam ke saath usi transaction me likhi).

```mermaid
flowchart TB
    W1["Worker / consumer ne DB me likhi,<br/>parchi se pehle mara<br/>(Redis feed)"]:::bad
    subgraph ST["EK STATUS RAKH (logging)"]
        D[("DB: khabar ki row,<br/>status = DB me daali / parchi me daali")]:::pill
    end
    W2["Agla worker / consumer status dekh ke<br/>kaam aage badhaye"]:::card
    P[("Parchi (Redis feed)")]:::good
    W1 --> D
    W2 --> D
    W2 -- "bacha kaam" --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style ST fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 12. 6 mahine, khabar table mota, purani koi nahi padhta (raddi: nikaal ke alag)

App ko 6 mahine ho gaye. Roz 5000 site se ~1 khabar / sec, photo ke saath. "Khabar" table mota, disk ka bill har mahine
badh raha, feed banate waqt itne bade table me chhaantna dheema. Par Ravi aur Priya 2-3 din se purani khabar kholte hi
nahi. Sabse pehle FR me tay karo ki purani khabar kab tak rahegi. Ghar me akhbaar jama hote, aaj ka padh liya to
dheere-dheere raddi, raddi me bech dete, ghar me nahi rakhte. Same yahan: purani khabar mote register se nikaalo, alag
rakh do. Shard / partition sense nahi banata: shard tab jab dono hisse ka data kaam me aa raha ho; jo khabar koi padhta
hi nahi, wo DB me padi rahe to matlab nahi.

**Asli naam:** FR me kab tak = data retention policy; raddi, register se nikaal ke alag = archival (purana data DB se hata
ke sasti jagah, jaise S3 / cold storage); jo data padha hi nahi jaata uska shard / partition bekaar.

Arpan (5-Dec round, bina poochhe): 2022 ki Kohli century kaun padh raha; delete nahi, S3 me archive.

```mermaid
flowchart TB
    X["6 mahine, khabar table mota:<br/>bill badha, feed dheemi"]:::bad
    subgraph RD["RADDI JAISA (FR me tay: kab tak)"]
        K(["Purani khabar mote register se nikaalo<br/>(DB, archival)"]):::pill
    end
    D[("Mota register: sirf taazi khabar<br/>(DB)")]:::good
    A[("Alag sasti jagah (archive, S3)")]:::card
    N["Shard / partition nahi:<br/>jo padha hi nahi jaata"]:::card
    X -.-> K
    K --> D
    K -- "purani" --> A
    K -.-> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style RD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 13. "Kohli century" pe 8 sec gola (search ka alag dabba)

Ravi ne search me "Kohli century" likha. Server mote register me 7 din ki lakhon khabron ki poori likhai me ek-ek karke
"Kohli" dhoondh raha, Ravi 8 second se gola dekh raha. To Elasticsearch add karo: wo apne aap me alag design hai, search
index bana ke khud dhoondh leta. Andar kaise kaam karta wo Elasticsearch jaane, uska design hum nahi bana rahe.

**Maan lo headline alag-alag shabdon me** ("Kohli ne century maari", "aaj Kohli ki shatakiya paari"): hamari company khabar
banati nahi, bahar se laati hai, sabki headline alag. Sabki jad nikaalo: Kohli century. 10 paper me 5 me wahi baat,
likhne ka andaaz alag; koi pooche "Kohli ki century?" to ye 5 paper de do.

**Maan lo khabar 9:00 pe register me gayi, feed me turant dikhi, par 9:00:20 ke search me nahi; 9:02 pe mili:** feed mote
register se banti, Elasticsearch alag dabba, us tak abhi baat pahunchi nahi. Do raaste: (1) dono ko sync me rakho, khabar
aaye to register me likho aur Elasticsearch me bhi bhar do; (2) feed turant, Elasticsearch peeche-peeche, search me kuch
second der (user 20 second ruk lega). Dono sahi; kitni der chalegi, FR me tay. Sync job fail ho to alert, failover ya
dobara bharo.

Ek aur raasta: pehle dono ko sync karo (30-40 sec), phir hi feed me dikhao, to search me bhi turant mile. Kaunsa, ye
requirement se: user kitne second ruk sakta.

**Asli naam:** Elasticsearch = alag search index (black box, PSP jaisa) (bana-banaya: AWS OpenSearch / Elastic Cloud; hum sirf sikhate kya aur kaise dhoondhna, Foundations 12); koi pooche to: har shabd ke saamne khabar ki list,
jaise kitaab ke peeche ka index ("Kohli" -> khabar 3, 7, 9), isliye poori likhai nahi padhni padti (inverted index); sabki jad = stemming / synonyms (analyzer); ek baat
ke 5 paper = clustering (kadam 3 jaisa); dono me ek saath = dual write; peeche-peeche = async indexing (eventual
consistency); sync fail = alert + reindex.

**Aur neeche (ES kya deta):** Worker khabar likhte hi ES ka index bhi update kare. Search pe ES sirf milti khabar ke number deta, poori khabar register ya parchi se.
**Asli naam:** ES doc id lautata, content DB / cache se, index async.

```mermaid
flowchart TB
    X["'Kohli century': register ki lakhon<br/>khabar me ek-ek, 8 sec gola"]:::bad
    K["Khabar aayi"]:::card
    D[("Mota register (Postgres): feed")]:::card
    subgraph ES["SEARCH KA ALAG DABBA<br/>(Elasticsearch)"]
        E[("Elasticsearch: index,<br/>sabki jad (Kohli century)")]:::pill
    end
    S["Ravi ka search: 5 paper ek saath"]:::good
    J["Peeche reh gaya: kuch second der<br/>(FR me tay); sync fail to alert"]:::good
    X -.-> E
    K --> D
    K -- "saath me / peeche-peeche" --> E
    E --> S
    E -.-> J
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style ES fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    SRC(["Khabar ke source<br/>(kai chhotu, Kafka)"]):::card --> W["Worker / consumer<br/>link se dupe hatao"]:::card
    W --> DB[("DB (sach, sirf taazi)")]:::card
    W --> R[("Category ki parchi (Redis)<br/>garam ho to 2-3 dabbe")]:::pill
    W --> ES[("Elasticsearch (search)")]:::pill
    DB -. "purani" .-> AR[("Archive (S3)")]:::card
    U(["User<br/>naya = sab mila ke feed"]):::pill --> LB["LB"]:::card --> S["Server"]:::card
    S --> R
    S -. "pehli baar" .-> DB
    S -- "search" --> ES
    R --> F(["Feed"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [NEWS_HAND_NOTES.md](NEWS_HAND_NOTES.md)

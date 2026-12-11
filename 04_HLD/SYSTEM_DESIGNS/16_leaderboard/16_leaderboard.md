# Leaderboard: 1 crore khiladi, ek line ki kahani

Ek game hai, 1 crore khiladi, aur har match ke baad kisi ka score badalta hai. Roz ke match ke alawa game me LeetCode
jaisa contest bhi hota hai (sab ek saath shuru, 5 level / sawaal, contest ki apni rank). Screen pe teen cheez chahiye: top 10
abhi ke abhi, "tera rank 4,52,318", aur tere aage ke 5 aur peeche ke 5 khiladi. Kaam: ye sab bina 1 crore sort kiye,
aur har second hazaaron match khatam hon tab bhi.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +-----------------+        +------------------------------+
   |  User (app)     | -----> |  CDN: HTML / static file     |
   |  contest diya   |        |  (duniya bhar ka, paas se)   |
   +-----------------+        +------------------------------+
            |
            v
   +-----------------+
   |       LB        |
   +-----------------+
            |
            v
   +-----------------+
   |  App server     |
   |  (bahut saare)  |
   +-----------------+
            |
            v
   +-----------------+        +-----------------+
   |  Local cache    | -----> |     Redis       |
   +-----------------+        +-----------------+
                                       |
                                       v
                        +------------------------------+       +--------------+
                        |  DB: AWS RDS, Postgres (SQL) | ----> |  DB replica  |
                        |  user id, naam, score,       |       +--------------+
                        |  kaunsa contest              |
                        +------------------------------+
   DB: row wala consistent data, JSON jaisa kuch nahi, isliye SQL / Postgres

saath me:
  · aam din 1-2 Redis kaafi; bheed 100 guna ho to region / ginti ke dabbe (kadam 3, 6d)
  · match khatam (+50, match id) --> server --> Redis sorted set (apne aap sort) --clone--> replica, DB sach
  · desh / region ke dabbe (India / US / Europe), andar ginti se; ant me merge karke thappa
  · chhotu mila ke world board (scatter-gather)
  · aaj / hafta / all-time = teen alag dabbe (key me tareekh)
  · referee board = snapshot job

 1   1 crore sort kiye bina top 10 + rank        ->  apne aap sort wala dabba, ulta padho (Redis sorted set, log N)
 1b  SQL me score pe index laga do               ->  rank = ginna, har likhai pe index badle; write-heavy, sorted set
 2   Ravi, Priya dono 9800                       ->  pehle score, barabar to time, ek number me (composite score)
 2b  time joda to Priya upar?                    ->  pehle wale ka hissa bada ya ulta (reverse); number sirf misaal
 3   lakhon update ek Redis pe                   ->  region se baanto, chhotu mila ke top 10 (shard, scatter-gather)
 3b  kitne Redis, top 10 kaise jude              ->  1-2 Redis kaafi; region dabbe, har ek ka top 10 (merge k, heap)
 3c  match ka +50 do baar                        ->  match id se ek baar (idempotency)
 3d  parchi kho gayi, dobara aayi                ->  user id + contest id UNIQUE, dobara wali phaado
 3e  server atka                                 ->  parchi pe likh, baad me bhejo (outbox) + retry, wahi ID
 3f  parchi likhne se pehle gira                 ->  score + parchi ek transaction (dono ya koi nahi)
 4   India me 3,000, duniya ka rank              ->  har line me mere upar kitne, jodo +1; poora board = snapshot job
 4b  world rank turant kyun nahi                 ->  pehle andaze wali rank, khatam ke 5-10 min baad theek (eventual)
 5   raat 12 baje aaj wala khaali                ->  key me tareekh, kal wala side me; aaj / hafta / all-time alag
 5b  ek-ek ka score zero karna                   ->  naya key ya aate hi overwrite, sabko ek saath nahi (lazy reset)
 5c  game nahi, contest ho to                    ->  contest id se board, purana DB me; mahina = sab contest ka jod
 5d  11:59:58 ka match, score 12:00:02 pe        ->  parchi pe khatam hone ka waqt, usi din ka register (event time)
 5e  aakhri sawaal pe server gira                ->  parchi se baad me (outbox); bheed me Kafka, worker uthaye
 5f  contest raat 11 shuru, 1-3 khatam           ->  shuru ki tareekh ka contest, duniya bhar ka ek time zone UTC
 6   mere aage-peeche ke 5, alag dabbon me       ->  apne score ke aas-paas scan, sab mila ke sort (score range)
 6b  kis dabbe me dekhun                         ->  beech me andaze wali rank (world board, 4b); thappa ant me (6d)
 6c  world contest me aage-peeche 5 + 5          ->  poora world board: UTC, sawaal, waqt, ms, naam; apne aap dikhe
 6d  chalte contest me aage-peeche 10            ->  dabbe desh + GINTI se (rank se nahi), ant me rank ka thappa; galat jawab bhi gine
 6e  bahut bada contest aur tez                  ->  A > C; sign-up se pata kitne, desh + ginti se dabbe (shehar nahi)
 6f  har region se range maango                  ->  chalega, par har user pe bhaari, isliye ek world board
 6g  10 lakh me meri 5,000 kaise mile            ->  contest khatam pe thappa, tab seedha; beech me andaze wali rank (4b)
 7   Redis gira                                  ->  clone, clone, teeno gaye to DB se bharo (replica, DB sach)
 7b  kitni copy rakhein                          ->  job Redis se DB me likhe; pakka chahiye to parchi + 2-3 copy
```

Arpan: Score update FR hai. Top 10 FR nahi ho sakta, scoreboard aise kaam nahi karta: poochho top 10, 50 ya 100. "Mere aage-peeche ke 5" FR nahi, board sabke hisaab se banta, ye kisi ek user ka hai. Aaj / hafta / all-time, UTC, world ya India ka board: ye sab FR se pehle sawaal hain, pehle requirement clear kar lo, phir uske hisaab se FR me daalo. Score barabar to pehle wala upar = NFR. Rank milli second, score kuch second, Redis gira: inka yahan matlab nahi; asli rank to contest khatam hone ke baad hi pata chalti, beech me thodi purani chalegi.
Technical me: pehle sawaal = scope / requirement clarification, FR = score update + scoreboard, NFR = tie-break + eventual consistency (contest ke beech).
Arpan (FR pakka): Top 10 FR nahi ho sakta; LeetCode me top 10 / top 15 jaisa koi feature nahi, wo rank pe chalta, top 10 pe koi inaam nahi. Top 10 feature to top 11, top 100 bhi feature, iska matlab nahi. Feature = scoreboard: sab usi board pe dikhte, apni rank bhi usi me.
Technical me: FR = score update + scoreboard (har user usi board me apni rank dekhe); "top kitne dikhane" sirf pehle sawaal (a), FR nahi.

**Pehla sawaal (round me) (Arpan):**
```
Pehla sawaal: world stage ya India?
Koi India nahi bolega, world hi hoga, to time zone UTC.
"Arpan ke upar ke 5, neeche ke 5" sawaal nahi banta; hum Arpan ya kisi ek ki nazar se nahi dekh rahe,
  LeetCode bhi aise nahi dekhta, board sabke score se banta, sab upar dekhte, apna bhi usi me aa jaata,
  design bhi us hisaab se nahi banta.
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

Leaderboard pe chala ke:
```
FR   match khatam, score update · scoreboard: sab ek board pe, har user apni rank dekhe
NFR  S  1 crore khiladi (game), har second hazaaron match khatam; contest me ~40-50 hazaar; dekhne wale usse zyada
     C  score barabar to jo us score pe pehle pahuncha (waqt se) wo upar (contest me: pehle khatam wala, phir milli second, phir naam) · ek match ka score ek hi baar jude (match id)
     A  A > C: board thodi der purana chalega, asli rank contest khatam hone ke baad
     L  board / rank jaldi dikhe
```

Pehle sawaal (jawab se FR badle): top kitne? (10 / 50 / 100) · board kiska: har contest, mahina, all-time? (kadam 5, 5b) · duniya ka ya India ka? (kadam 3, 4, 6c) · contest ka waqt kis time zone me (UTC)? (kadam 5f, 6c)

```
Numbers 1 crore khiladi (game) · har second hazaaron match -> likhai bahut · contest hafte me 2 (weekly, bi-weekly), ek me ~40-50 hazaar (LeetCode asal me ~42 hazaar) · board dekhne wale usse bhi zyada
        -> har baar 1 crore sort / ginti nahi chal sakti
API     (Arpan: "API ki aisi koi zaroori baat nahi")
        GET  contests                 -> kaunse contest hain (weekly, biweekly)
        POST submit                   -> ek sawaal submit, uska score                  (FR score update)
        POST contest submit           -> poora contest submit
        GET  world board / world rank -> board aur apni rank                          (FR board)
```

---

## 1. 1 crore sort kiye bina top 10 aur rank (apne aap sort wala dabba)

SQL me top 10 ke liye har baar `ORDER BY score DESC LIMIT 10`, jabki score har second lakhon baar badal rahe. Aur mera
rank = "kitne log mere se upar", to har baar 1 crore row gino. To ek aisa dabba rakho jisme khiladi aur score daalte
jao, aur wo apne aap sort karke rakhe. Top 10 chahiye to upar se 10 utha lo, rank chahiye to wo seedha bata de ki tu
kaunse number pe khada hai. Ye priority queue jaisa hi hai, bas wahan sirf upar wala pakka hota (parent-child), yahan
poori line sorted hai.

**Asli naam:** apne aap sort wala dabba = Redis sorted set. Score daalna / badalna (kadam 2 ke baad poora naya pack kiya number likho, sirf +50 jodna nahi, kyunki time wala hissa bhi badalna hai), top 10,
mera rank teeno log N: 1 crore me ~24 kadam.
(Redis khud chhote se bade ke kram me rakhta; leaderboard me ulta (reverse) padhte, bade se chhote, taaki sabse zyada score upar.)

**Maan lo kisi ne kaha Redis kyun, SQL index laga do:** score pe SQL index lagaya to top 10 turant, par rank ke liye har block me jaake
"mere upar kitne" gin-na padta, 1 crore me time badhta. Aur score har second badal raha, to har likhai pe index bhi
badlega; jahan likhai zyada wahan index ka utna fayda nahi. Isliye sorted set, jo andar hi sort rakhta.
**Asli naam:** index se bhi count scan, write-heavy pe index ka bojh, isliye Redis sorted set (log N).

**Isi Maan lo ka doosra jawab:** contest me log dheere-dheere aate (3, 10, 100, 1000); Postgres ko har baar "ab 100 sort
kar, ab 2000" bolo to thak jaata, isliye tez sort karne wala dabba.

```mermaid
flowchart TB
    X["SQL: har baar 1 crore row sort,<br/>rank ke liye 1 crore gino"]:::bad
    M["Match khatam: khiladi + score"]:::card
    subgraph SD["APNE AAP SORT WALA DABBA<br/>(Redis sorted set)"]
        Z[("Poori line sorted<br/>(Redis sorted set)")]:::pill
    end
    T["Top 10: 0 se 9 utha lo"]:::good
    R["Tera rank: seedha bata de"]:::good
    X -.-> Z
    M --> Z
    Z --> T
    Z --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Ravi aur Priya dono 9800 (score phir time, ek number me)

LeetCode jaisa: score barabar ho to jisne pehle banaya, chahe 0.01 milli second pehle, wo upar. Pehle score dekho,
same ho to time, jaise streams me thenComparing (Ravi pehle khatam to Ravi upar, Priya ek second bhi late to neeche).
Par dabba har khiladi ke saath sirf EK number rakhta hai. To dono
cheez ek number me pack karo: aage ka hissa score, point ke baad ka hissa time, aur jo pehle aaya uska ye hissa bada.

```
Ravi   9800, 10:00 pe  ->  9800.95
Priya  9800, 10:05 pe  ->  9800.90      line: Ravi -> Priya
```

**Asli naam:** composite score (score + earlier-time fraction). Score pehle tolta, fraction sirf barabari pe.
Time na jodo to barabar score pe Redis khud member naam ke alphabet (lexicographic) se kram lagata, pehle pahuncha wala nahi; isliye time jodte hain.

**Maan lo pooche:** time ka number jodo to baad wale ka bada: Ravi 10:00 = 9805, Priya 10:05 = 9805.15,
board pe sabse zyada score upar chahiye to Priya upar? Arpan: Ravi upar hi aayega; number sirf misaal tha. Redis 1, 2, 3 (chhota upar)
rakhta, jo upar chahiye us hisaab se reverse karke padho; jodo, ghatao ya reverse, andar ki baat. **Asli naam:** pehle aaye ka hissa bada (ya time ulta karke jodo) = composite score; misaal ka number sirf misaal.

```mermaid
flowchart TB
    X["Ravi 9800, Priya 9800:<br/>dabba ek hi number rakhta, kaun upar?<br/>(sorted set)"]:::bad
    subgraph EK["DONO CHEEZ EK NUMBER ME"]
        F(["Aage score, point ke baad time<br/>(jo pehle aaya uska bada)"]):::pill
    end
    R["Ravi 10:00 -> 9800.95"]:::card
    P["Priya 10:05 -> 9800.90"]:::card
    L["Line: Ravi upar, phir Priya"]:::good
    X -.-> F
    F --> R
    F --> P
    R --> L
    P --> L
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. (Maan lo bheed 100 guna) Har second lakhon update ek Redis pe (baant do, phir milao)

Saare score ek hi Redis pe ja rahe, wo dab gaya. Ek Redis kyun? Baant do, jaise region ke hisaab se: India ke, Europe
ke, aise 10 line. Top 10 ke liye har line se uske top 10 lo, aur ek chhotu ko do: "ye sab mila ke sort kar aur badi
screen pe laga de". 10 line ke top 10 = 100 log, unme se sabka top 10. Sab badi screen dekhein, har dekhne wala 10
dabbe na khatkhataye.

**Asli naam:** baantna = shard (har khiladi ek hi dabbe me), har dabbe se le ke milana = scatter-gather, chhotu =
aggregator, badi screen = global top 10 ka cache.

**Aur neeche (kitne Redis, kaunse region, top 10 kaise jude):** contest me ~40-50 hazaar register aur aate, 1-2 Redis kaafi; region se baanto: EU, USA + Canada,
Russia + Belarus, India, Australia + NZ; India bada to aur baanto. Top 10: har dabbe se 10, 5 dabbe = 50, unme se top 10
(5 priority queue jaisa). **Asli naam:** shard, scatter-gather, merge k sorted (heap).

**Maan lo match ka +50 retry se do baar pahuncha:** Match id hi key: is match ka score pehle jud chuka to dobara mat jodo. +100 nahi, +50.
**Asli naam:** idempotency key (wahi ID dobara aaye to chhodo).

**Aur neeche (parchi pe kya likha, dobara aayi to):** Parchi pe likho "Ravi, contest 003, +40". Parchi raste me kho gayi, server ne dobara bheji, phir purani bhi ghoom ke pahunchi, to dekho Ravi ka contest 003 wala score lag chuka, us parchi ko phaad ke phenk do.
**Asli naam:** idempotency key = user id + contest id (har sawaal alag submit ho to + sawaal id) (UNIQUE).

**Isi Maan lo me aur neeche (server atka to? parchi pe likh lo):** sawaal ki ID saath bhejo; server atka to parchi pe likh ke baad me bhejo; retry me wahi ID to dobara nahi
judega. **Asli naam:** idempotency key + outbox (DB ki table, relay baad me bheje) / retry.

**Maan lo server parchi pe likhne se pehle hi gira:** score aur parchi ek hi transaction me, dono ya koi nahi.
**Asli naam:** score + outbox (hamare DB ki table) ek DB transaction me (atomic).

```mermaid
flowchart TB
    X["Saare score ek Redis pe: dab gaya"]:::bad
    subgraph BD["BAANT DO (region ke hisaab se 10 line)"]
        I[("India: top 10")]:::card
        E[("Europe: top 10")]:::card
        N[("... baaki 8 line")]:::card
    end
    C(["Chhotu: sab mila ke sort kar<br/>(100 me se top 10)"]):::pill
    B["Badi screen: global top 10"]:::good
    X -.-> BD
    I --> C
    E --> C
    N --> C
    C --> B
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. India me 3,000 pe hoon, duniya ka rank chahiye (race wala aur referee wala)

Do nazar hain. Race me bhaagne wala sirf apne aage wale dekhta, peeche wale nahi: mera rank = har line me mere upar
kitne log, sab jodo, +1. Sabko ek line me khada nahi karna padta, har dabba bas ginti batata hai: India me 3,000 upar,
Europe me 1,20,000 upar, ... jodo, rank nikal aaya. Referee sabko dekhta, ek ko nahi: poora 1 crore ka scoreboard =
chhotu ka kaam, har kuch minute me sab dabbe mila ke ek bada board. Referee ke liye thoda purana chalega.

**Asli naam:** mera rank = har shard se count (mere score se upar, `ZCOUNT`), jod ke +1. Poora board = background job
jo snapshot banata.

**Aur neeche (world rank turant kyun nahi niklegi):** world rank ekdum nahi niklegi; pehle andaze wali (maan lo 5000), jaise-jaise US, EU wale khatam karte,
board pe judte, rank hilti, sab khatam hone ke 5-10 minute baad theek. Board sabka banta, kisi ek ka nahi.
**Asli naam:** estimated rank, aggregator, eventual consistency.

```mermaid
flowchart TB
    A["Main India me 3,000 pe:<br/>duniya ka rank?"]:::card
    subgraph RW["RACE WALA: SIRF APNE AAGE WALE"]
        I[("India: mere upar 3,000")]:::card
        E[("Europe: mere upar kitne")]:::card
        N[("... har line")]:::card
    end
    R(["Sab jodo + 1 = mera rank"]):::pill
    F["Referee wala poora board: chhotu,<br/>har kuch minute (thoda purana chalega)"]:::card
    A --> I
    A --> E
    A --> N
    I --> R
    E --> R
    N --> R
    F -.-> RW
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style RW fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Aaj, is hafte, all-time; raat 12 baje aaj wala khaali (alag register)

Teeno board ka kram alag: aaj koi aur upar, hafte me koi aur, all-time me koi aur. Alag se sort nahi chalana: match
jeeta to score ek saath teeno dabbon me jod do, teeno khud khisaka denge. Raat 12 baje 1 crore ka score ek-ek karke
zero karne ka koi matlab nahi (aaj 20 lakh khele to 80 lakh ko chhuna padta). To har din ka alag register: naya din,
naya register, aur kal wala register side me rakh do, phekna nahi (history).

```
Arpan +50 -> board:5-Nov +50 · board:week-45 +50 · board:all-time +50
board:4-Nov  -> live se hata, history me (dekhna ho to wahi register khol do)
```

**Asli naam:** alag register = key me tareekh / hafta (time-bucketed key), side me rakhna = purana dabba live Redis se TTL se hat sakta, par board history me (DB / sasti jagah) rehta.

**Isi pe ek aur misaal (bank ki nayi kitaab):** Jaise bank me roz ka hisaab nayi kitaab me likhte aur bhari kitaab phenkte nahi, waise kal ka register side me rakh do, aaj naye pe likho.
**Asli naam:** har din ki alag key, purani itihaas ke liye.

**Isi pe ek aur raasta (alag register ki jagah seedha overwrite):** mita mat, overwrite; aaj nahi aaya to 0; ya naya register, purana discard.
**Asli naam:** reset = naya key (din ki tareekh se) ya agla score aate hi overwrite; 80 lakh ko ek-ek zero karna nahi; discard = live Redis se hatao, history DB me.

**Isi pe ek aur misaal (class ke 10 bachche):** Class me 10 bachche, kal sabke 10 the. Aaj test me kisi ke 10 aaye to usi waqt pichhla 10 minus karo, aaj ka 10 plus. Aisa nahi ki pehle saare bachchon ko line me laga ke zero karun, phir class me bithaun.
**Asli naam:** lazy reset, sabko ek saath zero nahi.

**Aur neeche (game nahi, contest ho to board kaise):** contest 437 ka board alag, DB me pada; agla Sunday 438 naya. UI pe link: "437 ki rank
yahan, 438 me register yahan". Mahine ka board = har contest ka score jod ke formula se rank; contest nahi diya to +0.
**Asli naam:** key me contest id, purana = history, mahina = sab contest ka jod (aggregate).

**Maan lo Priya aaj khelti hi nahi:** agar requirement hai ki naam dikhe to 0 ke saath dikha do, nahi hai to wo aaj
ke register me hi nahi.
**Asli naam:** FR ka faisla; aaj ke key me na ho = score 0.

**Maan lo Ravi ka match 11:59:58 pe khatam, score 12:00:02 pe pahuncha, server ne 9 Nov ke register me daal diya:** LeetCode jaisa: Arpan ne contest diya, main parchi pe sab likh deta hoon: contest 137, Arpan ki rank, aur kis waqt khatam hua. Request server tak late aayi to koi baat nahi, parchi me sab likha hai: ye is din ka contest tha, itne baje khatam hua, to usi din ke register me daalo. Jo register kar ke aaye nahi, unka 0. Beech me LeetCode crash bhi ho jaaye to parchi hamare paas hai, wapas aate hi mote register me daal do. Purana register phekna nahi, side me rakh do; Ravi ko 7 Nov ka dekhna hai to wahi register khol ke dikha do. Agar Ravi aaj ka (10 tarikh ka) board khol ke baitha hai, to UI pe saaf likh do "ye 10 tarikh ka contest hai, kal wale ka result is link pe".
**Asli naam:** "parchi pe contest id + khatam hone ka waqt" = event time, "usi din ke register me" = event time se bucket (pahunchne ke waqt se nahi), "purana register side me" = har din ka board history me rakho (discard nahi). "register kar ke aaye nahi" = contest ka sign-up; "mota register" = DB (kadam 7, score pehle DB me).

**Isi Maan lo me aur neeche (contest ka aakhri sawaal 12:59:59, server gira to):** parchi pe submit ka waqt likh lo; server gira to wapas aate hi parchi se
bhejo, ya doosre server pe. Bahut bheed ho to beech me Kafka, worker ek-ek karke uthaye (Kafka disk pe rakhta); itna data na ho
to Kafka ka matlab nahi. **Asli naam:** event time, parchi = outbox (DB ki table), Kafka = buffer / queue.

**Maan lo contest 11 baje shuru, 1-3 baje khatam:** contest ka din = shuru wala din (9 tareekh). Leaderboard duniya bhar ke
online contest ka, to ek hi time zone UTC, IST / Europe alag-alag nahi.
**Asli naam:** contest date = start date, ek time zone.

```mermaid
flowchart TB
    X["Raat 12 baje 1 crore score<br/>ek-ek zero karna"]:::bad
    M["Arpan ka match: +50"]:::card
    subgraph AL["HAR BOARD KA ALAG REGISTER<br/>(naya key)"]
        A[("board:5-Nov")]:::pill
        W[("board:week-45")]:::pill
        T[("board:all-time")]:::pill
    end
    H[("Kal ka register: history me,<br/>phenko nahi<br/>(key)")]:::card
    G["Naya din = naya register,<br/>zero karne ki zaroorat nahi<br/>(naya key)"]:::good
    X -.-> AL
    M --> A
    M --> W
    M --> T
    A -. "din khatam" .-> H
    AL --> G
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Mere aage ke 5, peeche ke 5 (bheed me aas-paas scan, paas ka petrol pump)

Main 4,52,318 pe hoon, top 10 me kabhi nahi aaunga, to screen mere aas-paas wale dikhaye. Par wo alag dabbon me baithe:
Kenji Japan me, Sara Europe me, India wale dabbe me sirf Rohit, Meera, Aditi. Mera score 5200, to mujhe 10,000 wale se
kya lena-dena. Bheed me main apne aas-paas scan karta, poori bheed nahi dekhta: har dabbe se sirf 5200 ke aas-paas
wale maango, 4000 aur 6000 wale nahi. Jaise highway pe gaadi 300-350 km jaayegi to petrol pump usi area me dhoondhta hoon. Sab dabbon
se aaye log mila ke sort, mere upar ke 5 aur neeche ke 5. (Yahi soch cache kadam 4 me: key ring pe paas ke dabbe me.)

**Asli naam:** har shard se score range query (mere score ke thoda upar aur neeche, `ZRANGE BYSCORE REV`), merge, 5 + 5.

**Isi pe ek aur raasta (shehar ke dabbe, pehle poochho kis dabbe me):** 1 crore ko ek saath rank karna mushkil hai, to shard me baant do: New York, California, Bangalore, Mumbai, Delhi. Mujhe 5200 ke aas-paas wale chahiye to pehle India wale se poochho 5000 wale kis dabbe me hain. Wo bolega Bangalore aur Mumbai, to sirf un dono me dekho.
**Asli naam:** shard map / router, score range sirf milte shard pe.
**Ab (11-Dec):** dabbe ginti se hain, rank / score range se nahi; contest ke beech "5000 wala kahan" koi ek dabba nahi bata sakta; contest ke beech andaze wali rank (world board / 4b), thappa ant me (6d); khatam ke baad thappa lag gaya to seedha.

**Khiladi alag region me (Arpan):** FR ke hisaab se poora world board se (neeche wala "Maan lo dabbe region ke hisaab se"); leaderboard ki
nazar se sochna, sirf Arpan ki nahi.

```mermaid
flowchart TB
    A["Mera score 5200"]:::card
    subgraph AS["BHEED ME APNE AAS-PAAS SCAN"]
        I[("India: 5200 ke aas-paas<br/>Rohit, Meera, Aditi")]:::pill
        J[("Japan: Kenji")]:::pill
        E[("Europe: Sara")]:::pill
    end
    X["4000 aur 6000 wale: lena-dena nahi"]:::card
    S5["Mila ke sort: aage ke 5,<br/>peeche ke 5"]:::good
    A --> I
    A --> J
    A --> E
    A -.-> X
    I --> S5
    J --> S5
    E --> S5
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AS fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Maan lo dabbe region ke hisaab se (India, US, Europe), is Sunday ke world contest me 50 hazaar me Arpan ki rank 25,000 (game wali 4,52,318 alag), world me upar ke 5 aur neeche ke 5:**
Jaisa FR me tay kiya, kaam **poora world leaderboard** banana hai; Arpan ke aas-paas wale isi board ka hissa. Contest duniya bhar
me online (India, US, Europe), sabka waqt ek time zone, UTC. Bada bhai sab region ka result likhe. Pehle gino kisne kitne sawaal kiye: 5 me se
paanchon wale (50,000 me 20,000) pehle, unki rank pehle; baaki 30,000 baad me alag. Ek jitne sawaal walon me UTC me pehle khatam
wala upar, barabar to milli second, wo bhi barabar to naam. Result aate jaayein, line me judte jaayein; rank dheere-dheere theek
(Arpan ko thodi der 5,000, phir 50,000). Har baar region se "aas-paas" maangna bhaari, isliye ek board.
Arpan ke upar ke 5 / neeche ke 5 seedha tay nahi hote, time se hote: ranking upar se dheere-dheere tay hoti, thodi der galat dikhe to farak
nahi (LeetCode bhi time poora hone pe theek karta). Happy New Year film ka board: jab tak time poora nahi Team India neeche, result aate-aate
upar. Rassi jaisa: chhoti baandhi, phir badi, dheere-dheere apne aap lambi.
**Contest me aage-peeche (Arpan):** contest chal raha ho to "aage ke 5, peeche ke 5" ka alag feature ka matlab nahi; rank hilti rahegi,
ye sabko pata. Contest poora hua to board bana, usme upar-neeche wale apne aap. (Game alag: chalta rehta, wahan aage-peeche har waqt, kadam 6.)
*(6d / 6e: maan lo contest bahut bada, interviewer scale badhaye. Aam contest ~40-50 hazaar = 1-2 Redis kaafi, kadam 3b.)*

(Pehle wala jawab, 13-Nov) Chalte contest me Arpan ne khatam kiya to bhi dikhana ho: dabbe rank ki range se baanto (Bangalore wale bachchon ki rank 10,000 range pe,
Mumbai 50,000, Delhi 5,000; ek dabbe me kai range ho sakti). Har desh ka coordinator har dabbe pe thappa lagata ki isme kahan se kahan tak; US, Europe same. Arpan 5200 ke
aas-paas, to seedha Delhi, New York, Stockholm wale dabbe; Bangalore, Mumbai ko poochha bhi nahi. Wahan se upar ke 10, neeche ke 10, Arpan beech me.
Ye andaze wali rank, galat hogi; rank sirf time se nahi, galat jawab / retry bhi ginte (pehle khatam par 3 galat < 1 minute baad bina galti).
Sabka khatam hote-hote rank theek, asli rank contest poora hone pe.
**Asli naam:** range partitioning (score range pe shard), coordinator = shard map / router, sirf matching shard pe range query, estimated rank, penalty (LeetCode: har galat submission pe 5 minute).

**Ek aur jawab (Arpan, 11-Dec scene-mock: Arpan contest ke beech 4,500 se 900 pe aaya, Delhi ka dabba "4,000-5,000" likha):** Shehar ke andar baantna ajeeb hai; desh se baanto: India alag, USA alag. India me maan lo 30 lakh aaye, ek saath 30 lakh ki rank banana mushkil, to dabbe rank se nahi, GINTI (capacity) se baanto: 10-10 lakh ke dabbe, unke andar 5-5 lakh, phir 2.5 lakh. LeetCode ko pata nahi kaun pehla aayega, rank beech me badalti (10,000 wala 1-2 sawaal kar ke 900 pe), isliye dabbe pe rank ka thappa mat lagao, warna galat dabbe me pada rahega. Contest khatam: har dabba apni rank banaye, phir sab jod ke thappa; ek baar ban gayi to badlegi nahi.
**Asli naam:** shard by region + capacity (hash / ginti se, score se nahi), contest ke beech estimated rank, ant me shards ko merge karke final rank.
**Aur tez (Arpan):** chalte contest me availability zyada, consistency kam (sahi rank waise bhi ant me). Sign-up pehle hota, to pehle se pata India 50,000,
US 30,000, Europe 20,000: usi hisaab se jagah baant do (ye rank nahi, bas baantna, jaise URL me server ko counter ki range). Desh ke andar IP se shehar, har desh ka
coordinator; ek dabbe pe kai thappe ho sakte. Query 1 crore nahi dekhti. Asli rank world board pe.
**Asli naam:** AP + eventual consistency, capacity planning / pre-partition (sign-up count se), jagah ke hisaab se baantna (geo partitioning; shehar IP / profile se), shard map me har shard ki kai score range, partition key != rank (rank global board pe).
**Ab (11-Dec):** shehar / IP se nahi, desh se baanto, desh ke andar GINTI se dabbe (10 lakh -> 5 lakh -> 2.5 lakh), kadam 6d. Kai thappe / range se apna dabba bhi contest ke beech nahi; thappa ant me (6d).

**Isi pe ek aur raasta (har region se range maango):** Ek raasta: bada bhai har region (India, US, Europe) se poochhe, "Arpan 50,000 pe hai, tere paas 49,500 se 50,500 me kaun hai?" Jiske paas upar wale hain wo upar wale de, jiske paas neeche wale wo neeche wale, sab mila ke Arpan ki screen pe. Par har user ke liye har baar har region se maangna bhaari, isliye doosra raasta behtar: ek world board, rank dheere-dheere theek ho.
**Asli naam:** har shard pe range query + merge (scatter-gather); har request pe sab shard = bhaari, isliye global aggregator behtar.

**Aur neeche (range se baantne ka matlab saaf):** India se 10 lakh log, meri rank 5,000 dekhni hai to 10 lakh me kahan dhoondhoge.
Dabbe score ki range se, naam bas shehar ke gole jaise (Delhi, Mumbai, Bangalore, Chennai, Gujarat). Har dabbe pe range ka
thappa: Delhi pe 4,000 se 5,000, to seedha Delhi ke dabbe pe; Bangalore, Mumbai se lena-dena nahi.
**Asli naam:** range partitioning (score range pe shard, naam sirf pehchaan), shard map (kis shard me kaunsi range), query sirf us ek shard pe.
**Ab (11-Dec):** "range ka thappa, seedha Delhi wala dabba" contest ke beech nahi chalta, rank badalti rehti; beech me andaze wali rank (world board / 4b); contest khatam hone par har dabba rank banaye, jod ke thappa, tab seedha (kadam 6d).
Bolne ki line: "FR ke hisaab se poora world board. Ek time zone (UTC). Pehle sawaal gino, paanchon wale pehle; ek jitne sawaal me jo pehle
khatam kare wo upar, phir milli second, phir naam. Result aate jaayein, board banta jaaye, rank thodi der me theek."
**Asli naam:** global leaderboard (aggregator, sab region mila ke ek sorted board), sort key = solved desc, finish time asc, ms, naam (composite score, kadam 2), solved count ke hisaab se bucket, rank thodi der purani = eventual consistency.

## 7. Redis gira to saare score? (clone, phir DB)

Saare board Redis me hain, aur Redis gira. Ekdum DB pe nahi bhaagunga. Pehle koshish ki gire hi na; gira to uska
clone kaam sambhale, wo bhi gira to ek aur clone. Teeno gir gaye tab DB pe jaao, kyunki har match ka score pehle DB me
likha hai, wahan se dobara bhar do.

**Asli naam:** clone = Redis replica (primary gira to replica primary banti, failover). Teeno gaye to DB = sach, Redis
wahan se rebuild.

**Aur neeche (kitni consistency chahiye, uske hisaab se kitni copy):** Redis ki copy saath; peeche job Redis se DB me likhti rahe (contest ka data nahi khona); Redis gaya to aakhri kuch minute ki dikkat ho sakti. Bilkul pakka chahiye
to pehle parchi, phir Redis, phir 2-3 copy; thoda chhoot sakta to ek Redis + ek copy. **Asli naam:** replica; 7b = Redis pehle, DB peeche (aakhri kuch minute kho sakte); pakka chahiye to 3f wala: DB + parchi pehle;
log / outbox (DB ki table), consistency ka faisla.

```mermaid
flowchart TB
    X["Redis gira"]:::bad
    subgraph CL["EKDUM DB PE NAHI: PEHLE CLONE"]
        C1[("Clone 1")]:::pill
        C2[("Clone 2")]:::pill
    end
    D[("DB: score pehle yahan likha,<br/>teeno gaye to wahan se bhar do")]:::good
    X --> C1
    C1 -. "wo bhi gira" .-> C2
    C2 -. "teeno gaye" .-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    M(["Match khatam: +50, match id"]):::pill --> S["Server"]:::card
    S --> Z[("Redis sorted set<br/>apne aap sort")]:::pill
    Z -- "clone" --> REP[("Replica · DB sach")]:::card
    Z --> RG["Desh / region ke dabbe: India / US / Europe<br/>andar ginti se, ant me merge karke thappa"]:::card
    RG --> W(["World board: chhotu milaye<br/>(scatter-gather)"]):::good
    Z --> T["Aaj / hafta / all-time<br/>teen dabbe<br/>(sorted set)"]:::card
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [LEADERBOARD_HAND_NOTES.md](LEADERBOARD_HAND_NOTES.md)

# Banking: mohalle ki bank branch ki kahani

Mohalle ki bank branch: ek cashier, aur ek register jisme sabke khaate likhe hain. Arpan apne khaate se Ravi ko 500
bhejta hai, dono ek hi bank me. Kaam: paisa na gum ho, na do baar kate, aur har paise ka hisaab mile.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

Kadam 1-13 = ek transfer sahi kaise ho. Kadam 14-20 = mahine ki statement, yaani "billions of records" wala sawaal. Kadam 21 = do branch, ek khaata.

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +-----------------+     +------+     +--------------------+     +-------------------------------+
   | User (Arpan)    | --> |  LB  | --> | App server (3-4)   | --> | Redis                         |
   | bank ka app     |     +------+     +--------------------+     | balance, TTL 30 sec           |
   +-----------------+                           |                 | paisa hila: pehle khaali,     |
                                                 v                 | phir DB, phir naya balance    |
                                   +----------------------------+  +-------------------------------+
                                   | DB: Postgres (ACID)        |
                                   | primary + secondary        |
                                   | + replica                  |
                                   | ledger, outbox = tables    |
                                   +----------------------------+
saath me:
  · kai counter (app server) --> DB (khaate, row lock) --sync copy--> laptop (replica, Multi-AZ)
  · photocopy (read replica)
  · ledger (kaato mat, neeche likho)
  · outbox -> Ravi ko khabar
  · Redis: balance dikhana
  · statement: raat ko pehle se bana ke (batch, checkpoint, snapshot), purana S3 me 10 saal

 1   500 kate, bijli gayi, Ravi ko nahi mila       ->  500 wapas (rollback): dono kaam ya koi nahi
 1b  saga kyun nahi, DB kaunsa                     ->  ek hi DB = seedha transaction; SQL (Postgres, ACID), row data
 1c  shard karoge?                                 ->  nahi (transfer toote); majboori me account_id pe
 1d  asli bank me wapsi                            ->  3-5 din, peeche reconciliation job
 2   receipt se pehle line kati, wahi parchi       ->  log dekh ke mana (pehle wala record)
 2b  agle din sach me phir 500                     ->  same parchi = same key, nayi = nayi (idempotency key, UNIQUE)
 2c  wahi key abhi process ho rahi                 ->  unique constraint + IN_PROGRESS bhi ek jawab
 3   600 me do counter pe 500-500                  ->  dekhna aur kaatna ek order me (WHERE balance >= 500, row lock)
 3b  Arpan->Ravi, Ravi->Arpan, dono atke           ->  chhota account pehle pakdo (lock ordering); DB tode + retry
 3c  1 crore transfer, sab ek line me              ->  sirf takrane walon ka group (per-account lock), counter pool
 3d  Netflix + UPI alag server pe                  ->  sticky nahi; lock lagao, ek-ek karke (SELECT FOR UPDATE)
 3e  taala leke doosri service ko call             ->  taala nahi, version number (optimistic); hamesha bheed to ledger
 4   "500 mile hi nahi", saabit kaise              ->  alag diary, kaato mat (ledger, double-entry +500 / -500)
 4b  ledger kaunsi dikkat solve karta              ->  audit record (append-only audit trail)
 4c  ledger kahan, RBI ko kya                      ->  usi DB ki table, balance ke saath ek commit
 5   khabar dene se pehle bijli gayi               ->  likh lo (outbox = DB table, relay)
 5b  outbox me kya likha                           ->  outbox row, relay bheje + nishaan lagaye (at-least-once)
 6   salary ka din, line sadak tak                 ->  10 counter + LB; dheema chalega, galat nahi (CP)
 7   register jal gaya                             ->  laptop pe copy, ghar le jaao (replica, Multi-AZ)
 7b  laptop pe shaam ko ek baar save               ->  likhte hi turant copy, tabhi pakka (sync replica)
 8   sab balance dekhne aaye                       ->  photocopy alag desk (read replica), likhna main pe
 9   photocopy peeche, ghabra ke dobara bheja      ->  jisne likha thodi der main se padhe (read-your-writes)
 9b  photocopy me 500 aaya, kaise pata             ->  replica khud bataye ya chhotu poochhe (replication lag check)
 9c  likhai kabhi band nahi, poori sync nahi       ->  "kahan tak pahunchi?" Arpan ki likhai tak aayi to replica se
 9d  khud bataye ya chhotu poochhe                 ->  dono sahi: khud = kam kadam, atki to chup; chhotu = turant pata
 9e  photocopy ki jagah Redis                      ->  likhne pe cache khaali, phir DB, phir naya balance; TTL 30 sec
 9f  "Redis ki zaroorat hi nahi"                   ->  30 lakh sirf dekhte; replica bhi sahi; kaatna hamesha DB se
 9g  refresh pe 80,000, phir 30,000, phir 80,000   ->  ek user hamesha ek hi photocopy pe (sticky, ladies wali line)
10   haath se 100 ko 600 kar diya                  ->  ledger se milao (reconciliation), ledger = sach
10b  milaan me farak mila                          ->  raat ki job replica pe, jod = 0; farak = alert + account roko
11   5 saal ki line roz jodna bhaari               ->  mahine-mahine tod do (partition) + mahine ka total (snapshot)
12   almari me jagah nahi, 10 saal                 ->  head office bhejo (S3 archive)
13   godown me -500 ko -50                         ->  kai copy milao + version lock (koi badal na sake)
13b  godown me koi bhi ghuse                       ->  pehla taala ijazat (access control), andar wale ko lock
14   31 March 1 crore ek saath                     ->  pehle se bana ke rakho (precompute, batch job)
15   28 Feb ka transaction der se aaya             ->  nayi statement (revised) ya thodi der se banao (cutoff + grace)
16   chhotu aadha kaam karke gira                  ->  wahin se utha le (checkpoint, idempotency)
17   9 chhotu khaali, ek laga pada                 ->  khaali madad karein (work stealing)
18   ek khaata 5 crore, statement ek               ->  kaam baanto, bada aadmi jode (MapReduce)
19   May wale ko 1 May ka balance                  ->  master register se utha lo (balance snapshot)
20   2 baje chhotu ne register gher liya           ->  chhotu photocopy se padhein (read replica)
21   Mumbai + Frankfurt dono ne 1000 de diye       ->  jahan khaata khula wahi kaam kare (write affinity / home region)
```

Arpan: Mahine / saal ki statement na FR hai na NFR, ye bank ka andar ka kaam hai (RBI se juda), scope me nahi rakh sakte; interviewer se sawaal ke roop me poochh sakte "statement bhi chahiye?". Banking ka kaam almost transaction hi hai, ekdum consistent: sab kate, sab jude. Salary ke din ki bheed NFR nahi, wo alag kaam hai; aise to NFR me LB-vLB sab aa jaayenge.
Technical me: statement = scope clarification (poochho), bheed = scaling (design me LB, NFR me nahi), NFR = consistency + audit + tez padhna.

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

Banking pe chala ke:
```
FR   balance dekho · transfer A se B (isi bank me) · dono ko khabar: Arpan ko "kata", Ravi ko "aaya"
     (daalo / nikaalo / history scope se bahar; statement poochhe to kadam 14-20)
NFR  C  paisa na gum ho na bane, sab kate sab jude · do baar na kate, poori koshish (idempotency); kata to milaan se wapas
     CAP  C > A: galat balance dikhane se behtar thoda dheema ya kuch der band
     L  balance dekhna tez
     D  har paise ka hisaab mile (audit)
     salary ke din ki bheed = NFR nahi, design me
```

Pehle sawaal: statement bhi chahiye? (bank ka andar ka kaam, RBI se juda; haan to kadam 14-20) · doosra bank scope me? (nahi: ek bank = seedha transaction, saga nahi)

```
Numbers 80-90 lakh user, 30-40 lakh DAU (Arpan, round): ek hi bank ke liye ye bahut hai, koi dikkat nahi
        -> bheed chhoti, asli dikkat SAHI hona: ek SQL DB kaafi, shard nahi
```

**Scope (Arpan):** Pehle scope tay, warna aage dikkat. Ek hi bank, do bank nahi, isliye saga nahi, seedha transaction. 5 saal ki statement scope se bahar, wo DB me pehle se hai, usse lena-dena nahi.

**API (Arpan):** "Simple 2-3 API, koi khaas nahi. Statement scope se bahar, wo koi maangega bhi nahi."

```
API     POST transfer     -> Arpan se Ravi, rakam      -> paisa gaya (kata + juda)
        GET  balance      -> khaata                    -> abhi ka balance (Redis, na mile to DB)
```

---

## 1. Bijli gayi, Arpan ke kate, Ravi ko nahi mile (500 wapas de do)

Arpan ne parchi di "Ravi ko 500 bhej do". Cashier ne Arpan ke 500 kaate, Ravi me jodne jaata usi pal bijli chali
gayi. Mere 500 kat gaye, Ravi ko kuch nahi mila, to bhai aisa karo na, mujhe mere 500 wapas de do, dikkat hi khatam.
Ya dono kaam honge, ya koi nahi.

**Asli naam:** cashier = Banking Service (server), register = DB (Postgres), "mere 500 wapas de do" = transaction
rollback (BEGIN, Arpan -500, Ravi +500, COMMIT; COMMIT se pehle gira to dono ulte). SQL isliye: ek transfer me do row
ek saath pakki badalni hain (ACID), aur is bheed (30-40 lakh DAU) ke liye NoSQL ki kai-machine wali taakat chahiye hi nahi.

**Maan lo saga kyun nahi:** sab ek hi DB me, saga sirf do alag DB pe; row data + transaction = SQL (NoSQL me bhi transaction hota,
par yahan zaroorat nahi). **Sach:** asli bank me paisa 3-5 din baad wapas, peeche job. **Asli naam:** ACID, saga sirf alag DB, reconciliation.

**Aur neeche (shard karoge?):** Shard nahi karunga. Ek bank ka data itna bada nahi hota. Shard kiya aur Arpan ek machine pe, Ravi doosri pe chala gaya, to ek transaction me kaatna-jodna nahi hoga, jo "paisa na gum ho" wale NFR ke khilaf hai. Phir bhi kabhi likhai bahut badh jaaye to aakhri raasta: account id pe shard.
**Asli naam:** ek SQL DB = local ACID transaction; alag shard pe transfer = saga / 2PC; majboori me shard key = account_id (aakhri raasta).

```mermaid
flowchart TB
    A["Parchi: Ravi ko 500 bhej do"]:::card
    X["Arpan ke 500 kate, Ravi me jodte<br/>waqt bijli gayi"]:::bad
    subgraph WD["MERE 500 WAPAS DE DO"]
        R(["Ya dono kaam, ya koi nahi<br/>(rollback)"]):::pill
    end
    OK["Arpan ke 500 wapas"]:::good
    A --> X
    X --> R
    R --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style WD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Receipt se pehle line kati, wahi parchi dobara (log dekh ke mana + parchi ki key)

Ravi ko 500 pahunch gaye, par receipt milne se pehle Arpan ki line kat gayi. Use pata nahi chala, usne wahi parchi
dobara di. Wo cheez hamare paas hai na, humne likh di thi. Bhale hi uski line kati ho, wo dobara bheje, log to hamare
paas hai. Hum dekh lenge ki 500 chale gaye, to mana kar do: "nahi bhai, 500 tumhare already bhej diye hain."

**Maan lo agle din Arpan sach me Ravi ko phir 500 bhejna chahta hai:** diary me pehle se "Arpan se Ravi, 500" hai, to
cashier use bhi mana kar dega. Wahi purani parchi hai ya nayi, kaise pehchaane? To ek key bana do, aisi jo badle hi na.
Maine ek parchi pe likh diya ki Ravi ko 500 bhejne hain is waqt, aur parchi bank wale ko de di. Mujhe nahi pata gaye ki
nahi, to main dobara wahi same parchi dunga, key thodi badlegi, key to same hi hai. Wo dekhega: "abe yaar ye to same hi hai, ise kyun wapas
bhejna, hatao." Nayi baar bhejna hai to nayi parchi, nayi key.

**Asli naam:** "log hamare paas hai, dekh ke mana" = DB me pehle wala record dekh ke dobara mat kaato. Parchi ki key =
idempotency key (app Send screen khulte hi UUID banati, jaise `k-77`, dobara bhejne pe wahi). Server key usi transaction me
ek table me likhta jispe UNIQUE hai: key pehle aa chuki to paisa nahi kat-ta, purana jawab wapas. Amount se pehchaan
nahi, kyunki Arpan sach me do baar 500 bhej sakta hai.

**Maan lo key abhi process ho rahi:** server bole "ye bhi process ho rahi", doosri reject. **Asli naam:** IN_PROGRESS reject.

```mermaid
flowchart TB
    A["Line kati: Arpan ne<br/>wahi parchi dobara di<br/>(idempotency key)"]:::card
    subgraph KY["EK KEY JO BADLE HI NA"]
        K[("Log hamare paas: ye key pehle aa chuki?<br/>(idempotency key, UNIQUE)")]:::pill
    end
    X["Same parchi: nahi bhai,<br/>500 already bhej diye<br/>(idempotency key)"]:::good
    N["Nayi parchi = nayi key:<br/>500 phir jaayenge<br/>(idempotency key)"]:::good
    A --> K
    K -- "same key" --> X
    K -- "nayi key" --> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KY fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Do counter, 600 the, dono ne kaat diya (dekhna aur kaatna ek order me)

Branch me do counter. Arpan ke khaate me 600. Ek hi pal me do parchi, Netflix 500 aur UPI 500, alag counter pe. Dono
cashier ne 600 dekha, dono ne kaat diya, balance -400. To dekhna aur kaatna ek hi order me kar lo. Jisne pehle 600
dekha, wo pehle kaat de: Netflix ke 500 turant kat gaye, ab account me 100 hain, to agla counter 600 nahi, 100
dekhega. Doosre wale ko 600 dikhne hi nahi chahiye.

**Asli naam:** ek order = ek hi query me check + kaato (`UPDATE ... SET balance = balance - 500 WHERE id = arpan AND
balance >= 500`: 1 row badli = kata, 0 row = paisa kam, mana). Doosre ko 600 na dikhe = row lock: UPI ki query ruk ke
naye 100 pe jaanchti hai.

**Maan lo ek hi pal me do parchi: counter 1 pe "Arpan se Ravi 500", counter 2 pe "Ravi se Arpan 300". Counter 1 ne Arpan ka khaata pakda, Ravi ka maang raha; counter 2 ne Ravi ka pakda, Arpan ka maang raha. Dono ek doosre ka intezaar, koi nahi hilta:** Dono counter wale apna-apna khaata pakad ke khade, na ye chhodta na wo. Do raaste hain. Pehla: main Ravi se bolunga "chal bhai, hum dono ek hi line me lagenge, ek hi counter pe", to ek ke baad ek kaam hoga. Doosra: main bolunga "koi baat nahi, pehle mere khaate se kaat ke Ravi me daal de". Wo ho gaya to khaata free, phir doosri parchi bhi ho jaayegi. Aur ye atkan sirf ek hi bank ke DB ke andar hota hai, alag bank me nahi. User ko kabhi pata nahi chalta: DB khud tod deta hai, app dobara chala deta hai, Arpan ke 500 aur Ravi ke 300 dono chale jaate hain.
**Asli naam:** "dono ek doosre ka khaata pakad ke baithe" = deadlock. "ek hi line, ek counter" = ek ke baad ek (serialize); 10 counter bane rahein aur phir bhi na atkein, uske liye har counter pehle chhota account number pakde (lock ordering). "pehle ek poora, phir doosra" = DB atkan pakadta hai (deadlock detection), ek parchi rollback, doosri poori, phir pehli dobara (retry).

**Maan lo roz 1 crore transfer, sab ek line me to bank dheema:** ek counter thodi hai, hazaron hain. Jo do account aapas
me takra rahe (Arpan-Ravi) sirf unka ek group, Priya-Amit alag group; 50 counter pe sab dhadadhad, koi kisi ko nahi kaatta.
**Asli naam:** taala sirf un khaaton pe (per-account / row lock), baaki parallel; kaam account ke hisaab se (partition by account).
Counter ek group ka nahi: Arpan-Ravi khatam to usi counter pe Priya-Amit; ek counter pe do group ki line, group me teen
bhi (Arpan, Ravi, Priya). Counter hisaab se chalta, itne counter koi nahi bithata.
**Asli naam:** worker / consumer pool, account ke hisaab se counter tay, har counter ki apni queue.

```mermaid
flowchart TB
    N["Counter 1: Netflix 500<br/>(request)"]:::card
    U["Counter 2: UPI 500<br/>(request)"]:::card
    subgraph EK["DEKHNA AUR KAATNA EK HI ORDER ME"]
        B[("Arpan ka khaata 600:<br/>jisne pehle dekha, pehle kaate<br/>(row lock)")]:::pill
    end
    OK["Netflix kata, ab 100"]:::good
    X["Doosre ko 600 dikhe hi nahi:<br/>100 dekha, mana"]:::bad
    N --> B
    U --> B
    B --> OK
    B -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Ek aur raasta (round, Netflix 500 + UPI 500, alag server pe):**

**Arpan:** LB kahin bhi bhej sakta. Sticky bhi kar sakte ki ek hi server pe jaaye, par chhodo, ek server pe bahut load padega aur ek second me wahan bhi dono aa sakti. Lock lagao aur kaato, ek-ek karke: pehli andar gayi, dekha balance >= hai, haan to kaato, bache 100. Doosri aayi, dekha >= hai? Nahi, 100 hai, paisa nahi katega, Netflix renew nahi hoga. Atomic transaction: lock lagao, kaato, aage badho, ek-ek karke.

*Technical me:* "lock lagao, ek-ek karke, pehle dekho phir kaato" = row lock (`SELECT ... FOR UPDATE`) · sticky = sticky session (yahan kaam nahi, ek server pe bhi dono aa sakti).

**3e. Har user ki DB me ek row. Lesson khatam hote hi us row me agle reminder ka time likhte hain: (1) row pe lock (2) doosri service se user ki streak laao (network call, 10 ms) (3) reminder ka time nikaalo (4) likho, lock chhodo. Saturday subah bheed me reminder 20 minute late. DB chal raha, koi query dheemi nahi.**

**Arpan:** Lock lagane ki zaroorat hi nahi. Select aur update kar lo, jaise banking me karte hain.

**Lock hata diya. Ravi ne ek lesson phone pe kiya, ek laptop pe. Dono ne row me 3 padha, dono ne 4 likh diya. Laptop ko kaise pata chale ki row badal chuki?**

**Arpan:** Phone jab change karega to bata dega. Maan lo mere paas ek register hai, maine usme kuch change kar diya. Ab koi aadmi wahi register lene aaya, to main kahunga "bhai, is register me ab changes ho gaye". Wo bolega "thank you bhai, bata diya, warna mujhe pata hi nahi padta".

Ise optimistic locking kehte hain: phone ne version number badal diya, laptop ko pata chal gaya.

**Sirf ginti badhani ho to?**

**Arpan:** Phone se aaye ya laptop se, hume bas +1 karna hai. Ek parchi rakh lo: 3 tha, 4 kiya, phir 5 kiya. Baaki sab jagah baad me update kar denge.

**Reminder 6 PM tha. Phone ne 8 PM likh diya. Laptop ne purana 6 PM dekh ke 7 PM nikaala, row ne mana kar diya. Ab laptop kya kare?**

**Arpan:** Apna purana phaad ke phenk de. Maine library se ek book li aur 6 mahine wahi padhta raha. 6 mahine baad parchi leke gaya, wo bole "ye book to ab hum rakhte hi nahi". To parchi phaad ke phenk, library me ja, dekh nayi book kaunsi aayi, usme se le.

**5 log hamesha ek saath likhne aayein, aur har baar 4 ko parchi phaadni pade?**

**Arpan:** Optimistic locking iske liye thodi hai, har baar version badal jaayega. Har baar phaad ke mat phenko. Mera aur meri wife ka joint account hai: usne 1000 daale, maine 500. Bank mere 500 phaad ke thodi phenk dega. Pehle 0 tha, 1000 aaye, phir 500 aaye, total 1500, dono ke mobile me dikh gaya.

Register me bhi wahi: maine likha, 5 log aaye, unhone mere neeche likh diya. Mera likha koi nahi phaadta.

*Technical me:* lock pakad ke network call = baaki sab line me, isliye call lock ke bahar · "register me changes ho gaye" = version number (optimistic locking): `UPDATE ... SET version = 8 WHERE version = 7`, 0 row badli to beech me koi likh gaya · "+1" = `lessons = lessons + 1`, version bhi nahi chahiye · "phaad ke phenk, nayi dekh" = dobara padho + retry · "mere neeche likh diya" = append-only ledger (kadam 4). Takkar kabhi-kabhi ho to version, hamesha bheed ho to ledger.

*Asli company:* Duolingo me yahi hua: taale ke andar network call thi, reminder 20 minute se zyada late. Version laga ke transaction ~16 ms se 1 ms ke andar aaya; nuksaan ye ki retry me kiya kaam bekaar jaata (Dec 2025). Padh: https://blog.duolingo.com/optimistic-locking/

*Asli company:* GitHub me bhi yahi galti: pehle DB me write, phir kai second ka lookup, tab tak DB connection pakda raha, pool bhar gaya, ~43% merge fail. Fix: lookup write se PEHLE (Oct 2026). Padh: https://github.blog/news-insights/company-news/github-availability-report-october-2026/

## 4. Ravi bola "500 mile hi nahi" (alag diary, kaato mat)

Hafte baad Ravi aaya: "Arpan ke 500 mile hi nahi". Register me sirf aaj ka balance hai, purana number har baar kaat
ke naya likha. Saabit kaise karein? To ek alag diary rakh lo, usme kaato mat, bas neeche likhte jao, jodte jao. Ya ek
copy me do column bana lo: ek me update likhte ja rahe, koi dikkat nahi, par doosre me update mat karo, neeche likhte
jao: Ravi me +500 hua, yahan se -500 hua. Do alag cheez rakho.

**Asli naam:** diary = ledger (append-only: sirf INSERT, kabhi UPDATE / DELETE nahi; galti hui to ulti line daalo),
+500 / -500 = double-entry (har transfer ki do line, jod 0). Update wala column = balance column, alag, bas tez padhne
ke liye. Dono usi transaction me likhe jaate hain, ledger isi DB ki ek alag table hai.

**Maan lo ledger kya solve karta:** koi dikkat nahi; wo audit record, RBI aaye to ledger ki copy, RBI DB nahi maangta, dono
apna audit milaate. **Asli naam:** append-only audit trail.

**Aur neeche (ledger kahan, RBI ko kya):** Ledger koi alag duniya nahi, isi DB me ek alag table hai, aur balance ke saath usi commit me likhi jaati hai. RBI ko na DB ki copy dete, na seedha +500 / -500 wali line; jaise teacher batata hai assignment kaisa banna chahiye, waise RBI ki guideline hoti hai, aur us format ki report ledger se bana ke dete hain.
**Asli naam:** ledger = usi DB me append-only table, same transaction.

```mermaid
flowchart TB
    R["Ravi: 500 mile hi nahi"]:::bad
    subgraph DA["DO ALAG CHEEZ RAKHO"]
        C[("Balance column:<br/>update hota rahe")]:::card
        L[("Alag diary: kaato mat, neeche likhte jao<br/>Arpan -500, Ravi +500 (ledger)")]:::pill
    end
    OK["Saboot: diary me line hai<br/>(ledger)"]:::good
    R --> L
    L --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Khabar dene se pehle bijli gayi (likh lo)

Paisa jaate hi Ravi ko khabar deni thi. Cashier ne paisa bheja, aur ladke ko "Ravi ko khabar do" bolne se pehle bijli
chali gayi: ladke ko pata hi nahi ki kisko khabar deni hai. Jo kisi ko yaad nahi rehta, to likh lo na bhai. Hum bhi to
yahan likh rahe hain kyunki mujhe kal yaad nahi hoga, same to same cashier ke saath hai. Ab cashier kabhi bhi aaye ya
jaaye, wo likha hai, agli baar koi bhi ladka aayega to wo pahuncha hi dega.

**Asli naam:** likh lo = outbox (hamare DB ki table: khabar paise ke saath usi transaction me, outbox row; bijli gaye to bhi row bachi), ladka = relay (outbox se utha
ke SMS Service ko bheje, gaya to row pe nishaan, SMS gira to dobara try). Transfer SMS pe nahi atakta, aur SMS khota
bhi nahi.

```mermaid
flowchart TB
    C["Cashier ne paisa bheja"]:::card
    X["Ladke ko bolne se pehle bijli gayi:<br/>kisko khabar deni hai, pata nahi<br/>(relay)"]:::bad
    subgraph LK["JO YAAD NAHI REHTA, LIKH LO"]
        O[("Paise ke saath hi likh do:<br/>Ravi ko khabar deni hai (outbox)")]:::pill
    end
    L["Koi bhi ladka aaye,<br/>pahuncha dega (relay)"]:::good
    C --> O
    C -.-> X
    O --> L
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Salary ka din, line sadak tak (10 cashier, 10 counter)

Mahine ki 1 tareekh, sabki salary, poora mohalla branch me. Roz ki bheed ke liye jitne counter the (kadam
3c) wo kaafi the, aaj unpe line sadak tak. To cashier badha do: aur 10 cashier,
10 counter kar do. Bheed badh gayi, kaam khatam. Aam taur pe bhi yahi hota hai, bank me ek counter
pe bheed ho to hum doosre counter pe jaate hain, movies me bhi same.

**Asli naam:** 10 cashier = kai Banking Service machine (stateless, sach DB me), doosre counter pe bhejna = load
balancer (khaali machine pe bheje).

**Dheema chalega, galat nahi:** Bank kabhi down hota, par consistent rahe, available rakh ke kuch bhi mat dikhao.
**Asli naam:** consistency > availability.

**Ek aur jawab (Arpan, round):** Balance hamesha available dikhe, ye mushkil hai; bank ke server bhi kabhi dhokha dete hain. Availability se pehle consistency chahiye, taaki chizein galat na dikhein; isliye SQL: Postgres, jo ACID follow karta hai.

```mermaid
flowchart TB
    U["Salary ka din: poora mohalla,<br/>line sadak tak"]:::bad
    LB(["Khaali counter pe bhejo<br/>(LB)"]):::pill
    subgraph CC["10 CASHIER, 10 COUNTER<br/>(kai service machine)"]
        C1["Cashier 1"]:::card
        C2["Cashier 2"]:::card
        CN["... Cashier 10"]:::card
    end
    R[("Register (abhi ek hi)")]:::card
    U --> LB
    LB --> C1
    LB --> C2
    LB --> CN
    C1 --> R
    C2 --> R
    CN --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Register jal gaya (laptop me copy, ghar le jao)

Cashier 10 ho gaye, par register abhi bhi ek hi. Raat ko branch me aag lagi, register jal gaya. To use kai jagah store
karo. Jaise meri ek important copy hai, usme notes likhe hain, main use office me chhod gaya, raat me aag lagi to
notes kho jaayenge. Main aisa nahi karunga: use laptop me save karke laptop ghar le jaaunga. Ab copy me aag lage chahe
kuch bhi, laptop me mera saamaan hai.

**Asli naam:** laptop ghar = DB ki copy doosri jagah (replica, RDS Multi-AZ, primary gira to copy primary banti).

**Maan lo laptop me shaam ko ek baar save karta hai, 2 baje copy me zaroori line likhi, 3 baje aag:** jaise hi copy pe
likha, turant laptop pe likh lo, dikkat hi khatam. Wo cheez tab tak pakki nahi jab tak laptop me nahi aati. Copy pe
likh liya, turant laptop pe lao, phir pakka maano.
**Asli naam:** turant laptop pe, tabhi pakka = sync copy (thoda dheema, par ek bhi transfer nahi khota). Shaam ko ek baar = async (aakhri likha kho jaata), paise me nahi chalta.

```mermaid
flowchart TB
    C["Cashier ne likha"]:::card
    subgraph OF["OFFICE (branch)"]
        R[("Register / copy<br/>(DB / replica)")]:::card
    end
    subgraph GH["GHAR (doosri jagah)"]
        L[("Laptop me save")]:::pill
    end
    F["Raat ko office me aag"]:::bad
    OK["Turant laptop pe likha,<br/>tabhi pakka (sync copy)"]:::good
    C --> R
    R -- "turant" --> L
    F -.-> R
    L --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style OF fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style GH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. Sab sirf balance dekhne aaye (photocopy ka alag desk)

Salary ke din sab sirf balance dekhne aa rahe. Saare cashier register pe jhuke, jo sach me paisa bhejne aaya uska
kaam atka. To alag-alag baant do: jo sirf dekhne aa rahe unko sirf dikhao, jo karne aa rahe unko sirf karao. Register
uske liye khaali chhodo jo waqai kuch kaam kar raha hai. Register ki photocopy bana do, photocopy ek alag desk pe rakh
lo. Jo sirf padh raha, use photocopy pe bhejo. Jo kuch likh raha, use main register pe le aao.

**Asli naam:** photocopy alag desk = read replica (async, balance / history wahan se), main register = primary (sirf
likhne wale, transfer).

```mermaid
flowchart TB
    D["Sirf balance dekhne wale"]:::card
    K["Paisa bhejne wale"]:::card
    subgraph AD["PHOTOCOPY KA ALAG DESK<br/>(read replica)"]
        P[("Register ki photocopy<br/>(read replica)")]:::pill
    end
    subgraph MR["MAIN REGISTER (likhne walon ke liye khaali)"]
        M[("Primary")]:::good
    end
    D --> P
    K --> M
    M -. "copy" .-> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style MR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Photocopy peeche, Arpan ne ghabra ke dobara bheja (thodi der main register se)

Photocopy main register se thodi peeche chalti hai. Arpan ne abhi 500 bheje, turant photocopy desk pe gaya, wahan
purana balance. Ghabra ke dobara bhej diya. To jisne update kiya, use thodi der main register se padhao. Thodi der
baad jab photocopy sync ho jaaye, phir wahin se padh lo. Har cheez ka system hai yahan.
Instagram pe bhi yahi hota: profile photo update ki, turant refresh kiya to purani photo dikhi, thodi der baad nayi.

**Asli naam:** jisne update kiya, thodi der main se = read-your-writes (abhi transfer kiya to kuch second primary se),
sync ho jaaye to wahin se = phir read replica (baaki sab replica se).
Instagram me "photo update ki, refresh pe purani" = replication lag (nayi photo leader me, refresh pe padhna copy se jo abhi peeche).

**Maan lo "thodi der" ke baad photocopy pe wapas bhejna hai, kaise pata chale Arpan ka 500 photocopy me aa gaya:** photocopy
khud bata de "main sync ho gaya, mujh pe bhejo", ya ek chhotu poochhta rahe "tu sync hua?"; haan to Arpan wapas photocopy pe.

**Maan lo main register kabhi band nahi hota (Priya, Ravi lagaatar likh rahe), photocopy kabhi "poori sync" nahi:** to har
likhai ka number rakho. 100 likhai aayi, Arpan ki 100vi me 500. Photocopy 99 tak pahunchi to Arpan ka 500 abhi nahi, main se
padho; 100 tak pahunchi to aa gaya, photocopy se padho. Mujhe apna 100 chahiye, peeche Ravi, Priya kuch bhi kar rahe hon, lena-dena
nahi. Jaise main 500 page padh chuka, photocopy wala 450 pe, koi baat nahi, padhta rahe. DB 1000 pe, photocopy bole 980 = 20 peeche.
**Asli naam:** photocopy bataye kahan tak pahunchi, 1000 me 980 = replication lag (replica apni position batati). Arpan ki
likhai tak pahunchi to replica se, nahi to primary se (andaza nahi, seedha check).

**Maan lo aur neeche: photocopy khud bataye ya chhotu poochhe, dono me kaunsa; photocopy hi atak gayi to?** dono sahi. Photocopy khud bataye "980 tak" = ek kadam kam, par photocopy
atki / beemar ho to chup, main register samjhega sab theek. Chhotu poochhe = ek kadam zyada (aur chhotu ki bhi backup), par
jawab na aaye to turant pata "photocopy band". **Asli naam:** replica apni position bhejti vs poll / health check, trade-off.

```mermaid
flowchart TB
    A["Arpan ne abhi 500 bheje"]:::card
    X["Photocopy peeche: purana balance,<br/>ghabra ke dobara bheja<br/>(replica, replication lag)"]:::bad
    subgraph TD["THODI DER MAIN REGISTER SE<br/>(primary)"]
        M[("Jisne update kiya, use main se padhao<br/>(read-your-writes)")]:::pill
    end
    P[("Photocopy bataye kahan tak pahunchi,<br/>Arpan ki likhai tak aa gayi?<br/>haan: phir photocopy se<br/>(read replica)")]:::good
    A --> M
    A -.-> X
    M -. "thodi der baad" .-> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Ek aur raasta (round, photocopy ki jagah Redis: 500 bheje, Redis me abhi purana 600, Arpan ne ghabra ke dobara bheja):**

**Arpan:** Redis rakhna sahi, har baar balance DB se nahi la sakte. Koi din me 10 baar balance dekhe to 10 query maarne ka kya fayda. Update aaye to cache invalidate karo, cache khaali, khatam; phir DB me transaction, phir naya balance Redis me rakh do, agli request cache se hit. Balance har pal thodi badalta, isliye ye chal jaata. 30 sec baad TTL udega, dobara bharega. Padhna zyada ho to cache lagao, likhna zyada ho to Redis ka fayda nahi; banking me dono hain, par balance dekhne wale bahut zyada. 30-40 lakh me 15 lakh roz sirf balance dekhte, wo Redis se gaye to din me 15 lakh query DB pe kam. 1 tareekh ko 1 lakh me se 70 hazaar sirf salary dekhne aaye to 70 hazaar query DB pe kyun; Redis me rakho, wahin se do. Kuch log kahenge primary se padh lo; AWS RDS ke liye ye kuch nahi, par wo kaam karna hi kyun.

*Technical me:* "pehle cache khaali, phir DB, phir naya cache me" = write pe cache invalidation + refill · "padhna zyada to cache" = read-heavy pe cache · TTL = safety · balance Redis me TTL = cache-aside.

**Maan lo interviewer bole "Redis ki zaroorat hi nahi, kyun le rahe ho?":**

**Arpan:** Main apna tark dunga: bahut log sirf dekhne aate, 50 lakh me 30 lakh sirf dekhne aa rahe to 30 lakh query bekaar ki extra. Redis me rakh lo; update aaye to pehle cache invalidate, phir DB, phir naya. Ye nahi bolunga ki "nahi nahi, hum galat kar rahe". HLD me koi ek sahi answer nahi. Haan, Kafka laga deta to wo galat hota. Wo kahe "Redis chhodo", to theek hai sir, replica laga lo, koi dikkat nahi. Replica failover ke liye bhi rakhte: likhne ka ek, padhne ke 1-2 replica, failover bhi aur padhna bhi. Jinhone read replica lagaya wo Redis nahi lagayenge, jinhone Redis lagaya wo replica nahi, aisa nahi; dono apni jagah sahi, kisi ko galat nahi bol sakte.

*Technical me:* Redis vs read replica = dono read scaling ke raaste (trade-off, galat koi nahi) · replica = failover + read.

*Ek baat pakki:* paisa KAATTE waqt balance Redis se kabhi nahi; "600 hai ya nahi" DB me lock ke saath (kadam 3). Redis sirf app pe balance DIKHANE ke liye. Is scale pe akela read replica (kadam 8) bhi chal jaata; Redis us ke upar ek parat.

**Maan lo Arpan ne kuch likha hi nahi, salary aayi aur wo sirf refresh kar raha: pehle 80,000, phir 30,000, phir wapas 80,000. Har baar alag photocopy pe gaya, koi 0 second peeche, koi 20:**

**Arpan:** Same user ko hamesha same line me bhejo, jaise ladies hamesha ladies wali line me jaati hain.

*Technical me:* "same user same line" = sticky: user id ke hash se hamesha wahi replica. Balance thoda purana ho sakta hai, par ek baar 80,000 dikha to peeche nahi jaata, kyunki ek replica sirf aage badhti hai (monotonic read). Nuksaan: wo replica giri to doosri pe jaana padega, aur wo zyada peeche hui to ek baar purana dikh sakta hai.

*Asli company:* Shopify judi hui saari read ko ek hi id deta hai, usi ke hash se hamesha wahi replica (2021). Padh: https://shopify.engineering/read-consistency-database-replicas

## 10. Haath se balance 100 se 600 (diary se milao)

Raat ko kisi bank wale ne main register me Arpan ka balance haath se 100 ki jagah 600 kar diya, diary me koi line
nahi. Agle din Arpan ne 600 nikaal liye. To use main diary se milwao na. Asli to diary hai: balance koi bhi haath se
update kar dega, wahan dikkat hai. Diary me hum sab likh rahe, -500 +500, ye hai asli sach, na ki wo column jo koi bhi
galti se update kar de.

**Asli naam:** diary se milao = raat ka milaan (reconciliation job, read replica pe: balance == ledger ka jod? nahi to
ALERT, insaan jaanch ke balance ko ledger ke hisaab se theek kare). Asli sach diary = ledger = source of truth, balance bas copy.

**Aur neeche (milaan me farak mila to):** Har raat ek job chalao, wo bhi replica pe taaki main register pe bojh na pade. Har account ka balance uske ledger ki saari plus-minus line jodke milao; poore bank ka jod zero aana chahiye. Farak mila to job khud theek nahi karegi: pehle alert bajao, us account ko roko, dekho kyun hua, aur aakhir me hamesha ledger hi jeetega, kyunki column to koi bhi galti se badal sakta hai.
**Asli naam:** replica pe reconciliation job, jod = 0 check; farak = alert + account freeze + jaanch (khud theek nahi); ledger = sach.

```mermaid
flowchart TB
    X["Raat ko haath se balance<br/>100 ki jagah 600"]:::bad
    subgraph AS["ASLI SACH DIARY<br/>(ledger)"]
        L[("Ledger: -500 +500 sab likha<br/>(source of truth)")]:::pill
    end
    C[("Balance column: bas copy")]:::card
    R["Raat ka milaan: column != diary,<br/>pakda (reconciliation)"]:::good
    X --> C
    L --> R
    C --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AS fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. 5 saal ki diary har raat jodna bhaari (mahine ke mahine tod do)

Arpan ka khaata 5 saal purana, diary me hazaaron line. Har raat milaan ke liye 5 saal ki line shuru se jodna bhaari,
raat khatam par jod poora nahi. To data tod do: 5 saal purana data thodi badlega. Maine 10 mahine pehle 10,000 ka
kharcha kiya, wo ab badlega thodi. Mahine ke mahine tod do: January se March tak itna kharch kiya, jud gaya, mil gaya,
likh do. March se April tak itna, use jod do. Pichhle mahine ka khaata change nahi hota, agle mahine ka badalta rehta hai.

**Asli naam:** mahine ke mahine tod do = ledger ke mahine ke partition, pichhla jud gaya, likh do = snapshot (mahine
ka total; balance = pichhla snapshot + uske baad ki lines), purana data badlega nahi = purani line immutable.

```mermaid
flowchart TB
    X["5 saal ki line har raat<br/>shuru se jodna bhaari"]:::bad
    subgraph MT["MAHINE KE MAHINE TOD DO"]
        J[("Jan-Mar: jud gaya, likh do<br/>(snapshot)")]:::pill
        A[("Apr: jud gaya, likh do")]:::pill
        N[("Is mahine: bas yahi jodo")]:::card
    end
    OK["Purana badlega nahi: sirf naya jodo"]:::good
    X --> J
    J --> A
    A --> N
    N --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style MT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 12. Diary almari me nahi samati, 10 saal rakhni hai (head office bhej do)

5 saal me diary itni moti ki branch ki almari me jagah nahi. Niyam (maan lo): purani line phenk nahi sakte, 10 saal
rakhni hain. Hamara chhota bank hai, branch mere shehar me, par uski koi main jagah to hogi na, head office. To use
apne bank ki jagah head office bhej do, wahan safe rahega. Data kahin gaya nahi.

**Asli naam:** head office me bhej do = purana ledger S3 me (sasta, lambe time ke liye), data kahin gaya nahi =
archive, phenka nahi.

```mermaid
flowchart TB
    X["Diary almari me nahi samati,<br/>niyam: 10 saal rakho<br/>(ledger)"]:::bad
    B[("Branch ki almari:<br/>abhi ki diary<br/>(ledger)")]:::card
    subgraph HO["HEAD OFFICE BHEJ DO"]
        S3[("Purani diary: wahan safe<br/>(S3, archive)")]:::pill
    end
    OK["Data kahin gaya nahi"]:::good
    X --> B
    B -- "purani line" --> S3
    S3 --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style HO fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 13. Ijazat wala hi "-500" ko "-50" kar de (kai copy + kohinoor)

Head office me purani diary ek godown (almari wala kamra) me rakhi hai. Ijazat wala aadmi hi us godown me ja ke "Arpan -500" ko "Arpan -50" kar de. To uski multiple copies rakh lo: 3-4 copy
alag-alag chupchap kahin aur kone me daba do, taaki wo sab na badal paaye, ek hi badal paaye. Usne ek file badal bhi di
to doosri copy me same data hoga. Aakhir me saari file milao: ek me hi -500 ki jagah -50 hai, baaki me nahi, matlab
isne chhedchhaad ki. Aur ek aur: version ka lock laga do, ki wo file koi change hi na kar sake. Wo kohinoor heera hai:
na koi chhoo sakta, na chhed sakta, na badal sakta. Use taala maar do, wo chupchap wahin pada rahega.

**Asli naam:** kai copy chhupa ke, milao = copies doosri jagah (doosra region) se chhedchhaad pakadna, version ka lock
= versioning, kohinoor, koi badal na sake = purana ledger badla na ja sake (write-once lock).

**Aur neeche (godown ka pehla taala):** Pehla taala: godown me har koi nahi ghusega, sirf jiske paas ijazat hai. Par ijazat wala bhi badal sakta hai, isliye upar wala copies + version lock.
**Asli naam:** pehle access control, andar wale ko write-once lock / versioning rokta.

```mermaid
flowchart TB
    A["Ijazat wala: -500 ko -50 kar de"]:::bad
    subgraph KC["3-4 COPY, CHUPCHAAP KONE ME<br/>(copies doosri jagah)"]
        C1[("Copy 1: -50")]:::bad
        C2[("Copy 2: -500")]:::card
        C3[("Copy 3: -500")]:::card
    end
    M["Saari milao: ek me hi -50,<br/>chhedchhaad pakdi"]:::good
    K(["Kohinoor: version ka taala,<br/>koi badal na sake (write-once lock)"]):::pill
    A --> C1
    C1 --> M
    C2 --> M
    C3 --> M
    K -.-> KC
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

# Mahine ki statement (billions of records)

(Ye alag sawaal hai, bade bank ka: crore khaate, arbon transaction. Upar wala ek bank ka design yahan bada ho jaata.)

Interviewer bole "billions of records process karne ka system banao", to yahi hissa. Wahi branch, wahi register, par
ab ek transfer nahi: bank ke crore khaate, arbon transaction, aur har customer ki har mahine ki statement banni hai.
31 March ko sab ek saath maangte hain. Peeche kaam karne wale ladke = chhotu. Yahi dhaancha salary credit, bijli ke
bill aur mahine ki report me bhi lagta hai.

## 14. 31 March ko 1 crore log ek saath (pehle se bana ke rakho)

31 March ko ek hi din 1 crore log statement maangne aa gaye. Statement tab banni shuru hui jab maangi, aur sab atke.
Ye isliye hua kyunki arbon line se statement banane me time lagta hai, Kafka me daal ke magic se turant nahi ban
jaati. To pehle ye poochho ki statement turant chahiye kya, aur kya turant ban bhi sakti hai. Phir intezaar mat karo
ki user aaye tab banayenge. Peeche chhotu laga do: January ki January me, February ki February me bana ke rakh do.
31 March ko jo bhi aaye, Ravi ho ya Shubham, utha ke turant de do.

**Asli naam:** pehle se bana ke rakho = precompute (batch job, mahina band hote hi chalta), peeche chhotu = background
workers / consumers (Kafka se kaam baanta, har message = ek khaata + mahina), bani statement = S3 me PDF, 31 March ko user seedha
wahan se download karta. Turant chahiye kya = pehla faisla batch ya stream: statement mahine me ek baar banti, isliye
batch.

```mermaid
flowchart TB
    X["31 March: 1 crore log,<br/>tab banni shuru, sab atke"]:::bad
    Q["Pehle poochho: turant chahiye?<br/>turant ban bhi sakti hai?"]:::card
    subgraph PC["PEECHE CHHOTU: PEHLE SE BANA KE RAKHO<br/>(background worker / consumer)"]
        J(["Jan ki Jan me, Feb ki Feb me<br/>(precompute, batch)"]):::pill
    end
    OK["31 March: Ravi ho ya Shubham,<br/>utha ke turant de do"]:::good
    X --> Q
    Q --> J
    J --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 15. 28 Feb ka transaction der se aaya (record se milao, nayi statement)

28 Feb raat ka ek transaction der se aaya. Ravi ki Feb statement tab tak ban chuki thi, shayad bhej bhi di, aur usme ye
line hai hi nahi. Isliye statement banane ke baad ek chhotu use bank ke record se milata hai ki sach me sahi hai. Phir
bhi koi transaction baad me aaya, to do raaste hain. Pehla: use jod ke nayi statement bana do aur Ravi ke account me
daal do, wo dobara download kar lega. Doosra: statement thodi der se banao, 1 March ki subah nahi to thoda baad, taaki
der wale bhi aa jaayen. Ekdam pakki chahiye to banao, verify karo ki kuch chhoota nahi, tab do. Kaunsa raasta, ye
interviewer se poochho: turant chahiye ya ekdam pakki.

**Asli naam:** record se milao = reconciliation (statement ka jod == ledger ka jod?, kadam 10 wala milaan), nayi
statement, dobara download = revised statement (naya version, purana bhi rakha), thodi der se banao = cutoff + grace
window, turant ya ekdam pakki = consistency vs immediacy ka faisla.

```mermaid
flowchart TB
    L["28 Feb ka transaction der se,<br/>statement ban chuki"]:::bad
    M(["Chhotu: statement ko bank ke<br/>record se milao (reconciliation)"]):::pill
    subgraph DR["DO RAASTE (interviewer se poochho)"]
        R1["Jod ke nayi statement,<br/>Ravi dobara download kare"]:::good
        R2["Thodi der se banao: der wale<br/>bhi aa jaayen (cutoff + grace)"]:::good
    end
    L --> M
    M --> R1
    M --> R2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 16. Chhotu aadha kaam karke gira (wahin se utha le)

Chhotu aadha kaam karke gir gaya. Ye Kafka me kai baar ho chuka hai. Chhotu jitna karta hai DB me likhta jaata hai, to
gira to naya chhotu wahin se utha leta hai, shuru se nahi.

**Asli naam:** DB me likhta jaata, wahin se utha le = checkpoint (kaun se khaate ho gaye), jo ban chuka wo dobara nahi
= idempotency (statement id = khaata + mahina, dobara bani to wahi purani file).

```mermaid
flowchart TB
    C["Chhotu aadha kaam karke gira<br/>(worker / consumer)"]:::bad
    subgraph DB["JITNA KARTA, DB ME LIKHTA JAATA"]
        P[("Yahan tak ho gaya<br/>(checkpoint)")]:::pill
    end
    N["Naya chhotu wahin se uthaye,<br/>jo bana wo dobara nahi<br/>(checkpoint)"]:::good
    C --> P
    P --> N
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 17. 9 chhotu khaali, ek laga pada (khaali ladke madad karo)

Kaam khaate ke hisaab se 10 chhotu me baanta. 9 chhotu kaam khatam karke baithe hain, ek bahut der se laga pada hai.
Ye isliye hua kyunki har khaata barabar nahi: aam aadmi ke mahine me 50 transaction, ek bade merchant ke crore. Jab
ladke khaali baithe hain to naye ladke kyun lane? Ek bhara pada hai, baaki khaali, to kaam baant lo. Idhar aao sab,
is bande ki madad karo.

**Asli naam:** ek ke paas bahut kaam = hot key / data skew, khaali ladke madad karo = work stealing (kaam chhote
tukdon me, khaali worker / consumer agla tukda utha le). Naye worker / consumer lagane ki zaroorat nahi.

```mermaid
flowchart TB
    subgraph LD["10 CHHOTU<br/>(worker / consumer)"]
        B["Ek pe bahut kaam<br/>(hot key)"]:::bad
        F1["Khaali baitha"]:::card
        F2["Khaali baitha"]:::card
    end
    W(["Idhar aao sab, is bande ki madad karo<br/>(work stealing)"]):::pill
    OK["Naye ladke nahi laane pade<br/>(work stealing)"]:::good
    F1 --> W
    F2 --> W
    W --> B
    B --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 18. Ek khaata, 5 crore transaction, ek statement (bada aadmi jode)

Wo bada kaam ek hi merchant ka hai: 5 crore transaction, aur statement ek hi banni hai. To ek parchi pe sab mat baitho,
kaam baant do: 20 lakh tu le, 30 lakh tu le. Sab apna hissa karke laaye. Phir ek bada aadmi bulao jo isi kaam me
expert hai, wo sabke tukde jod ke ek statement bana dega. Thoda time lagega, chalega.

**Asli naam:** kaam baant do = map (har chhotu apne tukde ka hisaab), bada aadmi jod ke ek banaye = reduce (saare tukde
order se jod ke ek statement), dono milke = MapReduce.

```mermaid
flowchart TB
    M["Ek merchant: 5 crore transaction,<br/>statement ek"]:::bad
    subgraph KB["KAAM BAANT DO (map)"]
        T1["20 lakh tu le"]:::card
        T2["30 lakh tu le"]:::card
        TN["... baaki"]:::card
    end
    R(["Bada aadmi: sabke tukde jod ke<br/>ek statement (reduce)"]):::pill
    OK["Ek statement, thoda time chalega"]:::good
    M --> T1
    M --> T2
    M --> TN
    T1 --> R
    T2 --> R
    TN --> R
    R --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 19. May wale ko 1 May ka balance chahiye (master register se utha le)

Statement me har line ke saath running balance chhapta hai. May wale chhotu ko pehli line pe 1 May ka opening balance
likhna hai, aur wo April wale ke khatam hone pe hi pata chalega. Matlab kaam baanta, par sab line me lag gaye. To
tukde mahine ke hisaab se do: April wala April, May wala May. Andaze se balance nahi likh sakte, statement galat ho
jaayegi. Aur balance to master register me pehle se likha hai. Intezaar kyun? May wala chhotu master register se 1 May
ka balance utha le, apne notepad me likh le, aur kaam shuru kar de.

**Asli naam:** mahine ke tukde = mahine ke partition, master register me likha balance = balance snapshot (kadam 11
wala: har mahine ke ant ka balance alag likha). Isliye har chhotu apna mahina akela banata, kisi ka intezaar nahi.

```mermaid
flowchart TB
    X["May wale ko 1 May ka balance chahiye,<br/>April wala abhi chal raha"]:::bad
    subgraph MR["MASTER REGISTER ME PEHLE SE LIKHA<br/>(balance snapshot)"]
        B[("1 May ka balance<br/>(balance snapshot)")]:::pill
    end
    A["April chhotu: April<br/>(us mahine ka worker)"]:::card
    M["May chhotu: balance utha ke<br/>notepad me, kaam shuru<br/>(us mahine ka worker)"]:::good
    X --> B
    B --> M
    A -. "intezaar nahi" .-> M
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style MR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 20. Raat 2 baje chhotu ne register gher liya, chai ki payment atki (photocopy se padho)

Raat 2 baje saare chhotu main register se arbon line padh rahe hain. Usi waqt log UPI kar rahe hain, aur ₹50 ki chai
ki payment 20 second atak gayi. Ye kadam 8 wali hi dikkat hai: padhne wale ne register gher liya. To chhotu photocopy
se padhein, main register asli payment ke liye khaali rahe.

**Asli naam:** photocopy se padho = read replica (batch sirf replica pe), main register asli payment ke liye = primary.

```mermaid
flowchart TB
    C["Raat 2 baje saare chhotu:<br/>arbon line padhna<br/>(statement / report job)"]:::card
    U["UPI: 50 ki chai"]:::card
    subgraph PH["PHOTOCOPY SE PADHO<br/>(read replica)"]
        P[("Read replica")]:::pill
    end
    subgraph MR["MAIN REGISTER: ASLI PAYMENT KE LIYE KHAALI<br/>(primary)"]
        M[("Primary")]:::good
    end
    C --> P
    U --> M
    M -. "copy" .-> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style MR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 21. Do branch, dono ne 1000 de diye (jahan khaata khula, wahi kaam kare)

Bank bada ho gaya, ab Mumbai ke saath Frankfurt (Germany) me bhi branch. Dono ka apna register, raat ko dono mila liye jaate. Rahul ke khaate me
1000. Usi pal Mumbai me Rahul ne 1000 nikaale aur Frankfurt me uski card se 1000 ki payment hui. Dono cashier ne apne
register me 1000 dekhe, dono ne de diye, raat ko milaan pe balance -1000. Dikkat ye ki na Mumbai ne Frankfurt ko bataya,
na Frankfurt ne Mumbai ko. Ek raasta hai har baar dono ek doosre ko phone karke milaa lein, par har baar time lagta hai,
aur line vyast ho ya tooti ho to kaam atak jaata, aur user ko rok bhi nahi sakte. Isliye dekho khaata kahan khula tha
(Mumbai). Us khaate ka har kaam Mumbai hi karega: Frankfurt me koi Rahul ke khaate se paisa nikaale to Frankfurt apni
request Mumbai bhej deta hai. Mumbai ne 1000 de diye, balance 0; Frankfurt ki request aayi to Mumbai ne mana kar diya.

**Asli naam:** do branch, dono likh sakti = multi-leader replication · har baar phone karke milao = synchronous
replication · jahan khaata khula wahi kaam kare, baaki request aage bhejein = write affinity / home region · raat ko
-1000 = write conflict (ye business rule ka takraav hai). Isi kahani ka bhai: rate limiter kadam 10
(ghar region), chat (har group ka ek server).

*Asli company:* GitHub me do shehar ke beech network sirf 43 second kata, doosre shehar ka DB bhi primary ban gaya, dono jagah alag likhai ho gayi. Wapas ek karne me 24 ghante lage (Oct 2018). Padh: https://github.blog/news-insights/company-news/oct21-post-incident-analysis/

```mermaid
flowchart TB
    R1["Mumbai: Rahul 1000 nikaale"]:::card
    R2["Frankfurt: card se 1000"]:::card
    F["Frankfurt branch"]:::card
    subgraph HR["KHAATA MUMBAI ME KHULA: HAR KAAM YAHIN"]
        M[("Mumbai register<br/>1000 -> 0<br/>(write affinity / home region)")]:::pill
    end
    R1 --> M
    R2 --> F
    F -- "request Mumbai bhejo<br/>jawab: 0 hai, mana" --> M
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    style HR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    A(["Arpan"]):::pill --> LB["LB"]:::card --> C["Kai counter (app server)"]:::card
    C --> DB[("DB: khaate + ledger (kaato mat, neeche likho)<br/>+ outbox, row lock")]:::pill
    C --> RD[("Redis: balance dikhana, TTL 30 sec<br/>paisa hila: pehle khaali, phir DB, phir naya")]:::card
    DB -- "sync copy" --> REP[("Laptop (replica, Multi-AZ)")]:::card
    DB --> RR[("Photocopy (read replica)")]:::card
    DB --> OB["Relay: outbox padh ke<br/>Ravi ko khabar"]:::card
    DB --> ST(["Statement: raat ka batch,<br/>purana S3 me"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [BANKING_HAND_NOTES.md](BANKING_HAND_NOTES.md)

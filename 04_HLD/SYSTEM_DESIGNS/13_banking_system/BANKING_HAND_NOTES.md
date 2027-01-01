# Banking: hand notes (bank branch)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Mohalle ki bank branch: cashier, aur ek register jisme sabke khaate likhe hain. Arpan apne khaate se Ravi ko 500 bhejta hai, dono ek hi bank me. Paisa na gum ho, na do baar kate, har paise ka hisaab mile.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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

████████████████████████████████████████████████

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

**▸ Arpan ne round me aise bola**

**Arpan:** Mahine / saal ki statement na FR hai na NFR, ye bank ka andar ka kaam hai (RBI se juda), scope me nahi rakh sakte; interviewer se sawaal ke roop me poochh sakte "statement bhi chahiye?". Banking ka kaam almost transaction hi hai, ekdum consistent: sab kate, sab jude. Salary ke din ki bheed NFR nahi, wo alag kaam hai; aise to NFR me LB-vLB sab aa jaayenge.

*Technical me:* statement = scope clarification (poochho), bheed = scaling (design me LB, NFR me nahi), NFR = consistency + audit + tez padhna.

**Scope (Arpan):** Pehle scope tay, warna aage dikkat. Ek hi bank, do bank nahi, isliye saga nahi, seedha transaction. 5 saal ki statement scope se bahar, wo DB me pehle se hai, usse lena-dena nahi.

```
API     POST transfer     -> Arpan se Ravi, rakam      -> paisa gaya (kata + juda)
        GET  balance      -> khaata                    -> abhi ka balance (Redis, na mile to DB)
```

**API (Arpan):** "Simple 2-3 API, koi khaas nahi. Statement scope se bahar, wo koi maangega bhi nahi."

&nbsp;


████████████████████████████████████████████████

**1. Arpan ne parchi di "Ravi ko 500 bhej do". Cashier ne Arpan ke 500 kaate, Ravi me jodne jaata usi pal bijli chali gayi. Arpan ke 500 kat gaye, Ravi ko kuch nahi mila.**

**▸ Arpan ka jawab**

Bhai aisa karo na, mere 500 kat gaye to mujhe 500 wapas de do. Ye hai dikkat: mere 500 kate, Ravi ko kuch nahi mila, to mujhe mere 500 wapas de do na, dikkat hi khatam.

*Technical me:* "mere 500 wapas de do" = transaction rollback (ya dono kaam, ya koi nahi).

**▸ Maan lo pooche saga kyun nahi, aur DB kaunsa**

**Arpan:** Saga isliye nahi le rahe ki saga ke liye do alag DB chahiye; yahan sab same DB me kaam kar raha. Ek se kata, doosre ko mila, ye transactional hai, consistency bhi chahiye, log bhi. Isliye SQL DB prefer karunga, wo bahut cheezein free me deta: ACID, transaction. Aisa nahi ki NoSQL me transaction nahi hota, hota hai; par yahan itna likhna nahi chahiye, JSON type data nahi, row wala data hai: pehli row, doosri row.
**▸ Neeche gaye: shard karoge?**

**Arpan:** Shard nahi karunga. Ek bank ka data itna bada nahi hota. Shard kiya aur Arpan ek machine pe, Ravi doosri pe chala gaya, to ek transaction me kaatna-jodna nahi hoga, jo "paisa na gum ho" wale NFR ke khilaf hai. Phir bhi kabhi likhai bahut badh jaaye to aakhri raasta: account id pe shard.

*Technical me:* ek SQL DB = local ACID transaction; alag shard pe transfer = saga / 2PC; majboori me shard key = account_id (aakhri raasta).

**Asli bank me (sach):**

**Arpan:** Ye bolne me jitna aasaan lagta, utna aasaan nahi. Banking me aksar teen-chaar se paanch din baad paise wapas aate hain; peeche job chalti hongi.

*Technical me:* ek DB = ek transaction (ACID), saga sirf alag DB pe; row data + transaction = SQL; asli refund / reversal = peeche ki reconciliation job (din lag sakte).


████████████████████████████████████████████████

**2. Ravi ko 500 pahunch gaye, par receipt milne se pehle Arpan ki line kat gayi. Use pata nahi chala, usne wahi parchi dobara di.**

**▸ Arpan ka jawab**

Wo cheez hamare paas hai na, humne likh di thi. Bhale hi uski line kati ho, wo dobara bheje, wo log to hamare paas hai. Hum dekh lenge ki 500 chale gaye, to mana kar do: "nahi bhai, 500 tumhare already bhej diye hain."

*Technical me:* "log hamare paas hai, dekh ke mana" = DB me pehle wala record dekh ke dobara mat kaato.

**▸ Maan lo agle din Arpan sach me Ravi ko phir 500 bhejna chahta hai. Diary me pehle se "Arpan se Ravi, 500" hai, cashier use bhi mana kar dega. Wahi purani parchi hai ya nayi, kaise pehchaane?**

**Arpan:** Aisa karo, ek key bana do, ek key le lo. Arpan ne Ravi ko 500 bheje, ab use pata nahi gaye ki nahi, to wo dobara bhejega to usi key ke saath bhejega na, key thodi badlegi, key to same hi hai.

Key kuch aisa rakho jo badle hi na. Maan lo maine ek parchi pe likh diya ki Ravi ko 500 bhejne hain is waqt, aur parchi bank wale ko de di. Mujhe nahi pata gaye ki nahi, to main dobara wahi same parchi dunga.

Wo dekhega: "abe yaar ye to same hi hai, ise kyun wapas bhejna, hatao." Matlab ek key aisi banegi jo do baar transaction me same hi rahegi.

*Technical me:* "key jo badle hi na, same parchi" = idempotency key, "ye to same hi hai, hatao" = key pehle aa chuki to purana jawab (UNIQUE), nayi parchi = nayi key.

**▸ Maan lo wahi key abhi process ho hi rahi hai**

**Arpan:** DB me unique constraint, key ABC123 pehle payment ke saath gayi; retry pe wahi key aayi to insert fail. Aur agar server abhi process hi kar raha hai to bhi reject kar dega ki ye bhi process ho rahi hai, dobara nahi.

*Technical me:* unique key + "IN_PROGRESS" bhi ek jawab (doosri request ruk jaaye, dohra kaam nahi).


████████████████████████████████████████████████

**3. Branch me do counter. Arpan ke khaate me 600. Ek hi pal me do parchi, Netflix 500 aur UPI 500, alag counter pe. Dono cashier ne 600 dekha, dono ne kaat diya, balance -400.**

**▸ Arpan ka jawab**

Ise ek hi order me kar lo, dekhna aur kaatna ek hi order me. Jisne pehle 600 dekha, wo pehle kaat de: Netflix ke 500 turant kat gaye, ab account me 100 rupaye hain, to agla counter 600 nahi, 100 dekhega. Ek kar do, aur doosre wale ko 600 dikhne nahi chahiye.

*Technical me:* counter = do alag request (server) · "dekhna aur kaatna ek order me" = ek query me check + kaato (`balance - 500 WHERE balance >= 500`), "doosre ko 600 dikhne nahi chahiye" = row lock.

**▸ Maan lo ek hi pal me do parchi: counter 1 pe "Arpan se Ravi 500", counter 2 pe "Ravi se Arpan 300". Counter 1 ne Arpan ka khaata pakda, Ravi ka maang raha; counter 2 ne Ravi ka pakda, Arpan ka maang raha. Dono ek doosre ka intezaar, koi nahi hilta.**

**Arpan:** Dono counter wale apna-apna khaata pakad ke khade, na ye chhodta na wo. Do raaste hain. Pehla: main Ravi se bolunga "chal bhai, hum dono ek hi line me lagenge, ek hi counter pe", to ek ke baad ek kaam hoga.

Doosra: main bolunga "koi baat nahi, pehle mere khaate se kaat ke Ravi me daal de". Wo ho gaya to khaata free, phir doosri parchi bhi ho jaayegi. Aur ye atkan sirf ek hi bank ke DB ke andar hota hai, alag bank me nahi.

User ko kabhi pata nahi chalta: DB khud tod deta hai, app dobara chala deta hai, Arpan ke 500 aur Ravi ke 300 dono chale jaate hain.

*Technical me:* "dono ek doosre ka khaata pakad ke baithe" = deadlock. "ek hi line, ek counter" = ek ke baad ek (serialize); 10 counter bane rahein aur phir bhi na atkein, uske liye har counter pehle chhota account number pakde (lock ordering). "pehle ek poora, phir doosra" = DB atkan pakadta hai (deadlock detection), ek parchi rollback, doosri poori, phir pehli dobara (retry).

**▸ Maan lo bank me roz 1 crore transfer, sab ek hi line me lage to Priya ka Amit ko bheja paisa bhi Arpan-Ravi ke peeche khada, bank dheema.**

**Arpan:** Ek counter thodi hai, bank me hazaron counter hain. Jo do account ek doosre ke saath kar rahe, unko alag-alag kar dunga: Arpan-Ravi ek saath aa jaao, Priya-Amit ek saath, ye ek saath, ye ek saath.

Aisa nahi ki sab meri line ke peeche khade hon; yahan ek group, yahan ek group. Sabke kaam 50 counter pe dhadadhad chalenge, koi kisi ko nahi kaat raha.

Maan le main papa ko paise bhej raha aur papa mujhe, bilkul saath me.

Online me main kya karunga: Arpan ke paas papa ko bhejne ke utne paise hain to uske chale jaayenge, papa ke paas Arpan ko bhejne ke utne hain to wo bhi; dono ke turant ja sakte hain.

Offline me group wali cheez: sab group tod do, Arpan-Ravi ek saath, Priya-Amit ek saath.

*Technical me:* "jo do takra rahe sirf unki line" = taala sirf un khaaton pe (per-account lock, row lock), baaki transfer saath-saath; kaam account ke hisaab se baanto (partition by account).
Aur counter ek group ke liye nahi bana: Arpan aur Ravi ka kaam ek counter pe khatam hua to usi counter pe agla group aa jaayega, Priya-Amit aa jaao.

Ek counter pe do group ki line bhi lag sakti hai, aur group me teen bhi ho sakte hain (Arpan, Ravi, Priya ek doosre ko bhej rahe hon).

Counter hisaab-kitaab se chalega; aisa nahi ki ek-ek group ka karke baithe raho, itne counter kaun bithayega.

Hum dekh rahe ki andar system kaise kaam karega.

*Technical me:* "counter pe group ki line, kaam khatam to agla" = thode workers / consumers, har group ek counter pe (account ke hisaab se counter tay, queue per counter), counter ek group pe bandha nahi (worker / consumer pool).

**Ek aur raasta (round, Netflix 500 + UPI 500, alag server pe):**

**Arpan:** LB kahin bhi bhej sakta. Sticky bhi kar sakte ki ek hi server pe jaaye, par chhodo, ek server pe bahut load padega aur ek second me wahan bhi dono aa sakti. Lock lagao aur kaato, ek-ek karke: pehli andar gayi, dekha balance >= hai, haan to kaato, bache 100. Doosri aayi, dekha >= hai? Nahi, 100 hai, paisa nahi katega, Netflix renew nahi hoga. Atomic transaction: lock lagao, kaato, aage badho, ek-ek karke.

*Technical me:* "lock lagao, ek-ek karke, pehle dekho phir kaato" = row lock (`SELECT ... FOR UPDATE`) · sticky = sticky session (yahan kaam nahi, ek server pe bhi dono aa sakti).

**▸ 3e. Har user ki DB me ek row. Lesson khatam hote hi us row me agle reminder ka time likhte hain: (1) row pe lock (2) doosri service se user ki streak laao (network call, 10 ms) (3) reminder ka time nikaalo (4) likho, lock chhodo. Saturday subah bheed me reminder 20 minute late. DB chal raha, koi query dheemi nahi.**

**Arpan:** Lock lagane ki zaroorat hi nahi. Select aur update kar lo, jaise banking me karte hain.

**▸ Lock hata diya. Ravi ne ek lesson phone pe kiya, ek laptop pe. Dono ne row me 3 padha, dono ne 4 likh diya. Laptop ko kaise pata chale ki row badal chuki?**

**Arpan:** Phone jab change karega to bata dega. Maan lo mere paas ek register hai, maine usme kuch change kar diya. Ab koi aadmi wahi register lene aaya, to main kahunga "bhai, is register me ab changes ho gaye". Wo bolega "thank you bhai, bata diya, warna mujhe pata hi nahi padta".

Ise optimistic locking kehte hain: phone ne version number badal diya, laptop ko pata chal gaya.

**▸ Sirf ginti badhani ho to?**

**Arpan:** Phone se aaye ya laptop se, hume bas +1 karna hai. Ek parchi rakh lo: 3 tha, 4 kiya, phir 5 kiya. Baaki sab jagah baad me update kar denge.

**▸ Reminder 6 PM tha. Phone ne 8 PM likh diya. Laptop ne purana 6 PM dekh ke 7 PM nikaala, row ne mana kar diya. Ab laptop kya kare?**

**Arpan:** Apna purana phaad ke phenk de. Maine library se ek book li aur 6 mahine wahi padhta raha. 6 mahine baad parchi leke gaya, wo bole "ye book to ab hum rakhte hi nahi". To parchi phaad ke phenk, library me ja, dekh nayi book kaunsi aayi, usme se le.

**▸ 5 log hamesha ek saath likhne aayein, aur har baar 4 ko parchi phaadni pade?**

**Arpan:** Optimistic locking iske liye thodi hai, har baar version badal jaayega. Har baar phaad ke mat phenko. Mera aur meri wife ka joint account hai: usne 1000 daale, maine 500. Bank mere 500 phaad ke thodi phenk dega. Pehle 0 tha, 1000 aaye, phir 500 aaye, total 1500, dono ke mobile me dikh gaya.

Register me bhi wahi: maine likha, 5 log aaye, unhone mere neeche likh diya. Mera likha koi nahi phaadta.

*Technical me:* lock pakad ke network call = baaki sab line me, isliye call lock ke bahar · "register me changes ho gaye" = version number (optimistic locking): `UPDATE ... SET version = 8 WHERE version = 7`, 0 row badli to beech me koi likh gaya · "+1" = `lessons = lessons + 1`, version bhi nahi chahiye · "phaad ke phenk, nayi dekh" = dobara padho + retry · "mere neeche likh diya" = append-only ledger (kadam 4). Takkar kabhi-kabhi ho to version, hamesha bheed ho to ledger.

*Asli company:* Duolingo me yahi hua: taale ke andar network call thi, reminder 20 minute se zyada late. Version laga ke transaction ~16 ms se 1 ms ke andar aaya; nuksaan ye ki retry me kiya kaam bekaar jaata (Dec 2025). Padh: https://blog.duolingo.com/optimistic-locking/

*Asli company:* GitHub me bhi yahi galti: pehle DB me write, phir kai second ka lookup, tab tak DB connection pakda raha, pool bhar gaya, ~43% merge fail. Fix: lookup write se PEHLE (Oct 2026). Padh: https://github.blog/news-insights/company-news/github-availability-report-october-2026/


████████████████████████████████████████████████

**4. Hafte baad Ravi aaya: "Arpan ke 500 mile hi nahi". Register me sirf aaj ka balance, purana number har baar kaat ke naya likha. Saabit kaise karein?**

**▸ Arpan ka jawab**

Ek alag diary rakh lo, usme kaato mat, uske neeche bas likhte jao, jodte jao. Ya ek copy me do column bana lo: ek me update likhte ja rahe, koi dikkat nahi, lekin doosre me update mat karo, 500 kaato mat, neeche likhte jao: Ravi me +500 hua, yahan se -500 hua. To kabhi koi dikkat nahi. Main bol raha hoon do alag cheez rakho.

*Technical me:* register = balance wali table · "alag diary, kaato mat, neeche likhte jao" = ledger (append-only), "+500 / -500" = double-entry, "ek column me update" = balance column, alag.

**▸ Maan lo pooche ledger kaunsi dikkat solve karta**

**Arpan:** Ledger kisi dikkat ko solve nahi kar raha; ledger ek audit record hai. Sab cheez DB me pehle se hai, logs me hai. Ledger ek book jaisa: kal RBI ka audit aaya to main DB me query chala-chala ke nahi dhoondhunga, ledger ki copy de dunga. RBI bank ka DB nahi maangta; RBI apna audit karta, bank apna, dono ledger milaate hain.

*Technical me:* ledger = append-only audit trail (regulator / reconciliation ke liye), balance ka sach ussi se jodke milta.

**▸ Neeche gaye: ledger kahan, RBI ko kya**

**Arpan:** Ledger koi alag duniya nahi, isi DB me ek alag table hai, aur balance ke saath usi commit me likhi jaati hai. RBI ko na DB ki copy dete, na seedha +500 / -500 wali line; jaise teacher batata hai assignment kaisa banna chahiye, waise RBI ki guideline hoti hai, aur us format ki report ledger se bana ke dete hain.

*Technical me:* ledger = usi DB me append-only table, same transaction.


████████████████████████████████████████████████

**5. Paisa jaate hi Ravi ko khabar deni thi. Cashier ne paisa bheja, aur ladke ko "Ravi ko khabar do" bolne se pehle bijli chali gayi. Ladke ko pata hi nahi ki kisko khabar deni hai.**

**▸ Arpan ka jawab**

Jo kuch yaad nahi rehta kisi ko, to likh lo na bhai. Hum bhi to yahan likh rahe hain kyunki mujhe kal yaad nahi hoga, same to same cashier ke saath hai. Kahin likh lo, logs me likh lo. Ab cashier kabhi bhi aaye ya jaaye, wo likha hai, agli baar koi bhi ladka aayega to wo pahuncha hi dega.

*Technical me:* "jo yaad nahi rehta, likh lo" = outbox (hamare DB ki table, paise ke saath usi transaction me; bijli gaye to bhi row bachi), "koi bhi ladka aaye, pahuncha dega" = relay.

**▸ Neeche gaye: outbox me kya likha**

**Arpan:** Outbox ek table hai: har transfer ke saath ek line "sms_sent = false". Relay baar-baar dekhta, jahan false hai wahan khabar bhejta aur true kar deta; SMS service giri ho to bhi line padi rahegi, wapas aayi to chala jaayega.

*Technical me:* outbox row + status flag, relay uthata, at-least-once.


████████████████████████████████████████████████

**6. Mahine ki 1 tareekh, sabki salary, poora mohalla branch me. Roz ki bheed ke liye jitne counter the (kadam 3c) wo kaafi the, aaj unpe line sadak tak.**

**▸ Arpan ka jawab**

Cashier badha do. Ek cashier tha, 10 cashier kar do, 10 counter kar do. Bheed badh gayi, kaam khatam, paisa hazam. Aam taur pe bhi yahi hota hai: bank me ek counter pe bheed hai to hum doosre counter pe jaate hain, movies me bhi same, har jagah same.

*Technical me:* "10 cashier, 10 counter" = kai service machine, "doosre counter pe jaate" = LB khaali machine pe bheje.

**Arpan (dheema chalega, galat nahi):** Bank ke server kabhi-kabhi down rehte; dheema chale lekin consistent rahe. Aisa nahi ki system available rakhein aur kuch bhi, kahin bhi dikha dein.

*Technical me:* consistency > availability (CP), bheed pe dheema / "baad me try" chalega, galat balance nahi.

**Ek aur jawab (Arpan, round):** Balance hamesha available dikhe, ye mushkil hai; bank ke server bhi kabhi dhokha dete hain. Availability se pehle consistency chahiye, taaki chizein galat na dikhein; isliye SQL: Postgres, jo ACID follow karta hai.


████████████████████████████████████████████████

**7. Cashier 10 ho gaye, par register abhi bhi ek hi. Raat ko branch me aag lagi, register jal gaya.**

**▸ Arpan ka jawab**

Use kahin store karwa lo na, kai jagah store karo. Maan le meri ek important copy hai, usme kuch notes likh rakhe hain. Main use office me chhod gaya, raat me office me aag lagi, wo notes kho jaayenge na. Nahi, main aisa nahi karunga: main use laptop me save kar lunga aur laptop ghar le jaaunga. Ab us copy me aag lage chahe kuch bhi ho, mere laptop me to mera saamaan hai.

*Technical me:* "laptop me save, ghar le jaao" = replica doosri jagah (Multi-AZ).

**▸ Maan lo laptop me shaam ko ek baar save karta hai. 2 baje copy me zaroori line likhi, 3 baje aag. Copy kab likhi jaani chahiye?**

**Arpan:** Jaise hi maine copy pe likha, turant laptop pe likh lo na, dikkat hi khatam. Hamare paas proof ho gaya, ab office me aag lage chahe kuch bhi. Matlab wo cheez tab tak pakki nahi jab tak wo mere laptop me nahi aati. Copy pe likh liya, use turant laptop pe lao, phir pakka maano.

*Technical me:* "turant laptop pe, tabhi pakka" = sync copy, "shaam ko ek baar save" = async (aakhri likha kho jaata).


████████████████████████████████████████████████

**8. Salary ke din sab sirf balance dekhne aa rahe. Saare cashier register pe jhuke, jo sach me paisa bhejne aaya uska kaam atka.**

**▸ Arpan ka jawab**

Alag-alag cheez kar lo. Jo sirf dekhne aa rahe unko sirf dikhao, jo karne aa rahe unko sirf karao, alag-alag baant do. Register uske liye khaali chhodo jo waqai kuch kaam kar raha hai. Us register ki photocopy bana do, photocopy ek alag desk pe rakh lo. Jo sirf padh raha, dekh raha, kuch update nahi kar raha, use photocopy pe bhej do. Jo kuch likh raha, use main register pe le aao.

*Technical me:* "photocopy alag desk pe" = read replica, "main register likhne walon ke liye" = primary.


████████████████████████████████████████████████

**9. Photocopy main register se thodi peeche chalti hai. Arpan ne abhi 500 bheje, turant photocopy desk pe gaya, wahan purana balance. Ghabra ke dobara bhej diya.**

**▸ Arpan ka jawab**

Use pehle thodi der main file se padho na. Jisne update kiya, use turant main file pe padho. Thodi der baad jab wo replica pe sync ho jaayega, phir wahin se padh lo. Har cheez ka system hai yahan.
Instagram pe bhi yahi hota: profile photo update ki, turant refresh kiya to purani photo dikhi, thodi der baad nayi.

*Technical me:* "jisne update kiya, thodi der main file se" = read-your-writes (primary se padhna), "sync ho jaaye to wahin se" = phir read replica. Instagram me "photo update ki, refresh pe purani" = replication lag (nayi photo leader me, refresh pe padhna copy se jo abhi peeche).

**▸ Maan lo "thodi der" ke baad photocopy pe wapas bhejna hai. Bank ko kaise pata chale ki photocopy me Arpan ka 500 aa gaya?**

**Arpan:** Replica khud bata de ki "haan bhai, main sync ho gaya, ab mujh pe traffic bhej sakte ho, mere paas sab hai". Ya ek chhotu bitha do jo isse poochhta rahe "tu sync hua ya nahi"; haan bola to Arpan ko wapas replica pe bhej do.

*Technical me:* "replica khud bataye / chhotu poochhta rahe" = replica apni sync position bataye (replication lag ka check).

**▸ Maan lo main register kabhi band nahi hota, Priya, Ravi lagaatar likh rahe. Photocopy kabhi "poori sync" nahi hogi. To chhotu kya poochhe?**

**Arpan:** Ek point rakh lo ki yahan tak sync hua. Maan lo 100 likhai aayi, Arpan ki 100vi hai, usme 500. Replication 99 tak pahuncha to mera 500 abhi nahi aaya, replica se nahi padhna. 100 tak pahuncha to mera 500 aa gaya.

Mujhe apna 100 chahiye; mere peeche Ravi, Priya, Elon Musk kuch bhi kar rahe ho, lena-dena nahi. To replica bhai, jab tu Arpan tak pahunch jaaye to bata de; Ravi tak pahunche to Ravi ka, Priya tak to Priya ka.

Jaise main primary hoon, register padhta ja raha aur peeche page pass karta ja raha; mera padhna tez, wo thoda peeche kyunki dene-lene me time lagta.

Main poochhun "kahan tak padha?", main 500 page padh chuka, wo bole 450, koi dikkat nahi, padhta rahe.

Maan le DB abhi 1000 pe hai aur replica bole "main 980 pe hoon", to pata lag gaya 20 peeche hai; agli baar poocha to 30 peeche, 40 peeche, bas yahi.

*Technical me:* register = primary DB · "replica bataye kahan tak pahunchi, 1000 me 980 = 20 peeche" = replication lag (replica apni position batati), "mujhe apna 100 chahiye" = Arpan ki likhai tak pahunchi to replica se, nahi to primary se (andaza nahi, seedha check).

**▸ Maan lo aur neeche chalein: photocopy khud "980 tak" bataye, ya chhotu poochhta rahe, dono me kaunsa? Photocopy hi atak gayi to?**

**Arpan:** Dono sahi hain, dono me trade-off hai. Main DB me abhi 1000 likha hai. Chhotu replica se poochhe "main me 1000 hai, tu kahan tak?", replica bole "980 tak". Ya yahi baat replica khud bata de "main 980 tak pahunch gaya".

Replica khud bataye to ek kadam kam, beech me koi nahi. Par replica beemar pad gaya, bahut zyada lag, kuch bhi hua aur wo khud bata hi nahi pa raha, to primary sochega replica theek chal raha hai.

Chhotu ho to wo turant pakad lega "replica jawab nahi de raha, mar gaya, replica hai hi nahi, to kisse poochh rahe". Chhotu wala ek extra kadam hai, aur chhotu beemar pade to doosra chhotu taiyaar rakhna padta.

*Technical me:* replica khud bataye = replica apni position bhejti (kam kadam, par replica atki ho to chup rehti, pata der se chalta); chhotu poochhe = poll / health check (ek kadam zyada, par jawab na aaye to turant pata, replica band). Dono sahi, trade-off.

**Ek aur raasta (round, photocopy ki jagah Redis: 500 bheje, Redis me abhi purana 600, Arpan ne ghabra ke dobara bheja):**

**Arpan:** Redis rakhna sahi, har baar balance DB se nahi la sakte. Koi din me 10 baar balance dekhe to 10 query maarne ka kya fayda. Update aaye to cache invalidate karo, cache khaali, khatam; phir DB me transaction, phir naya balance Redis me rakh do, agli request cache se hit. Balance har pal thodi badalta, isliye ye chal jaata. 30 sec baad TTL udega, dobara bharega. Padhna zyada ho to cache lagao, likhna zyada ho to Redis ka fayda nahi; banking me dono hain, par balance dekhne wale bahut zyada. 30-40 lakh me 15 lakh roz sirf balance dekhte, wo Redis se gaye to din me 15 lakh query DB pe kam. 1 tareekh ko 1 lakh me se 70 hazaar sirf salary dekhne aaye to 70 hazaar query DB pe kyun; Redis me rakho, wahin se do. Kuch log kahenge primary se padh lo; AWS RDS ke liye ye kuch nahi, par wo kaam karna hi kyun.

*Technical me:* "pehle cache khaali, phir DB, phir naya cache me" = write pe cache invalidation + refill · "padhna zyada to cache" = read-heavy pe cache · TTL = safety · balance Redis me TTL = cache-aside.

**▸ Maan lo interviewer bole "Redis ki zaroorat hi nahi, kyun le rahe ho?"**

**Arpan:** Main apna tark dunga: bahut log sirf dekhne aate, 50 lakh me 30 lakh sirf dekhne aa rahe to 30 lakh query bekaar ki extra. Redis me rakh lo; update aaye to pehle cache invalidate, phir DB, phir naya. Ye nahi bolunga ki "nahi nahi, hum galat kar rahe". HLD me koi ek sahi answer nahi. Haan, Kafka laga deta to wo galat hota. Wo kahe "Redis chhodo", to theek hai sir, replica laga lo, koi dikkat nahi. Replica failover ke liye bhi rakhte: likhne ka ek, padhne ke 1-2 replica, failover bhi aur padhna bhi. Jinhone read replica lagaya wo Redis nahi lagayenge, jinhone Redis lagaya wo replica nahi, aisa nahi; dono apni jagah sahi, kisi ko galat nahi bol sakte.

*Technical me:* Redis vs read replica = dono read scaling ke raaste (trade-off, galat koi nahi) · replica = failover + read.

*Ek baat pakki:* paisa KAATTE waqt balance Redis se kabhi nahi; "600 hai ya nahi" DB me lock ke saath (kadam 3). Redis sirf app pe balance DIKHANE ke liye. Is scale pe akela read replica (kadam 8) bhi chal jaata; Redis us ke upar ek parat.

**▸ Maan lo Arpan ne kuch likha hi nahi, salary aayi aur wo sirf refresh kar raha: pehle 80,000, phir 30,000, phir wapas 80,000. Har baar alag photocopy pe gaya, koi 0 second peeche, koi 20.**

**Arpan:** Same user ko hamesha same line me bhejo, jaise ladies hamesha ladies wali line me jaati hain.

*Technical me:* "same user same line" = sticky: user id ke hash se hamesha wahi replica. Balance thoda purana ho sakta hai, par ek baar 80,000 dikha to peeche nahi jaata, kyunki ek replica sirf aage badhti hai (monotonic read). Nuksaan: wo replica giri to doosri pe jaana padega, aur wo zyada peeche hui to ek baar purana dikh sakta hai.

*Asli company:* Shopify judi hui saari read ko ek hi id deta hai, usi ke hash se hamesha wahi replica (2021). Padh: https://shopify.engineering/read-consistency-database-replicas


████████████████████████████████████████████████

**10. Raat ko kisi bank wale ne main register me Arpan ka balance haath se 100 ki jagah 600 kar diya, diary (ledger) me koi line nahi. Agle din Arpan ne 600 nikaal liye.**

**▸ Arpan ka jawab**

Use main ledger se milwao na. Asli to ledger hai. Arpan ka balance koi bhi haath se update kar dega, wahan dikkat hai. Apna jo main hai wo ledger se hai: ledger me hum sab cheez likh rahe, -500 +500, ye hai asli sach, na ki wo column jo galti se koi bhi update kar de.

*Technical me:* "ledger se milwao" = raat ka milaan (reconciliation), "asli sach ledger, column nahi" = ledger = source of truth, balance bas copy.

**▸ Neeche gaye: milaan me farak mila to**

**Arpan:** Har raat ek job chalao, wo bhi replica pe taaki main register pe bojh na pade. Har account ka balance uske ledger ki saari plus-minus line jodke milao; poore bank ka jod zero aana chahiye. Farak mila to job khud theek nahi karegi: pehle alert bajao, us account ko roko, dekho kyun hua, aur aakhir me hamesha ledger hi jeetega, kyunki column to koi bhi galti se badal sakta hai.

*Technical me:* replica pe reconciliation job, jod = 0 check; farak = alert + account freeze + jaanch (khud theek nahi); ledger = sach.


████████████████████████████████████████████████

**11. Arpan ka khaata 5 saal purana, ledger me hazaaron line. Har raat milaan ke liye 5 saal ki line shuru se jodna bhaari, raat khatam par jod poora nahi.**

**▸ Arpan ka jawab**

Data tod do na bhai. 5 saal purana data thodi badlega, wo same hi rahega. Maan liya maine ek mahine me 10,000 ka kharcha kiya, wo 10 mahine purana hai, ab wo badlega thodi. Mahine ke mahine me tod do, kaam khatam.

Arpan ne January se March tak itna kharch kiya, jud gaya, mil gaya. March se April tak itna kiya, use jod do. Pichhle mahine ka khaata thodi change kar sakte hain, agle mahine ka khaata badalta rehta hai. Pichhle ka dekh ke tod do, tod ke likh do, dikkat khatam.

*Technical me:* "mahine ke mahine tod do" = mahine ke partition, "pichhla jud gaya, likh do" = snapshot (mahine ka total), "purana data badlega nahi" = purani line immutable.


████████████████████████████████████████████████

**12. 5 saal me diary itni moti ki branch ki almari me jagah nahi. Niyam (maan lo): purani line phenk nahi sakte, 10 saal rakhni hain.**

**▸ Arpan ka jawab**

Use apne bank ki jagah main office me bhej do. Hamara chhota bank hai, meri branch mere shehar me hai, uski koi main jagah to hogi na, head office. Use wahan bhej do, wahan safe rahega. Data kahin gaya nahi.

*Technical me:* "head office me bhej do" = purana ledger S3 me (sasta, lambe time ke liye), "data kahin gaya nahi" = archive, phenka nahi.


████████████████████████████████████████████████

**13. Head office me purani diary ek godown (almari wala kamra) me rakhi hai. Ijazat wala aadmi hi us godown me ja ke "Arpan -500" ko "Arpan -50" kar de.**

**▸ Arpan ka jawab**

Uski multiple copies rakh lo. 3-4 copy alag-alag chupchap kahin aur kone me daba do, taaki wo sab na badal paaye, ek hi badal paaye. Usne ek file badal bhi di to doosri copy me same data hoga.

Aakhir me paancho file milao: ek me hi -500 ki jagah -50 hai, baaki me nahi, matlab isne chhedchhaad ki hai. Aur ek aur kar sakte hain: version ka lock laga do, ki wo file koi change hi na kar sake.

Maan le wo ek tarah se kohinoor heera hai: na koi chhoo sakta, na chhed sakta, na badal sakta. Use aisi jagah taala maar do: ye main data hai, ise koi nahi badlega, wo chupchap wahin pada rahega.

*Technical me:* taala = koi badal na sake (lock) · "kai copy chhupa ke, milao" = copies (doosri jagah) se chhedchhaad pakadna, "version ka lock" = versioning, "kohinoor, koi badal na sake" = purana ledger badla na ja sake (write-once lock).

**▸ Neeche gaye: godown ka pehla taala**

**Arpan:** Pehla taala: godown me har koi nahi ghusega, sirf jiske paas ijazat hai. Par ijazat wala bhi badal sakta hai, isliye upar wala copies + version lock.

*Technical me:* pehle access control, andar wale ko write-once lock / versioning rokta.

&nbsp;

## Mahine ki statement (billions of records)

(Ye alag sawaal hai, bade bank ka: crore khaate, arbon transaction. Upar wala ek bank ka design yahan bada ho jaata.)

**Scene:** Bank ke crore khaate, arbon transaction. Har customer ki har mahine ki statement banni hai, aur 31 March ko sab ek saath maangte hain. Peeche kaam karne wale = chhotu.


████████████████████████████████████████████████

**14. 31 March ko ek hi din 1 crore log statement maangne aa gaye. Statement tab banni shuru hui jab maangi, sab atke.**

**▸ Arpan ka jawab**

Pehle ye poochho ki statement turant chahiye kya, aur kya turant ban bhi sakti hai. Kafka me daal ke magic se turant nahi banti, time lagta hai. To intezaar mat karo ki user aaye tab banayenge. Peeche chhotu laga do: January ki January me, February ki February me bana ke rakh do. 31 March ko jo bhi aaye, Ravi ho ya Shubham, utha ke turant de do.

*Technical me:* "pehle se bana ke rakh do" = precompute (batch job), "peeche chhotu" = background worker / consumer (Kafka se kaam baanta), "turant chahiye kya" = pehle requirement poochho.


████████████████████████████████████████████████

**15. 28 Feb raat ka transaction der se aaya. Ravi ki Feb statement tab tak ban chuki thi, shayad bhej bhi di.**

**▸ Arpan ka jawab**

Statement banane ke baad ek chhotu use bank ke record se milaye ki sach me sahi hai. Phir bhi koi transaction baad me aaya, to do raaste hain. Pehla: use jod ke nayi statement bana do aur Ravi ke account me daal do, wo dobara download kar lega. Doosra: statement thodi der se banao, 1 March ki subah nahi to thoda baad, taaki der wale bhi aa jaayen. Ekdam pakki chahiye to banao, verify karo ki kuch chhoota nahi, tab do.

*Technical me:* chhotu = reconciliation job · "record se milaye" = reconciliation, "nayi statement, dobara download" = revised statement, "thodi der se banao" = cutoff + grace window, "turant ya ekdam pakki" = consistency vs immediacy.


████████████████████████████████████████████████

**16. Chhotu aadha kaam karke gir gaya.**

**▸ Arpan ka jawab**

Ye Kafka me kai baar ho chuka. Chhotu jitna karta hai DB me likhta jaata hai, gira to naya chhotu wahin se utha leta hai.

*Technical me:* chhotu = worker / consumer · "DB me likhta jaata, wahin se utha le" = checkpoint, jo ban chuka wo dobara nahi = idempotency.


████████████████████████████████████████████████

**17. 10 me se 9 chhotu kaam khatam karke baithe hain, ek bahut der se laga pada hai. Uske paas bahut saara kaam.**

**▸ Arpan ka jawab**

Jab ladke khaali baithe hain to naye ladke kyun lane? Ek bhara pada hai, baaki khaali, to kaam baant lo. Idhar aao sab, is bande ki madad karo.

*Technical me:* "ek ke paas bahut kaam" = hot key / data skew, "khaali ladke madad karo" = work stealing.


████████████████████████████████████████████████

**18. Wo bada kaam ek hi merchant ka hai: 5 crore transaction, aur statement ek hi banni hai.**

**▸ Arpan ka jawab**

Ek parchi pe sab mat baitho, kaam baant do: 20 lakh tu le, 30 lakh tu le. Sab apna hissa karke laaye. Phir ek bada aadmi bulao jo isi kaam me expert hai, wo sabke tukde jod ke ek statement bana dega. Thoda time lagega, chalega.

*Technical me:* ek parchi = ek hi worker / ek jagah · "kaam baant do" = map, "bada aadmi jod ke ek banaye" = reduce, dono milke = MapReduce.


████████████████████████████████████████████████

**19. Statement me har line ke saath running balance. May wale chhotu ko 1 May ka opening balance chahiye, jo April wale ke khatam hone pe hi pata chalega.**

**▸ Arpan ka jawab**

Tukde mahine ke hisaab se do: April wala April, May wala May. Andaze se balance nahi likh sakte, statement galat ho jaayegi. Aur balance to master register me pehle se likha hai. Intezaar kyun? May wala chhotu master register se 1 May ka balance utha le, apne notepad me likh le, aur kaam shuru kar de.

*Technical me:* chhotu = us mahine ka worker, master register = balance snapshot · "mahine ke tukde" = mahine ke partition, "master register me likha balance" = balance snapshot (kadam 11 wala "pichhla jud gaya, likh do").


████████████████████████████████████████████████

**20. Raat 2 baje saare chhotu main register se arbon line padh rahe hain. Usi waqt log UPI kar rahe hain, aur ₹50 ki chai ki payment 20 second atak gayi.**

**▸ Arpan ka jawab**

Iska jawab pehle bahut jagah de chuka hoon. Chhotu photocopy se padhein, main register asli payment ke liye khaali rahe.

*Technical me:* chhotu = statement / report job · "photocopy se padhein" = read replica (kadam 8 wala "photocopy ka alag desk"), "main register asli payment ke liye" = primary.


████████████████████████████████████████████████

**21. Bank bada ho gaya, ab Mumbai ke saath Frankfurt (Germany) me bhi branch. Dono ka apna register, raat ko dono mila liye jaate. Rahul ke khaate me 1000. Usi pal Mumbai me Rahul ne 1000 nikaale aur Frankfurt me uski card se 1000 ki payment hui. Dono cashier ne 1000 dekhe, dono ne de diye. Raat ko milaan hua to balance -1000.**

**▸ Arpan ka jawab**

Sabse pehle dekho Rahul ne khaata kahan khulwaya tha, maan lo Mumbai me. Bank multi region hai, har jagah hai. Dikkat kyun hui?

Ek hi time pe yahan bhi aaya, wahan bhi aaya, na tune mujhe bataya na maine tujhe. Ek raasta: har baar dono ek doosre ko phone karke milaa lein (sync).

Par uski keemat hai: har baar doosre ko phone karna, faltu time lagta, aur kabhi phone line vyast ho ya connection bekaar ho to dikkat; aur user ko rok bhi nahi sakte. Isliye: jis branch me khaata khula, uska har kaam wahi kare.

Frankfurt me koi Rahul ke khaate se paisa nikaale to Frankfurt apni request Mumbai bhej de, Mumbai batayega. Dono taraf se request aayegi to bhi ek hi server pe jaayegi. Mumbai me 1000 nikle, balance 0.

Usi waqt Frankfurt ne request bheji, Mumbai ne kaha "0 hai, mat nikalne de, koi Mumbai me nikaal ke le gaya".

*Technical me:* "do branch, dono likh sakti, raat ko milaan" = multi-leader replication, "har baar phone karke milao" = synchronous replication (dheema, line tooti to atka), "jahan khaata khula, wahi har kaam kare, baaki request aage bhejein" = write affinity / home region, "raat ko dono mile, -1000" = write conflict (business rule ka takraav).

*Asli company:* GitHub me do shehar ke beech network sirf 43 second kata, doosre shehar ka DB bhi primary ban gaya, dono jagah alag likhai ho gayi. Wapas ek karne me 24 ghante lage (Oct 2018). Padh: https://github.blog/news-insights/company-news/oct21-post-incident-analysis/

&nbsp;

Poora design = [13_banking_system.md](13_banking_system.md)

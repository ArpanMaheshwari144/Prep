# News aggregator: hand notes (Arpan News, Inshorts jaisi)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan ne apni news app kholi, "Arpan News". Apna reporter koi nahi, khabar bahar ki 5000 site se aati hai.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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

████████████████████████████████████████████████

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

**FR / NFR kahan se:** hawa se nahi aate. Upar ki dikkat chain dekh ke nikale; har FR / NFR line ke aage likha hai wo kis kadam ki dikkat se aayi.

&nbsp;


████████████████████████████████████████████████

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

████████████████████████████████████████████████

**1. NDTV, Times, Cricbuzz jaisi 5000 site kabhi bhi khabar daalti hain. Ravi 9 baje khole to 8:55 wali "India ne match jeeta" dikhe. Khabar aayegi kaise?**

**▸ Arpan ka jawab**

Ek dabba rakh lete hain jo har jagah se khinchega. Maine apne ladke se bola: chhotu, main in jagahon se news padhta hoon, saari khabar utha ke ek dabbe me daal de, main wahan se padh lunga.

*Technical me:* "chhotu" = fetcher (har site se khabar khinchne wala), "dabba" = DB.


████████████████████████████████████████████████

**2. Chhotu akela, 5000 site, ek site pe 2 second = ek chakkar 3 ghante. 8:55 wali khabar 11 baje pahunchi.**

**▸ Arpan ka jawab**

Bahut saare chhotu rakh le. Aur khabar pehle se taiyaar rakh, ek chhoti parchi me, sab wahin se padh lein. Jaise akhbaar me saari khabar ek saath aati hai, jo achha lage padh lo.

*Technical me:* "bahut saare chhotu" = kai fetcher ek saath, "chhoti parchi" = Redis me taiyaar feed (cache).

**▸ Maan lo koi site band hai ya bahut dheemi**

**Arpan:** Har site ka fetch parallel hoga, timeout hoga, aur har site ka circuit breaker: koi site fail ho gayi to circuit breaker hai hamare paas. Aur peeche queue hai jo backlog aur spike sambhal sakti hai.

*Technical me:* per-source timeout + circuit breaker (ek dheemi site baaki ko na roke), queue = backlog / spike buffer.
**▸ Neeche gaye: site wapas aayi to**

**Arpan:** Site 10 minute baad wapas aayi to ekdam poora load nahi daalna; pehle thodi-thodi request, chal gayi to dheere-dheere poora. Tab tak doosre source se khabar le aao.

*Technical me:* circuit breaker half-open, dheere-dheere load badhao.

**DB kaunsa:** Arpan (21-Nov): News me consistency honi chahiye: khabar kahan se laa rahe, title, URL, category, time, ye sab theek chahiye. Isliye shuruaat Postgres (ya MySQL) se karunga, Cassandra ekdum se nahi ghusa sakta.

Kaunsa DB, iska jawab FR se milega: interviewer bole "likhai bahut hai, 50,000 fetcher, har fetcher 100-1000 khabar laa raha, har minute DB me update", tab write-heavy hai aur Cassandra ka sense banta.

Bole "padhai zyada, likhai me itni dikkat nahi", to Cassandra lunga hi nahi, Postgres se kaam chal jaayega. Badi companiyan dono rakh sakti: ACID wala bhi aur NoSQL bhi (key-value / JSON me khabar ka title, khabar).

*Technical me:* shuruaat = Postgres (row: title, url, category, time, consistency); FR me write-heavy aaye = Cassandra; dono saath = polyglot persistence.

**Arpan (5-Dec round):** shuruaat 100 site se, Postgres aaram se; Cassandra chalana mehnga. Site 5000-10,000 aur likhai sach me bahut ho tab DynamoDB / Cassandra (JSON me khabar). User ki login + pasand Postgres me. (1 khabar / sec = roz ~86 hazaar, itna Postgres le leta.)

**▸ Maan lo chhotu 7 ke paas 100 site thi, aur wo beech me mar gaya.**

**Arpan:** Ye Twitter ke worker / consumer 7 jaisa hai. Har chhotu thodi-thodi der me bolta rahe "main zinda hoon". Kuch der tak awaaz nahi aayi to main samajh jaata hoon chhotu 7 gaya, aur uski 100 site baaki chhotuon me baant deta hoon. Is tarah koi site bina dekhe nahi chhoot-ti.

*Technical me:* "main zinda hoon" = heartbeat, "main site baant deta" = coordinator (chhotuon ko kaam baantne wala, load balancer nahi), kaam ka reassignment (lease khatam to doosra le).

**▸ Maan lo chhotu 7 ka net 20 second atka, wo mara nahi tha, aur uski site turant chhotu 12 ko de di. Net aaya, ab dono wahi 100 site utha rahe.**

**Arpan:** Pehli baat, ekdam se chhotu 12 ko nahi de sakte. Thodi der intezaar karenge, net aaya to wapas chala jaayega. Chhotu 7 nahi aaya, khatam, chhotu 12 wahan se aage continue karega. Phir chhotu 7 aaye to wo replication wali baat hai: leader mar gaya to doosra leader, purana leader wapas zinda ho to wo dobara leader nahi banta. Same yahan.

*Technical me:* "thodi der intezaar" = lease / heartbeat timeout, "purana wapas aaye to malik nahi" = fencing (har naye malik ka bada number, jaise epoch; purane number ki baat nahi maani jaati).


████████████████████████████████████████████████

**3. 50 chhotu. Ravi ki feed me ek khabar 40 baar: 2 chhotu ek hi Cricbuzz se laaye, 38 alag site se alag shabdon me.**

**▸ Arpan ka jawab**

Chhotu ke paas ek bada aadmi rakh: "ye dobara hai, hatao, pehle aa chuki". Par "India jeeta, Kohli ki century" aur "Kohli ki shaandaar century, India jeeta" me shabd alag hain, hubahu wala check nahi pakdega. To wordings dekh lo: dono me Kohli, century, India, jeeta hai, to same khabar, hata do; nahi to rakh lo.

*Technical me:* chhotu = fetcher · "bada aadmi" = dedup, "hubahu same" = URL / title ka hash, "wordings dekh lo" = shabd milaan (near-duplicate check).

**Isi dikkat ki doosri baat:**

**Arpan:** Ek hi khabar baar-baar repeat ho rahi to duplicate hata sakte, dedup: paanch source pe ek hi khabar ho to ek hi laao. Jaise Bloom filter use kar sakte, usse repetition nahi hogi; aur category me baant sakte, tag: sports, politics.

*Technical me:* Bloom filter = "ye pehle dekha?" ka tez jawab (thodi jagah me; kabhi-kabhi galat "haan", "nahi" hamesha sahi), category tag.

**Ek aur misaal (Arpan, 5-Dec round):** do chhotu ek hi Cricbuzz se wahi link laaye: link hi key, dono same to ek baar feed me, doosri phenko.

*Technical me:* URL dedup.


████████████████████████████████████████████████

**4. Bada aadmi akela, har khabar ko hafte ki 5 lakh khabron se milata, 1 minute ek khabar. Line lambi, 8:55 wali 10:30 pe.**

**▸ Arpan ka jawab**

Chhotu ko faltu khada mat kar. Khabar Kafka me daal (stadium wali kahani) aur chhotu apna kaam karta rahe. Peeche workers / consumers dupe hata ke feed / DB / Redis me rakhte rahenge. Aur har dupe nahi hatega, kabhi aa jaayega, jaise Instagram feed me bhi aata.

*Technical me:* "isme daal, chalta rahe" = Kafka (chhotu = producer), "peeche workers" = consumer group, "har dupe nahi hatega" = dedup best effort, trade-off maana.


████████████████████████████████████████████████

**5. Ravi ko cricket, Priya ko tech, par sabki ek parchi. Aur 9 baje 1 crore log ek saath.**

**▸ Arpan ka jawab**

Khabar category ke hisaab se baant do, jise jo pasand wahi do. 1 crore ke liye bahut saare server, aur ek banda jo sabko manage kare: tere pe 10 load, tere pe 5, agli request tere paas.

*Technical me:* "category me baant" = har khabar pe category, user ki pasand DB me, "manage karne wala banda" = load balancer.

**▸ Neeche gaye: chunav ke din sab ek hi khabar padh rahe**

**Arpan:** Server badhao, aage LB. Yahan likhna kuch nahi, sab wahi result padh rahe, to primary pe hit bekaar, replica se padhwao.

*Technical me:* read replica.

**▸ Maan lo Priya ne teen category chuni: tech, cricket, business. Use EK feed dikhani, upar sabse nayi.**

**Arpan:** Alag-alag teen parchi rakhne ka koi matlab nahi. Ek parchi pe sabki pasand likh lunga: Priya ko tech, business, cricket; Rahul ko ye teen.

Khabar aayi, maine apna algorithm chala ke chhaant liya: ye tech ki, ye cricket ki, ye business ki. Shabdon ki list hogi (iPhone, AI), word by word dekhte hain, to kabhi non-tech bhi chali jaayegi, hota bhi hai.

Khabar to sabki ek hi hai: AI launch hua to poori duniya ke liye, Rahul aur Priya ko alag khabar thodi.

Pasand dekh ke us category ki parchi se khabar (har user ki alag feed nahi, sabki ek category parchi, kadam 8), taaki app kholte hi turant dikhe; neeche scroll karo to apne aap load.

Login hai to pasand ke hisaab se, category chunne ka option; login nahi to bas normal khabar. Ye FR me likh sakte.

*Technical me:* "pasand ki ek parchi" = user preference store, "shabdon ki list se chhaanto" = keyword-based classification (category tag), "category ki parchi" = category feed (ek key, kadam 8; har user me push nahi), "neeche scroll pe load" = pagination / infinite scroll, "login nahi to normal khabar" = logged-out default / trending feed.

**▸ Neeche gaye: chhotu kya laaye**

**Arpan:** Chhotu ko sirf pasand wali khabar nahi bolunga, wo saari laata; chhaantna peeche, phir pasand se feed.

*Technical me:* fetcher pasand nahi dekhta, category baad me (ingest ke baad classification).


████████████████████████████████████████████████

**6. Priya app kholti hai. Chhotu site pe jaata hai ya parchi se deta hai?**

**▸ Arpan ka jawab**

Parchi worker / consumer banata (chhotu sirf khabar Kafka me daalta, kadam 4). Naya banda aaya, pehle din pasand poochi: tech. To pehli baar DB se laao (thoda time chalega) aur parchi me rakh do. Roz tech hi dekh raha to wahi pehle se saamne rakho, pasand badle to DB se. Aur jis site se khabar la rahe wo band ho to 5 sec, 10 sec baad dobara try; na khule to chhodo, baaki site chalti rahengi.

*Technical me:* chhotu = fetcher, parchi = Redis feed · "pehli baar DB, phir parchi" = cache-aside, "5 sec, 10 sec baad dobara" = retry + backoff, ek site band = baaki pe asar nahi.

**▸ Neeche gaye: parchi khaali aur lakhon log ek saath**

**Arpan:** Sab DB pe nahi jaayenge: ek hi request DB jaaye, saari khabar la ke parchi me rakh de, baaki ruk ke parchi se le lein.

*Technical me:* cache stampede -> single flight / lock.


████████████████████████████████████████████████

**7. Priya ki parchi 8 baje bani. 9:05 iPhone ki khabar DB me gayi. 9:10 Priya ko parchi se purani feed, iPhone nahi.**

**▸ Arpan ka jawab**

Nayi khabar aate hi tech walon ki feed me daal do. Aur milaan: har tech wale ki parchi me aaj ki badi khabar hai na? Chhoot gayi to DB se le ke seedha feed me.

*Technical me:* parchi = Redis feed · "aate hi feed me" = likhte waqt push, "milaan" = check job.


████████████████████████████████████████████████

**8. 50 lakh tech wale, har ek ki apni parchi, har minute 20 khabar = 10 crore likhna. Workers / consumers peeche.**

**▸ Arpan ka jawab**

Worker / consumer pe faltu load kyun? Sab tech wale hain, sabko same khabar; Tesla launch hua to sabke liye hai, aisa nahi Arpan ke liye hai Ravi ke liye nahi. 50 lakh alag parchi bekaar. Saari tech khabar ek parchi me, app khule to wahin se.

*Technical me:* "ek tech parchi" = category ka ek feed (ek key), likhna ek baar, padhte waqt user ki pasand se.

**▸ Arpan ka doosra jawab (5-Dec round)**

**Arpan:** Pehle seedha raasta: Twitter jaisa har user ki feed me push. 100 se 1 lakh log tak aaram se chalta. Bheed 50 lakh hui to 50 lakh x 20 = 10 crore likhai har minute, tab ek parchi. Twitter me har ek ki follow list alag, isliye wahan har ek ki feed; news me category sabki ek.

*Technical me:* fan-out on write (chhoti bheed) -> category feed (badi bheed).


████████████████████████████████████████████████

**9. Tech parchi ek dabbe me. 9 baje iPhone launch, 10 lakh request / sec, dabba (maan lo) 1 lakh sambhalta. Cricket wale dabbe khaali.**

**▸ Arpan ka jawab**

Do tareeke: tech ke dabbe badha do, ya kal match nahi to cricket wale dabbon me bhi tech parchi daal do, aadhi request wahan se. World Cup hota to cricket dabba chahiye tha. Teeno aapas me baant lo.

*Technical me:* parchi = tech feed ki key, dabba = Redis node · "dabbe badha do" = aur Redis node, par us pe bhi tech ki copy (ek key ek hi node pe rehti, akela node load nahi baant-ta), "cricket dabbe me tech ki copy" = garam key ki copies, load baant.


████████████████████████████████████████████████

**10. Tech parchi 3 dabbon me. iPhone khabar sirf A me pahunchi. Priya ko A se dikhi, refresh pe B se gayi to gayab.**

**▸ Arpan ka jawab**

Garam khabar do-teen dabbon me daalo. A ke paas hai, B ke paas nahi, to B bhi rakhe. Do me likho, do se padho: A-B, A-C, B-C, koi bhi do.

*Technical me:* "do me likho, do se padho" = quorum (3 me W=2, R=2, kam se kam ek me taaza). Redis copies khud ye nahi karti; app do me likhe aur do se padhe (Cassandra jaisa DB ye khud karta).

**▸ Arpan ki ek aur misaal (aunty aur teen bande)**

**Arpan:** Teen bande A, B, C. Khabar sirf A ko di, aunty B se poochh ke chali gayi, B ke paas thi hi nahi. A-B dono ko di to aunty C se poochh gayi. Isliye do me rakho, do se poocho: aunty kisi bhi do se poochhe, ek ke paas jawab zaroor.

*Technical me:* quorum, 3 me W = 2, R = 2.


████████████████████████████████████████████████

**11. Worker / consumer ne khabar DB me likhi, parchi me daalne se pehle mar gaya. Doosra worker / consumer DB me dekh ke dupe samjha, hata di. Khabar kisi ko nahi dikhi.**

**▸ Arpan ka jawab**

Gadbad parchi se pehle hui. DB se pehle mara to dikkat nahi, doosra daal dega, dupe check + unique constraint hai. To ek status rakh: "DB me daali", "parchi me daali". Beech me gira to agla status dekh ke kaam aage badha dega. Ek tarah ki logging.

*Technical me:* parchi = Redis feed · "status" = khabar ka state (DB me -> feed me), agla worker / consumer adhoora kaam poora karta; "logging" = outbox wali soch (outbox = DB ki table, kaam ke saath usi transaction me likhi).


████████████████████████████████████████████████

**12. App ko 6 mahine ho gaye. Roz 5000 site se ~1 khabar / sec, photo ke saath. "Khabar" table mota, disk ka bill har mahine badh raha, feed banate waqt itne bade table me chhaantna dheema. Par Ravi aur Priya 2-3 din se purani khabar kabhi kholte hi nahi.**

**▸ Arpan ka jawab**

Sabse pehle FR me tay karo ki purani khabar kab tak rahegi. Jaise main akhbaar padhta hoon, ghar me akhbaar jama hote rehte hain.

Aaj ka padh liya, wo dheere-dheere raddi ban jaata hai, phir raddi me bech dete hain, ghar me nahi rakhte. Same yahan: purani khabar mote register me rakhne ka matlab nahi.

Shard karna sense nahi banata: shard tab karo jab dono hisse ka data kaam me aa raha ho. Ek mahine purani khabar kaun dobara padhta, koi nahi. Koi bolega partition kar do, usse bhi fayda nahi; jab tak DB me padi hai, matlab nahi.

Ek saal purani khabar kaun padhega? Use mote register se nikaalo, panna nikaal ke alag rakh do.

*Technical me:* "FR me tay kab tak" = data retention policy, "raddi, register se nikaal ke alag" = archival (purana data DB se hata ke sasti jagah, jaise S3 / cold storage); jo data padha hi nahi jaata uska shard / partition bekaar.

**Ek aur misaal (Arpan, 5-Dec round, bina poochhe khud):** 2022 ki Kohli century kaun padh raha; delete nahi, S3 me archive, DB se hatao.


████████████████████████████████████████████████

**13. Ravi ne search me "Kohli century" likha. Server mote register me 7 din ki lakhon khabron ki poori likhai me ek-ek karke "Kohli" dhoondh raha, Ravi 8 second se gola dekh raha.**

**▸ Arpan ka jawab**

Main Elasticsearch add kar dunga. Elasticsearch apne aap me alag design hai. 7 din me sach me bahut khabar, Kohli ki dhoondhne me bahut time lagega; aisa nahi ki har din ka partition karo. Elasticsearch search index bana ke khud dhoondh lega. Andar kaise kaam karta wo Elasticsearch jaane, uska design hum nahi bana rahe.

**▸ Neeche gaye: ES kya deta**

**Arpan:** Worker khabar likhte hi ES ka index bhi update kare. Search pe ES sirf milti khabar ke number deta, poori khabar register ya parchi se.

*Technical me:* ES doc id lautata, content DB / cache se, index async.

**▸ Maan lo headline alag-alag shabdon me**

**Arpan:** Koi "Kohli ne century maari", koi "aaj Kohli ki shatakiya paari". Hamari company khabar banati nahi, bahar se laati hai, aur sabki headline alag. To sabki jad nikaalo: Kohli century. Mere paas 10 paper aaye, 5 me almost wahi baat, likhne ka andaaz alag. Koi aaya "Kohli ki century?", maine kaha haan maari, ye le 5 paper, isme sab likha hai kab maari.

*Technical me:* Elasticsearch = alag search index (black box, PSP jaisa) (bana-banaya: AWS OpenSearch / Elastic Cloud; hum sirf sikhate kya aur kaise dhoondhna, Foundations 12); koi pooche to: har shabd ke saamne khabar ki list, jaise kitaab ke peeche ka index ("Kohli" -> khabar 3, 7, 9), isliye poori likhai nahi padhni padti (inverted index); "sabki jad" = stemming / synonyms (analyzer), "ek baat ke 5 paper ek saath" = milti-julti khabar ka group (clustering, kadam 3 jaisa).

**▸ Maan lo headline me ekdum "Kohli century" likha, khabar 9:00 pe register me gayi, feed me turant dikhi. Ravi ne 9:00:20 pe search kiya, kuch nahi mila; 9:02 pe mil gayi.**

**Arpan:** Feed mote register se banti, isliye turant dikhi. Elasticsearch alag dabba hai, us tak abhi baat pahunchi nahi, isliye search me nahi aayi.

Do raaste: (1) register aur Elasticsearch ko sync me rakho, khabar aaye to register me likho aur Elasticsearch me bhi bhar do, dono ek saath.

(2) feed turant, Elasticsearch peeche-peeche, search me kuch second ki der; user 20 second ruk lega, dikkat nahi. Dono raaste sahi. Search kitna ruk sakta, FR me tay.

Sync job fail ho jaaye to alert lagao, failover karo ya dobara bharo.

**Arpan (phir, wahi baat khol ke):** Pehle mujhe laga Elasticsearch bas ek API service hai; diagram dekh ke pata chala ye alag dabba hai aur feed alag dabba, tab jawab apne aap aa gaya.

Do raaste: (1) pehle dono ko sync me rakho, phir feed dikhao; 30-40 sec me dono sync, to khabar khulte hi search me bhi turant.

(2) search pe gola ghuma do (user 10-15 sec ruk leta), peeche sync chalta rahe, sync hua aur result aa gaya. Kaunsa, ye requirement: user kitne second ruk sakta.

Elasticsearch ko hum batate hain kya aur kaise dhoondhna; andar kaise karta, wo Elasticsearch jaane.

*Technical me:* mota register = DB, alag dabba = Elasticsearch · "dono me ek saath bharo" = dual write, "peeche-peeche" = async indexing (eventual consistency), "kitni der chalegi, FR me" = search lag tay, "sync fail to alert" = alert + reindex.

&nbsp;

Poora design = [08_news_aggregator.md](08_news_aggregator.md)

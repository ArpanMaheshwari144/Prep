# TECH BLOGS: ek jagah, design ke hisaab se

Office me khaali time ho to ek din ek link. Interviewer poochhe to bol sako: "LinkedIn ne apne blog me ye likha tha".
Naya link mile to yahin, apne design ke neeche, ek line me jodo. Sirf company ka blog / official docs, code ka link nahi.
Section design number ke order me hain (01, 02, 06, 10 ...). Naya design aaye to uska section sahi number pe banao; ek design ka sab maal ek hi section me.

## Sab ek jagah (poori duniya ka maal, topic ke hisaab se)
- awesome-scalability: https://github.com/binhnguyennus/awesome-scalability (padhne wala page: https://binhnguyennus.github.io/awesome-scalability/)
- awesome-engineering-articles: https://github.com/ashishps1/awesome-engineering-articles

## Company ke ghar (poora blog, ghoomne ke liye)
- Netflix: https://netflixtechblog.com/
- LinkedIn: https://www.linkedin.com/blog/engineering
- Uber: https://www.uber.com/blog/engineering/
- Discord: https://discord.com/category/engineering
- Stripe: https://stripe.com/blog/engineering
- Spotify: https://engineering.atspotify.com/

## 01 URL shortener · 03 Twitter feed
- Twitter Snowflake: Cassandra khud unique ID nahi banata, kai machine pe takraav -> 64-bit ID = time + machine number + counter, bina central DB, time se lagbhag sorted ("unique ID kaise banaoge?") (2010): https://blog.x.com/en/engineering/announcing-snowflake · notes: 01 URL kadam 7, 03 Twitter kadam 7, 14 Chat kadam 12
- Notion, Postgres sharding: ek DB bhar gaya -> pehle din hi bahut saare chhote hisse (logical shards), kai hisse ek almari (DB machine) pe; almari badhe to poore hisse uthao, hissa kabhi nahi badalta ("almari badhane pe mod se sab hile to?") (2021): https://www.notion.com/blog/sharding-postgres-at-notion · notes: 01 URL kadam 8f
- Shopify, pagination (relative cursor): apps poora catalogue page number se kheenchti (page=25&limit=100); DB 2500 row padhta aur pehli 2400 phenk deta, isliye offset jitna bada utna dheema: test shop pe offset 1 lakh pe 2.2 sec (har baar 1 lakh row padh ke phenkni padti). Aisi queries ne saare DB connection gher liye, to usi DB pe baithi doosri dukaanein bhi dheemi ya timeout. Fix: page number nahi, aakhri id yaad rakho aur uske baad se lo; ~5 ms, kyunki index (id ka primary index) seedha wahan le jaata. Jaal: title pe sort kiya aur title unique nahi to sirf title yaad rakhne se record chhoot jaata, isliye title + id dono yaad rakho, dono pe index. Nuksaan: seedha page 50 pe kood nahi sakte. Feed (03, kadam 18) me isi se scroll ke beech naye post aane pe wahi post dobara nahi dikhte ("offset ya cursor? feed me kaunsa aur kyun?") (Aug 2019): https://shopify.engineering/pagination-relative-cursors

## 02 Rate limiter
- Honeybadger: ek customer ki spike se sabka outage, per-customer limit ye nahi batati ki server kitna jhel sakta -> CPU 85% paar load shedding (65% pe sab wapas), pichhle minute se sabse zyada badha wo pehle bahar ("server bhar gaya to pehle kise hatao?") (2026): https://www.honeybadger.io/blog/load-shedding/ · notes: 02 Rate limiter kadam 9
- GitHub (Nov availability report): Actions DB naye region me, wahan rate limit counter alag scope pe gina to limit chhoti padi, services bina backoff retry karti rahi, 65% workflow run atke -> traffic ka hissa purane region wapas ("multi-region me counter kahan rakhoge? retry me backoff kyun?") (2026): https://blog.github.com/news-insights/company-news/github-availability-report-november-2026/
- GitHub, Redis rate limiter: shared Memcached me limiter ki key evict, client ko jaldi naya window; phir replica se padha to reject par header me Remaining 5000 -> alag Redis (key se shard, Lua atomic), reset ka time app khud rakhe, reject ka header pehle check se ("counter replica se padhoge to kya galat ho sakta hai?") (2021): https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/ · notes: 02 Rate limiter kadam 11
- Stripe, 4 limiter: had sirf "second me kitni" nahi, "ek waqt pe kitni chal rahi" bhi (concurrent limiter), bhaari endpoint pe user baar-baar retry karke aur dabata; upar se poore server ke load shedder ("lambi request pe rate limit kaafi kyun nahi?") (2017): https://stripe.com/blog/rate-limiters · notes: 02 Rate limiter kadam 12

## 06 Payment
- Razorpay: UPI payment fail kyun hote -> business decline (galat PIN, balance kam) vs technical decline (bank down, der se jawab), doosra raasta sirf technical pe kaam ka ("payment fail ho to retry / doosra PSP kab?") (2024): https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/
- Stripe idempotency key: retry pe double charge -> client har charge ke saath unique key, retry pe wahi, server pichhla result lautaye; retry me 2^n backoff + jitter ("double charge kaise rokoge?") (2017): https://stripe.com/blog/idempotency · notes: 06 Payment kadam 4
- Airbnb, Orpheus: PSP timeout ke baad retry se double payment -> 3 hisse (DB me request, phir call DB chhue bina, phir jawab + retry ho sakta ya nahi), 5xx retry / validation nahi, key sirf master DB se ("PSP timeout ke baad retry karein ya nahi?") (2019): https://medium.com/airbnb-engineering/avoiding-double-payments-in-a-distributed-payments-system-2981f6b070bb · notes: 06 Payment kadam 4

## 10 Cache / Redis
- StarSling: Redis 2 min me wapas, par worker ka client "failed" state me atka aur health check hara, 4 ghante 24 min naye job nahi chale -> client mare to code khud naya connect kare, lagatar 5 min Redis fail to health check laal ("neeche wali service gir ke wapas aaye to? health check kya dekhe?") (dev.to pe, CTO ke postmortem pe based) (2026): https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp
- Facebook memcache leases: hot key ke miss pe hazaar request DB pe (thundering herd) -> miss pe ek ko lease token (ek key pe 10 sec me ek), wahi cache bhare, baaki ruk ke padhein; DB peak 17K se 1.3K query/sec, stale set bhi ruka ("cache stampede kaise rokoge?") (NSDI paper) (2013): https://www.usenix.org/conference/nsdi13/scaling-memcache-facebook · notes: 10 Cache kadam 6
- Uber CacheFront: conditional update me pata nahi kaun si row badli, cache me purani value TTL (5 min) tak -> Flux (CDC) binlog padh ke badli rows ka cache seconds me theek, row ka timestamp = version (Lua se check); 99.99% consistent, 4 crore+ read/sec ("DB update hua, cache me purana kaise na dikhe?") (2024): https://www.uber.com/blog/how-uber-serves-over-40-million-reads-per-second-using-an-integrated-cache/ · notes: 10 Cache kadam 5

## 11 Google Docs
- Cloudflare: 4 crore+ Git repo, ek branch pe do push ek saath -> har repo ka apna Durable Object (andar SQLite), ek waqt me ek likhai, ek jeete doosra saaf mana, lock service nahi ("ek cheez pe do likhai ek saath, kaun jeetega?") (2026): https://blog.cloudflare.com/scaling-artifacts-to-40-million-repos/ · notes: 11 Docs kadam 4
- Figma multiplayer: ek object pe kai log ek saath -> har doc ka apna server process, har property alag, server pe aakhri pahuncha wo jeeta (order server ka); OT nahi liya, asli CRDT bhi nahi; text "AB" + "BC" ka "ABC" nahi banta ("OT ya CRDT, conflict kaise suljhaoge?") (Evan Wallace ki site pe copy) (2019): https://madebyevan.com/figma/how-figmas-multiplayer-technology-works/ · notes: 11 Docs kadam 3

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale
- Canva: neeche wali service fail, sab message DLQ me jaate -> worker har message ke baad fail rate ginta, set point (5%) paar to kam message uthaye, theek hote hi full speed; 32.5 ghante me DLQ me sirf 22 ("consumer ke neeche wali service down ho to?") (2026): https://www.canva.dev/blog/engineering/worker-backpressure-part-1-how-we-taught-our-queue-workers-to-slow-down/ · notes: 12 Kafka kadam 9
- Slack: job seedha Redis queue me, DB dheemi to Redis ki memory bhari, na daal sake na nikaal -> aage Kafka (durable), JQRelay rate limit se Redis me bhare, rok bhi de; peak 33,000 job/sec ("queue ki memory bhar jaaye to?") (2017): https://slack.engineering/scaling-slacks-job-queue/ · notes: 12 Kafka kadam 1
- Teleport: loop me har baar naya semaphore, cap 1 hote hue bhi 2 kaam saath chale (P model checker ne pakda) -> semaphore ek baar shuru me banao, sab share karein ("consumer me ek saath kitne kaam, limit kaise lagaoge?") (2026): https://goteleport.com/blog/verifying-program-correctness/
- Uber retry aur DLQ: ek message baar-baar fail, offset commit nahi, peeche line atki -> alag retry topics (har level apna delay), offset commit, aakhir me DLQ; DLQ se pehle retry topic me wapas ("ek message baar-baar fail ho to line kaise na atke?") (2018): https://www.uber.com/blog/reliable-reprocessing/ · notes: 12 Kafka kadam 8
- Segment, exactly-once (lagbhag): mobile retry se ~0.6% event duplicate -> messageId = partition key, worker RocksDB me id dekh ke purani skip, input commit tabhi jab key disk pe pakki; asli exactly-once "pretty much impossible" ("consumer duplicate kaise rokoge, commit pehle ya DB write?") (2017): https://www.twilio.com/en-us/blog/insights/exactly-once-delivery · notes: 12 Kafka kadam 6
- Datadog, Kafka consumer: zstd on karte hi consumer crash (batch khul ke kai GB), ek kharab batch poora partition roke; lag offset me bekaar -> batch limit khule size pe, apna Rust client; lag time me (commit ke saath ingest ka time) ("consumer lag kaise naapoge, offset me ya time me?") (2025): https://www.datadoghq.com/blog/engineering/streaming-platform-kafka-custom-abstractions.md · notes: 12 Kafka kadam 10
- Honeycomb: DR drill ke baad cleanup me brokers hate, kai partition bina leader -> "dirty" leader banana pada, offset peeche gaye; padhne wala offset ko apni progress maanta tha to atka -> aakhir poora Kafka naye cluster pe ("ek partition ki saari copy chali jaaye to C ya A? consumer apni position sirf Kafka me rakhe ya apne store me bhi?") (Dec 2025, report Feb 2026): https://www.honeycomb.io/blog/incident-report-exercises-cleanups-and-evacuations · notes: 12 Kafka kadam 2c

## 13 Banking system
- Duolingo, optimistic locking: reminder system (comeback) lesson ke baad user ki row me reminder schedule likhta; har update user ki row pe poore waqt taala (row lock) rakhta. Taale ke aadhe se zyada waqt network call me jaata (streak jaise user details laana), to baaki transaction line me khade; reminder 20 minute se zyada late, Saturday subah ki bheed me sabse bura. Fix: bina taale padho, naya schedule banao, likhte waqt row ka version milao; version badal gaya to dobara padh ke retry. Transaction ~16 ms se 1 ms ke andar, kyunki ab koi taale ka intezaar nahi karta; takkar kam thi to retry bhi kam. Nuksaan: retry me kaam bekaar jaata, aur batch na ho paane se commit load badha. Rollout feature flag se, dheere-dheere ("pessimistic ya optimistic lock? taale ke andar network call kyun nahi?") (Dec 2025): https://blog.duolingo.com/optimistic-locking/

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages
- WhatsApp: ek server pe kitne khule taar? -> ek FreeBSD server (24 core, ~96 GB) pe Erlang, 22,77,845 TCP connection ek saath, CPU 41.9% idle, 27 GB free; bas kernel socket limit badhai (maxsockets 24 lakh) ("ek server kitne websocket connection jhelega?") (2012): https://blog.whatsapp.com/1-million-is-so-2011 · notes: 14 Chat kadam 3

## 15 Uber
- Uber H3 (sheher ko hexagon ke dabbon me baanto): https://www.uber.com/us/en/blog/h3/
- Uber Muttloader: Oct 2020 me ek region ka DB gira, failover wala region bhi overload -> prod ka asli traffic kam instance pe mod ke pehle dekho failover ka load jhelega ya nahi ("ek region gir jaaye to?") (2026): https://www.uber.com/us/en/blog/validating-production-failovers/

## Elasticsearch (Foundations 12 · Yelp / news / e-com / YouTube)
- Uber: Search platform kaise bana (Elasticsearch se shuru): https://www.uber.com/ca/en/blog/evolution-of-ubers-search-platform/
- Uber: real-time predictions ELK se (Elasticsearch, Logstash, Kibana): https://www.uber.com/us/en/blog/elk/

## 18 Netflix
- Open Connect (Netflix ka apna CDN, ISP ke andar dabba): https://openconnect.netflix.com/en/
- Open Connect overview (PDF, chhota): https://openconnect.netflix.com/Open-Connect-Overview.pdf
- Netflix model serving: model Java app ke andar JNI se, threads / memory ke liye app se ladta, GPU nahi -> alag inference service (Triton), classical ML / deep learning / LLM ek raaste, default remote; hop ~2 ms p50, ~10 lakh req/sec ("recommendation model kahan aur kaise chalega?") (2026): https://netflixtechblog.com/inference-in-netflixs-model-serving-from-classical-ml-to-llms-28ba6b9b08f1

## Deploy / rollout (har design ka "deploy kaise karoge" wala sawaal)
- LinkedIn (InfoQ pe, LinkedIn ki talk se): 5 lakh+ bare-metal server pe badlav galat gaya to sab pe asar -> apna Kubernetes, har data centre 20 zone, badlav ek-ek zone, galti ho to ~5% pe asar ("deploy kaise karoge?") (2026): https://infoq.com/news/2026/12/linkedin-kubernetes-bare-metal

## Design se bahar (jaankari)
- TOTP: authenticator ka number bina net ke kaise chalta (chaabi + ghadi): https://datatracker.ietf.org/doc/html/rfc6238

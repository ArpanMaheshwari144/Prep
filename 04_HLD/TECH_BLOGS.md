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

## Ho chuke: hamari main file + hand notes me hain (dobara yahan mat lao)
> Naya blog scene-mock ho ke main file me gaya to upar se hata ke sirf naam yahan likho. Link + baat us kadam me milegi.

```
01 URL            Twitter Snowflake (7)  ·  Notion logical shards (8f)
02 Rate limiter   Honeybadger load shedding (9)  ·  GitHub Redis limiter (11)  ·  Stripe 4 limiter (12)
03 Twitter        Twitter Snowflake (7)  ·  Shopify cursor pagination (18)
06 Payment        Stripe idempotency key (4)  ·  Airbnb Orpheus (4)
10 Cache          Uber CacheFront (5)  ·  Facebook memcache leases (6)
11 Docs           Figma multiplayer (3)  ·  Cloudflare Artifacts, 4 crore repo (4)
12 Kafka          Slack job queue (1)  ·  Honeycomb leaderless (2c)  ·  Segment exactly-once (6)
                  Uber retry + DLQ (8)  ·  Canva backpressure (9)  ·  Datadog consumer (10)
14 Chat           WhatsApp 2M connections (3)  ·  Twitter Snowflake (12)
```

## 01 URL shortener
- Instagram sharded ID: alag ID server nahi, ID Postgres ke andar hi (har shard me PL/pgSQL) -> 64 bit = 41 time (ms) + 13 logical shard + 10 sequence, to ek shard pe ek ms me 1024 ID (10 bit = 1024) ("ID me shard number kyun?") (page pe date nahi): https://instagram-engineering.com/1cf5a71e5a5c

## 02 Rate limiter
- GitHub (Nov availability report): Actions DB naye region me, wahan rate limit counter alag scope pe gina to limit chhoti padi, services bina backoff retry karti rahi, 65% workflow run atke -> traffic ka hissa purane region wapas ("multi-region me counter kahan rakhoge? retry me backoff kyun?") (2026): https://blog.github.com/news-insights/company-news/github-availability-report-november-2026/
- Cloudflare sliding window: har request ka log rakhna mehenga -> sirf do counter, pichhle minute ka bacha hissa jodo (42 x 0.75 + 18 = 49.5); 40 crore request pe sirf 0.003% galat, kyunki traffic window me lagbhag barabar faila hota ("log vs do counter, memory vs accuracy?") (Jun 2017): https://blog.cloudflare.com/counting-things-a-lot-of-different-things/
- PostHog: IP wala limiter LB ke peeche, sabka IP ek dikha, ~97% /flags request 429; 429 pe alert nahi tha to pakadne me 62 min -> LB ka X-Forwarded-For se asli IP ("limit ki key kya, sab proxy ke peeche ho to?") (Oct 2025, apni handbook ka post-mortem): https://posthog.com/handbook/company/post-mortems/2025-10-21-feature-flags-recurring-outages.md

## 06 Payment
- Razorpay: UPI payment fail kyun hote -> business decline (galat PIN, balance kam) vs technical decline (bank down, der se jawab), doosra raasta sirf technical pe kaam ka ("payment fail ho to retry / doosra PSP kab?") (2024): https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/
- Lyft fake payment provider: test card ya poora pass ya poora fail, beech ka case (auth ho gaya, capture fail) test hi nahi hota -> nakli provider, scenario me har step ka nateeja, latency, decline code, kaunse attempt pe retry ("payment ke beech wale failure kaise test karoge?") (Nov 2026): https://eng.lyft.com/beyond-test-cards-a-fake-payment-provider-for-testing-at-scale-c69dddadb115
- Shopify resilient payments: idempotency key retry ki poori muddat tak unique (aam taur pe 24 ghante); random UUID ki jagah ULID (shuru me time, to naya key B-tree ke aakhir me judta), ek system me INSERT 50% tez; timeout chhote, circuit breaker ("idempotency key UUID ya ULID, kyun?") (Jul 2022): https://shopify.engineering/building-resilient-payment-systems

## 09 BookMyShow
- Shopify flash sale: Kylie Cosmetics ki sale (Feb 2016) ne poora DB shard gira diya, usi shard ki baaki dukaanein bhi band -> edge pe Nginx + Lua checkout throttle (leaky bucket), bache logon ko error ki jagah queue page ("sale ki bheed kaise sambhaloge, waiting room?") (Feb 2017): https://shopify.engineering/surviving-flashes-of-high-write-traffic-using-scriptable-load-balancers-part-i

## 10 Cache / Redis
- StarSling: Redis 2 min me wapas, par worker ka client "failed" state me atka aur health check hara, 4 ghante 24 min naye job nahi chale -> client mare to code khud naya connect kare, lagatar 5 min Redis fail to health check laal ("neeche wali service gir ke wapas aaye to? health check kya dekhe?") (dev.to pe, CTO ke postmortem pe based) (2026): https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp
- Meta Polaris: invalidation pe rare error, handler ka drop_cache(key, version) sirf purana version hatata, version barabar tha to cache me galat value hamesha atki -> Polaris client ki tarah naapta "M minute me kitni write consistent", TAO 99.9999% se 99.99999999%; code fix post me nahi ("invalidation fail ho to stale kaise pakdoge?") (Jun 2022): https://engineering.fb.com/2022/06/08/core-infra/cache-made-consistent/
- Slack 2-22-22: 25% cache node khaali waapas aaye; miss pe query user-ID shard wali table pe har shard pe jaati (scatter), to DB load miss se kahin tez badha, timeout se cache bhar hi nahi paaya -> query channel-ID shard wali table pe ("cache khaali ho to DB kaise bachaoge?") (Apr 2022): https://slack.engineering/slacks-incident-on-2-22-22/
- RevenueCat: DB write se pehle key ka TTL chhota (~30 sec), phir DB, phir cache me nayi value; cache write fail ho to tracker baad me key hatata ("DB ke saath cache kaise update karoge, race kahan?") (Oct 2023): https://www.revenuecat.com/blog/engineering/data-caching-revenuecat.md
- Groww ETag: invalidation JPA @PostUpdate me, jo commit se PEHLE chalta; beech ki request ne purana data padh ke naya ETag banaya, phir 304 milta raha -> @TransactionalEventListener(phase = AFTER_COMMIT) ("cache commit se pehle hatao ya baad?") (Medium pe Groww Engineering Blog, date nahi): https://tech.groww.in/holding-revamp-went-live-then-reality-check-hit-hard-5574010bade0
- Grab: cache gadbad hui to read DB pe gire, design ne socha tha cache fail kabhi-kabhi miss jaisa hoga, DB atka, retry ne aur bigaada -> DB se pehle token budget, token na mile to turant mana; kam zaroori request DB tak jaati hi nahi ("cache gire to DB kaise bachaoge?") (Nov 2026): https://engineering.grab.com/shared-merchant-data-service

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale
- Teleport: loop me har baar naya semaphore, cap 1 hote hue bhi 2 kaam saath chale (P model checker ne pakda) -> semaphore ek baar shuru me banao, sab share karein ("consumer me ek saath kitne kaam, limit kaise lagaoge?") (2026): https://goteleport.com/blog/verifying-program-correctness/
- PagerDuty: galti se har API request pe naya producer, peak pe ~42 lakh extra/ghanta (aam se 84 guna), broker heap bhara, poora cluster gira -> outbox ki wajah se action bache aur baad me publish ("producer ek ya har request pe? outbox kyun?") (Sep 2025): https://www.pagerduty.com/eng/august-28-kafka-outages-what-happened-and-how-were-improving/
- Autumn: credit balance Redis write-behind me; flush se pehle grant aaya to 30 credit ka usage gayab, aur Redis primary + replica dono gire to 40 GB balance gaya -> customer hash = Kafka partition, ek partition ek worker, log hi sach; p99 108 ms se 22 ms ("paisa write-behind cache me rakhoge to?") (Nov 2026): https://useautumn.com/blog/moving-credit-deductions-off-redis-and-onto-kafka
- LinkedIn Kafkaesque days: kam traffic topic ka log segment kabhi roll nahi hua, 4 din retention ke baad bhi purana data bacha; offset manager bug ne mahine bhar purana offset utha diya, consumer ne purane event dobara chalaye ("offset galat ho to? retention time se ya segment se?") (2016): https://engineering.linkedin.com/blog/2016/05/kafkaesque-days-at-linkedin--part-1
- Zalando: har 4xx ko poison maana; gateway ka route galat, sahi request pe 404, 26 min achhe event DLQ me -> DLQ se replay, achanak 404 ab transient ("kaunsa error retry, kaunsa DLQ?") (Dec 2026): https://engineering.zalando.com/posts/2026/12/fabric-event-streams.html
- Zapier outbox: har pod pe SQLite outbox, turant SQLITE_BUSY (SQLite me ek waqt ek writer) -> WAL + pod me 50 file, hash se chuno; peak ~15,000 event/sec ("outbox DB me ya local? ek writer ki dikkat?") (Mar 2026): https://zapier.com/blog/lessons-from-using-outbox-pattern-at-scale
- Cloudflare: health check sirf broker connection dekhta, atka consumer bhi hara -> committed offset nahi badha to fail; rebalance ke baad purane partition ka data reh ke restart ka chakkar bana, wo bhi theek ("consumer zinda hai par kaam kar raha, kaise jaanoge?") (Jan 2023): https://blog.cloudflare.com/intelligent-automatic-restarts-for-unhealthy-kafka-consumers/
- Groww: lag 0 par data P99 ~1.5 sec late, kyunki metric ki ghadi producer se chalti aur CDC har message pe schema check karta (~1 sec) -> schema_locked = true, ~1.54 sec se ~281 ms; wahi Groww post ("lag 0 hai to data late kaise?"): https://tech.groww.in/holding-revamp-went-live-then-reality-check-hit-hard-5574010bade0

## 13 Banking system
- Duolingo, optimistic locking: reminder system (comeback) lesson ke baad user ki row me reminder schedule likhta; har update user ki row pe poore waqt taala (row lock) rakhta. Taale ke aadhe se zyada waqt network call me jaata (streak jaise user details laana), to baaki transaction line me khade; reminder 20 minute se zyada late, Saturday subah ki bheed me sabse bura. Fix: bina taale padho, naya schedule banao, likhte waqt row ka version milao; version badal gaya to dobara padh ke retry. Transaction ~16 ms se 1 ms ke andar, kyunki ab koi taale ka intezaar nahi karta; takkar kam thi to retry bhi kam. Nuksaan: retry me kaam bekaar jaata, aur batch na ho paane se commit load badha. Rollout feature flag se, dheere-dheere ("pessimistic ya optimistic lock? taale ke andar network call kyun nahi?") (Dec 2025): https://blog.duolingo.com/optimistic-locking/
- GitHub 21 Oct 2018: network sirf 43 sec kata, Orchestrator ne West ke DB primary bana diye, dono coast pe alag write, wapas palatna safe nahi -> kai TB backup restore, 24 ghante 11 min degraded ("failover region cross kare to? split brain?") (Oct 2018): https://github.blog/news-insights/company-news/oct21-post-incident-analysis/
- Shopify replica read: related query alag replica pe, lag alag, ek table me row hai doosri me nahi -> ek consistent_read_id (UUID) ka hash, hamesha wahi replica (monotonic read) ("replica lag me user ko ulta data kaise na dikhe?") (Feb 2021): https://shopify.engineering/read-consistency-database-replicas

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages
- Discord Cassandra (2017): key (channel_id, 10 din ka bucket), partition 100 MB se neeche; millions delete hoke 1 message bache channel ko khulne me 20 sec, kyunki saare tombstone padhne pade -> tombstone 10 din se 2 din ("chat message ki partition key kya?") (Jan 2017): https://discord.com/blog/how-discord-stores-billions-of-messages
- Discord Go se Rust (Read States, unread count): Go ka GC har 2 min chalta aur poora LRU cache scan karta, isliye har 2 min spike -> Rust me GC nahi, spike gaye, cache 80 lakh tak ("unread count kaise rakhoge?") (Feb 2020): https://discord.com/blog/why-discord-is-switching-from-go-to-rust

## 15 Uber
- Uber H3 (sheher ko hexagon ke dabbon me baanto): https://www.uber.com/us/en/blog/h3/
- Uber Muttloader: Oct 2020 me ek region ka DB gira, failover wala region bhi overload -> prod ka asli traffic kam instance pe mod ke pehle dekho failover ka load jhelega ya nahi ("ek region gir jaaye to?") (2026): https://www.uber.com/us/en/blog/validating-production-failovers/

## Database (Foundations 09 · connection pool, index)
- GitHub Oct 2026 report: update pehle write karta phir kai second ka lookup, tab tak connection pakde rehta, pool bhara, ~43% merge fail -> lookup write se pehle (report me heading 31 min, line ~9 min) ("connection pakad ke slow kaam kyun bura?") (Nov 2026): https://github.blog/news-insights/company-news/github-availability-report-october-2026/
- Buildkite: Postgres ne row ka andaza 1 lagaya, primary key ki jagah partial index chuna, query 20 ms se 1 sec+ -> query hint se primary key index (status page ki incident report, blog nahi) ("planner galat index le to? EXPLAIN") (Nov 2026): https://www.buildkitestatus.com/incidents/vm95hj4pycv7

## Elasticsearch (Foundations 12 · Yelp / news / e-com / YouTube)
- Uber: Search platform kaise bana (Elasticsearch se shuru): https://www.uber.com/ca/en/blog/evolution-of-ubers-search-platform/
- Uber: real-time predictions ELK se (Elasticsearch, Logstash, Kibana): https://www.uber.com/us/en/blog/elk/

## 18 Netflix
- Open Connect (Netflix ka apna CDN, ISP ke andar dabba): https://openconnect.netflix.com/en/
- Open Connect overview (PDF, chhota): https://openconnect.netflix.com/Open-Connect-Overview.pdf
- Netflix model serving: model Java app ke andar JNI se, threads / memory ke liye app se ladta, GPU nahi -> alag inference service (Triton), classical ML / deep learning / LLM ek raaste, default remote; hop ~2 ms p50, ~10 lakh req/sec ("recommendation model kahan aur kaise chalega?") (2026): https://netflixtechblog.com/inference-in-netflixs-model-serving-from-classical-ml-to-llms-28ba6b9b08f1

## 21 Inventory
- Shopify reservation Redis se MySQL: Redis DECR aur MySQL ledger ek transaction me nahi, oversell ka khatra -> har unit ki ek row, SELECT ... FOR UPDATE SKIP LOCKED (locked row chhod ke agli); asli limit DB connection nikli, CPU nahi ("do log ek hi item na le, kaise?") (May 2026): https://shopify.engineering/scaling-inventory-reservations

## Deploy / rollout (har design ka "deploy kaise karoge" wala sawaal)
- LinkedIn (InfoQ pe, LinkedIn ki talk se): 5 lakh+ bare-metal server pe badlav galat gaya to sab pe asar -> apna Kubernetes, har data centre 20 zone, badlav ek-ek zone, galti ho to ~5% pe asar ("deploy kaise karoge?") (2026): https://infoq.com/news/2026/12/linkedin-kubernetes-bare-metal

## Design se bahar (jaankari)
- TOTP: authenticator ka number bina net ke kaise chalta (chaabi + ghadi): https://datatracker.ietf.org/doc/html/rfc6238

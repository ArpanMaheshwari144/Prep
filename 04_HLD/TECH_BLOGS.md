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
01 URL            Grab, cache gira to DB bachao (3d)  ·  Twitter Snowflake (7)  ·  Instagram shard ID (8e)
                  Notion logical shards (8f)
02 Rate limiter   Honeybadger load shedding (9)  ·  GitHub Redis limiter (11)  ·  Stripe 4 limiter (12)
03 Twitter        Twitter Snowflake (7)  ·  Shopify cursor pagination (18)
06 Payment        Airbnb Orpheus (4)  ·  Stripe idempotency key (4d)  ·  Shopify resilient payments, ULID (4d)
09 BookMyShow     Shopify flash sale, line wala page (4)
10 Cache          Uber CacheFront (5)  ·  Groww ETag, commit ke baad kaato (5c)  ·  RevenueCat (5c)
                  Facebook memcache leases (6)  ·  Slack 2-22-22, cache khaali (6f)
11 Docs           Figma multiplayer (3)  ·  Cloudflare Artifacts, 4 crore repo (4)
12 Kafka          Slack job queue (1)  ·  Honeycomb leaderless (2c)  ·  LinkedIn Kafkaesque days (2c)
                  Segment exactly-once (6)  ·  PagerDuty outbox (7)  ·  Uber retry + DLQ (8)
                  Canva backpressure (9)  ·  Zalando 404 DLQ (9)  ·  Datadog lag (10c)  ·  Cloudflare health check (10c)
13 Banking        Duolingo optimistic locking (3e)  ·  GitHub Oct 2026, connection pakda (3e)
                  GitHub 21 Oct 2018, do primary (21)
14 Chat           Discord Cassandra, channel + 10 din (2b)  ·  WhatsApp 2M connections (3)  ·  Twitter Snowflake (12)
21 Inventory      Shopify reservation, SKIP LOCKED (1b)
```

## Bas padhne ke liye (design nahi badalta, sirf link)
- PostHog, load balancer ke peeche sabka IP ek dikha: https://posthog.com/handbook/company/post-mortems/2025-10-21-feature-flags-recurring-outages.md
- Lyft, nakli payment provider se test: https://eng.lyft.com/beyond-test-cards-a-fake-payment-provider-for-testing-at-scale-c69dddadb115
- StarSling, Redis wapas aaya par worker nahi juda: https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp
- Meta Polaris, cache kitna sahi hai ye naapna: https://engineering.fb.com/2022/06/08/core-infra/cache-made-consistent/
- Teleport, semaphore ek baar banao: https://goteleport.com/blog/verifying-program-correctness/
- Groww, Kafka lag 0 par data late: https://tech.groww.in/holding-revamp-went-live-then-reality-check-hit-hard-5574010bade0
- Discord, Go se Rust (GC ki wajah se ruk-ruk ke): https://discord.com/blog/why-discord-is-switching-from-go-to-rust
- Uber Muttloader, doosra region load jhelega ya nahi: https://www.uber.com/us/en/blog/validating-production-failovers/
- Buildkite, Postgres ne galat index chuna: https://www.buildkitestatus.com/incidents/vm95hj4pycv7
- Netflix, ML model kahan chalaya: https://netflixtechblog.com/inference-in-netflixs-model-serving-from-classical-ml-to-llms-28ba6b9b08f1

## 02 Rate limiter
- GitHub (Nov availability report): Actions DB naye region me, wahan rate limit counter alag scope pe gina to limit chhoti padi, services bina backoff retry karti rahi, 65% workflow run atke -> traffic ka hissa purane region wapas ("multi-region me counter kahan rakhoge? retry me backoff kyun?") (2026): https://blog.github.com/news-insights/company-news/github-availability-report-november-2026/
- Cloudflare sliding window: har request ka log rakhna mehenga -> sirf do counter, pichhle minute ka bacha hissa jodo (42 x 0.75 + 18 = 49.5); 40 crore request pe sirf 0.003% galat, kyunki traffic window me lagbhag barabar faila hota ("log vs do counter, memory vs accuracy?") (Jun 2017): https://blog.cloudflare.com/counting-things-a-lot-of-different-things/

## 06 Payment
- Razorpay: UPI payment fail kyun hote -> business decline (galat PIN, balance kam) vs technical decline (bank down, der se jawab), doosra raasta sirf technical pe kaam ka ("payment fail ho to retry / doosra PSP kab?") (2024): https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale
- Autumn: credit balance Redis write-behind me; flush se pehle grant aaya to 30 credit ka usage gayab, aur Redis primary + replica dono gire to 40 GB balance gaya -> customer hash = Kafka partition, ek partition ek worker, log hi sach; p99 108 ms se 22 ms ("paisa write-behind cache me rakhoge to?") (Nov 2026): https://useautumn.com/blog/moving-credit-deductions-off-redis-and-onto-kafka
- Zapier outbox: har pod pe SQLite outbox, turant SQLITE_BUSY (SQLite me ek waqt ek writer) -> WAL + pod me 50 file, hash se chuno; peak ~15,000 event/sec ("outbox DB me ya local? ek writer ki dikkat?") (Mar 2026): https://zapier.com/blog/lessons-from-using-outbox-pattern-at-scale

## 13 Banking system
- Shopify replica read: related query alag replica pe, lag alag, ek table me row hai doosri me nahi -> ek consistent_read_id (UUID) ka hash, hamesha wahi replica (monotonic read) ("replica lag me user ko ulta data kaise na dikhe?") (Feb 2021): https://shopify.engineering/read-consistency-database-replicas

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages

## 15 Uber
- Uber H3 (sheher ko hexagon ke dabbon me baanto): https://www.uber.com/us/en/blog/h3/

## Elasticsearch (Foundations 12 · Yelp / news / e-com / YouTube)
- Uber: Search platform kaise bana (Elasticsearch se shuru): https://www.uber.com/ca/en/blog/evolution-of-ubers-search-platform/
- Uber: real-time predictions ELK se (Elasticsearch, Logstash, Kibana): https://www.uber.com/us/en/blog/elk/

## 18 Netflix
- Open Connect (Netflix ka apna CDN, ISP ke andar dabba): https://openconnect.netflix.com/en/
- Open Connect overview (PDF, chhota): https://openconnect.netflix.com/Open-Connect-Overview.pdf

## Deploy / rollout (har design ka "deploy kaise karoge" wala sawaal)
- LinkedIn (InfoQ pe, LinkedIn ki talk se): 5 lakh+ bare-metal server pe badlav galat gaya to sab pe asar -> apna Kubernetes, har data centre 20 zone, badlav ek-ek zone, galti ho to ~5% pe asar ("deploy kaise karoge?") (2026): https://infoq.com/news/2026/12/linkedin-kubernetes-bare-metal

## Design se bahar (jaankari)
- TOTP: authenticator ka number bina net ke kaise chalta (chaabi + ghadi): https://datatracker.ietf.org/doc/html/rfc6238

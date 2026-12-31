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

## 02 Rate limiter
- GitHub (Nov availability report): Actions DB naye region me, wahan rate limit counter alag scope pe gina to limit chhoti padi, services bina backoff retry karti rahi, 65% workflow run atke -> traffic ka hissa purane region wapas ("multi-region me counter kahan rakhoge? retry me backoff kyun?") (2026): https://blog.github.com/news-insights/company-news/github-availability-report-november-2026/

## 06 Payment
- Razorpay: UPI payment fail kyun hote -> business decline (galat PIN, balance kam) vs technical decline (bank down, der se jawab), doosra raasta sirf technical pe kaam ka ("payment fail ho to retry / doosra PSP kab?") (2024): https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/

## 10 Cache / Redis
- StarSling: Redis 2 min me wapas, par worker ka client "failed" state me atka aur health check hara, 4 ghante 24 min naye job nahi chale -> client mare to code khud naya connect kare, lagatar 5 min Redis fail to health check laal ("neeche wali service gir ke wapas aaye to? health check kya dekhe?") (dev.to pe, CTO ke postmortem pe based) (2026): https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale
- Teleport: loop me har baar naya semaphore, cap 1 hote hue bhi 2 kaam saath chale (P model checker ne pakda) -> semaphore ek baar shuru me banao, sab share karein ("consumer me ek saath kitne kaam, limit kaise lagaoge?") (2026): https://goteleport.com/blog/verifying-program-correctness/

## 13 Banking system
- Duolingo, optimistic locking: reminder system (comeback) lesson ke baad user ki row me reminder schedule likhta; har update user ki row pe poore waqt taala (row lock) rakhta. Taale ke aadhe se zyada waqt network call me jaata (streak jaise user details laana), to baaki transaction line me khade; reminder 20 minute se zyada late, Saturday subah ki bheed me sabse bura. Fix: bina taale padho, naya schedule banao, likhte waqt row ka version milao; version badal gaya to dobara padh ke retry. Transaction ~16 ms se 1 ms ke andar, kyunki ab koi taale ka intezaar nahi karta; takkar kam thi to retry bhi kam. Nuksaan: retry me kaam bekaar jaata, aur batch na ho paane se commit load badha. Rollout feature flag se, dheere-dheere ("pessimistic ya optimistic lock? taale ke andar network call kyun nahi?") (Dec 2025): https://blog.duolingo.com/optimistic-locking/

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages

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

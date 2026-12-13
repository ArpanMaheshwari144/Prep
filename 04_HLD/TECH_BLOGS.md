# TECH BLOGS: ek jagah, design ke hisaab se

Office me khaali time ho to ek din ek link. Interviewer poochhe to bol sako: "LinkedIn ne apne blog me ye likha tha".
Naya link mile to yahin, apne design ke neeche, ek line me jodo. Sirf company ka blog / official docs, code ka link nahi.
Section design number ke kram me hain (01, 02, 06, 10 ...). Naya design aaye to uska section sahi number pe banao; ek design ka sab maal ek hi section me.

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
- Twitter Snowflake: 64-bit ID = time + worker number + sequence; bina central DB ke har second hazaaron ID, time se lagbhag sorted ("unique ID kaise banaoge?") (2010): https://blog.x.com/en/engineering/announcing-snowflake

## 02 Rate limiter
- Honeybadger: fixed rate limit hata ke CPU dekh ke load shedding (85% pe shuru, 65% pe sab wapas), jiska traffic pichhle minute se sabse zyada badha wo pehle bahar (Dec 2026): https://www.honeybadger.io/blog/load-shedding/

## 06 Payment
- Razorpay: UPI payment fail kyun hote: https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/
- Stripe idempotency key: client har charge ke saath ek unique key bheje, retry pe wahi key, server pichhla result lauta de, paisa ek hi baar kate; retry me backoff (2^n) + jitter ("double charge kaise rokoge?") (2017): https://stripe.com/blog/idempotency

## 10 Cache / Redis
- StarSling: Render ki maintenance me Valkey (Redis) restart hua, 2 minute me wapas; par worker ka Redis client "failed" state me atak gaya, khud reconnect band, health check hara dikhata raha; jab tak haath se redeploy nahi kiya, 4 ghante 24 minute naye job nahi chale. Seekh: reconnect khud sambhalo, client marne pe naya banao, health check me asli dependency ka PING ("consumer ke neeche wali service gir ke wapas aaye to? health check kya dekhe?") (dev.to pe ek engineer ka likha, StarSling ke CTO ke postmortem pe based, company blog nahi) (Dec 2026): https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp

## 11 Google Docs
- Cloudflare: har Git repo apna Durable Object (andar apna SQLite), ek waqt me ek hi likhai, to ek branch pe do push aaye to ek jeete, doosra saaf mana, lock service ki zaroorat nahi; 90 din me 4 crore+ repo (Dec 2026): https://blog.cloudflare.com/scaling-artifacts-to-40-million-repos/
- Figma multiplayer: har document ka apna server process (client WebSocket se judte), har object ki har property alag; ek hi property do log badlein to jo value server tak aakhri pahunchi wo jeeti (server hi order tay karta, timestamp nahi chahiye); OT nahi liya (unke kaam ke liye zyada complex), CRDT se prerit par asli CRDT nahi kyunki beech me server hai; offline edits reconnect pe dobara lagte. Interview sawaal "OT ya CRDT, conflict kaise suljhaoge?" (Evan Wallace ka Figma blog post, uski site pe copy) (Oct 2019): https://madebyevan.com/figma/how-figmas-multiplayer-technology-works/

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale
- Canva: queue worker har message ke baad success/fail ginta hai; fail rate set point (unke dashboard pe 5%) se upar to ek saath kam message uthata hai, theek hote hi wapas full speed; 32.5 ghante ke overload me 6.3 crore message hue, DLQ me sirf 22 ("consumer ke neeche wali service down ho to?") (Sep 2026): https://www.canva.dev/blog/engineering/worker-backpressure-part-1-how-we-taught-our-queue-workers-to-slow-down/
- Slack: pehle job seedha Redis queue me jaate; DB dheemi hui to Redis ki memory bhar gayi, na naya job daal sake na nikaal sake. Ab aage Kafka (durable, bhaari aaye to jama karta), JQRelay Kafka se Redis me rate limit ke hisaab se dheere bharta, zaroorat pe rok bhi de; sabse bhaari din 140 crore job, peak 33,000 job/sec ("queue ki memory bhar jaaye to?") (2017): https://slack.engineering/scaling-slacks-job-queue/

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages

## 15 Uber
- Uber H3 (sheher ko hexagon ke dabbon me baanto): https://www.uber.com/us/en/blog/h3/
- Uber Muttloader: prod ka asli traffic kam instance pe mod ke dekhte hain ki failover ka load jhel paayegi ya nahi; Oct 2020 me ek region ka DB gira, failover wala region bhi overload ho gaya ("ek region gir jaaye to?") (Dec 2026): https://www.uber.com/us/en/blog/validating-production-failovers/

## Elasticsearch (Foundations 12 · Yelp / news / e-com / YouTube)
- Uber: Search platform kaise bana (Elasticsearch se shuru): https://www.uber.com/ca/en/blog/evolution-of-ubers-search-platform/
- Uber: real-time predictions ELK se (Elasticsearch, Logstash, Kibana): https://www.uber.com/us/en/blog/elk/

## 18 Netflix
- Open Connect (Netflix ka apna CDN, ISP ke andar dabba): https://openconnect.netflix.com/en/
- Open Connect overview (PDF, chhota): https://openconnect.netflix.com/Open-Connect-Overview.pdf
- Netflix model serving: model pehle Java app ke andar JNI se chalta, threads aur memory ke liye app se ladta, scale karna ho to poora app badhao, GPU nahi. Ab alag inference service (Triton), teen tarah ke model ek raaste: classical ML, deep learning, LLM; default remote, bahut halka ya latency wala model hi saath me; network hop sirf ~2 ms p50, ~10 lakh req/sec ("recommendation model kahan aur kaise chalega?") (Dec 2026): https://netflixtechblog.com/inference-in-netflixs-model-serving-from-classical-ml-to-llms-28ba6b9b08f1

## Deploy / rollout (har design ka "deploy kaise karoge" wala sawaal)
- LinkedIn (InfoQ pe, LinkedIn ki talk se): 5 lakh+ bare-metal server pe apna Kubernetes; har data centre 20 zone me, badlav ek-ek zone, galti ho to sirf ~5% pe asar (Dec 2026): https://infoq.com/news/2026/12/linkedin-kubernetes-bare-metal

## Design se bahar (jaankari)
- TOTP: authenticator ka number bina net ke kaise chalta (chaabi + ghadi): https://datatracker.ietf.org/doc/html/rfc6238

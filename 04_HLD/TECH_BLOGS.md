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
- Twitter Snowflake: 64-bit ID = time + worker number + sequence; bina central DB ke har second hazaaron ID, time se lagbhag sorted ("unique ID kaise banaoge?") (2010): https://blog.x.com/en/engineering/announcing-snowflake

## 02 Rate limiter
- Honeybadger: fixed rate limit hata ke CPU dekh ke load shedding (85% pe shuru, 65% pe sab wapas), jiska traffic pichhle minute se sabse zyada badha wo pehle bahar (Dec 2026): https://www.honeybadger.io/blog/load-shedding/
- GitHub (Nov ki availability report): Actions ka core database naye cloud region me le ja rahe the; wahan rate limit counter purane datacenter se alag scope pe gine ja rahe the, isliye limit chhoti pad gayi aur requests reject hone lagi. Services ne rate-limit wale jawab ko failure nahi maana, to bina backoff retry karti rahi aur load aur badha; sabse bure waqt 65% workflow run atke. Traffic ka kuch hissa purane region wapas bheja tab sambhla, takreeban 47-52 minute (report me dono number) ("multi-region me counter kahan rakhoge? retry me backoff kyun?") (Dec 2026): https://blog.github.com/news-insights/company-news/github-availability-report-november-2026/
- GitHub, Redis rate limiter: pehle counter Memcached me tha jo baaki app cache ke saath share tha; cache bhara to rate limit ki entry evict ho gayi aur client ko waqt se pehle naya window mil gaya. Redis pe gaye: app key ke hisaab se cluster chunti (shard), har cluster me ek primary (likhna) aur replicas (padhna), Lua se atomic update. Phir bug: request reject, par header me Remaining 5000. Wajah: check replica se padha jisme purana window zinda tha, increment primary pe gaya jisne purani key expire karke naya window shuru kar diya; Redis replica key khud expire nahi karta, primary ke bolne tak rukta hai. Fix: reset ka time app khud rakhti hai (TTL window khatam hone ke 1 sec baad), replica ka purana data ignore, aur reject wale jawab ka header pehle check se bharti ("counter replica se padhoge to kya galat ho sakta hai?") (Apr 2021): https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/

## 06 Payment
- Razorpay: UPI payment fail kyun hote: https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/
- Stripe idempotency key: client har charge ke saath ek unique key bheje, retry pe wahi key, server pichhla result lauta de, paisa ek hi baar kate; retry me backoff (2^n) + jitter ("double charge kaise rokoge?") (2017): https://stripe.com/blog/idempotency
- Airbnb, Orpheus (double payment): payment call beech me timeout hui aur client ne retry kiya to paisa do baar kat sakta tha. Har request 3 hisse me: pehle DB me request likho, phir network call (DB transaction ke bahar, DB ko chhue bina), phir jawab aur "retry ho sakta ya nahi" likho. Network/5xx error retryable, validation error (galat input ya state) non-retryable, aur default non-retryable, kyunki galat retry matlab double charge. Idempotency key sirf master DB se padhte, kyunki replica peeche ho to retry ko pichhla jawab nahi dikhega aur payment dobara chal jayegi. Consistency 99.999% batate hain, par kaise naapa ye post khud nahi likhti (alag post ka hawala deti). Airbnb ka apna engineering blog hai, Medium pe ("PSP timeout ke baad retry karein ya nahi?") (Apr 2019): https://medium.com/airbnb-engineering/avoiding-double-payments-in-a-distributed-payments-system-2981f6b070bb

## 10 Cache / Redis
- StarSling: Render ki maintenance me Valkey (Redis) restart hua, 2 minute me wapas; par worker ka Redis client "failed" state me atak gaya, khud reconnect band, health check hara dikhata raha; jab tak haath se redeploy nahi kiya, 4 ghante 24 minute naye job nahi chale. Seekh: reconnect khud sambhalo, client marne pe naya banao, health check me asli dependency ka PING ("consumer ke neeche wali service gir ke wapas aaye to? health check kya dekhe?") (dev.to pe ek engineer ka likha, StarSling ke CTO ke postmortem pe based, company blog nahi) (Dec 2026): https://dev.to/kashif_manzer/redis-was-back-in-two-minutes-the-workers-never-reconnected-inside-starslings-december-10-outage-22dp
- Facebook memcache leases: cache miss pe client ko 64-bit lease token milta hai, aur ek key ka token 10 second me sirf ek baar. Jiske paas token, wahi DB se laake cache bharta; baaki thoda ruk ke cache se padhte. Isliye hot key pe DB ka peak 17K se 1.3K query/sec aa gaya: ek miss pe hazaar request DB nahi jaati, ek jaati hai. Token se purani value ka galat set (stale set) bhi rukta ("cache stampede / thundering herd kaise rokoge?") (Facebook ka NSDI paper, 2013): https://www.usenix.org/conference/nsdi13/scaling-memcache-facebook
- Uber CacheFront: Docstore (MySQL) ke aage Redis, cache-aside (pehle Redis, jo na mile wo DB se, phir Redis me bharo). Dikkat: bulk/conditional update me pehle se pata nahi kaun si rows badlengi, to cache me kya hatana hai pata nahi; bina hataaye purani value TTL (5 minute) tak dikhti. Fix: Flux (CDC) MySQL binlog padh ke badli rows ka cache hatata/bharta, ab seconds me sahi. Race: read path aur CDC dono ek saath likhein to purani row nayi ko overwrite kar sakti; isliye row ka MySQL timestamp hi version, aur Redis Lua script ek hi step me check karke sirf nayi value likhti. 99.99% consistent, shadow reads (cache aur DB dono se padh ke milaana) se naapa; 4 crore+ read/sec, sabse bade use case pe 99%+ hit ("DB update hua, cache me purana kaise na dikhe?") (Feb 2024): https://www.uber.com/blog/how-uber-serves-over-40-million-reads-per-second-using-an-integrated-cache/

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
- Teleport: missing session recordings wale loop me har baar naya semaphore ban raha tha, to har Processor ki apni alag limit thi; isliye cap 1 hote hue bhi 2 kaam saath chale. P model checker ne 1000 schedule me se 8ve pe pakda. Fix: semaphore ek baar shuru me banao, sab wahi share karein (v18.11.13 me gaya) ("consumer me ek saath kitne kaam chalenge, limit kaise lagaoge?") (Dec 2026): https://goteleport.com/blog/verifying-program-correctness/
- Uber retry aur DLQ: ek message baar-baar fail ho (misaal: payment service call) to consumer offset commit nahi karta, wahi message dobara aata, peeche ki line atak jaati. Fix: kuch try ke baad message alag retry topic me daalo aur offset commit karo, line chalti rahe; retry topics ki seedhi, har level apna delay (ruk ke dobara try, ek ke baad ek turant nahi); sab fail to aakhir me DLQ. DLQ se nikaalna: theek karke pehle retry topic me wapas publish ("ek message baar-baar fail ho to line kaise na atke?") (Feb 2018): https://www.uber.com/blog/reliable-reprocessing/
- Segment, exactly-once (lagbhag): mobile client event bhejta, jawab aane se pehle net gaya to wahi event dobara bhej deta; 4 hafte ke window me ~0.6% event duplicate the (e-commerce client ke liye matlab galat revenue). Fix: har event ka messageId, Kafka me partition usi ID se, to same ID hamesha same worker pe. Worker apne RocksDB (disk pe key store) me ID dekhta: nayi to save karke output topic pe bhejo, purani to skip; input tabhi commit jab key disk pe pakki likh gayi. Crash ke baad output topic ko sach maan ke RocksDB theek karte. Pehle Memcached me saari key RAM me thi; key disk pe gayi + partition + batch I/O se 100x zyada message track, kam kharche me (100x ka benchmark post khud nahi deti). Post khud kehti asli exactly-once "pretty much impossible" hai ("consumer duplicate kaise rokoge, aur crash pe offset pehle commit karoge ya DB write?") (Jun 2017): https://www.twilio.com/en-us/blog/insights/exactly-once-delivery
- Datadog, Kafka consumer: zstd compression on kiya to consumer crash hone lage. Wajah: batch ki limit compressed size pe thi, aur logs itne achhe compress hote ki ek batch khul ke kai GB ban jaata; rdkafka buffer baar-baar double karta aur process gir jaata. Ek kharab batch poora partition rok deta (head-of-line blocking). Fix: pehle client patch karke limit khule size pe, phir apna Rust client. Lag offset ki ginti me nahi, time me naapte: consumer har offset commit ke saath ingest ka time bhi likhta ("consumer lag kaise naapoge, offset me ya time me?") (Feb 2025): https://www.datadoghq.com/blog/engineering/streaming-platform-kafka-custom-abstractions.md

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages
- WhatsApp: ek FreeBSD server (24 core, ~96 GB RAM) pe Erlang, 2,277,845 TCP connection ek saath khule, aur CPU 41.9% idle, 27 GB RAM free. Wajah (post khud nahi likhti): khula connection memory leta hai, CPU nahi; CPU sirf message aane-jaane pe lagta hai. FreeBSD ka kqueue sirf wahi socket batata hai jis pe data aaya (22 lakh ko ek-ek karke check nahi karna), aur har connection ka halka Erlang process bina kaam ke CPU nahi khata. Isliye connection ki ginti RAM aur kernel limit (maxsockets 24 lakh) se bandhi hai, CPU message rate se ("ek server kitne websocket connection jhelega?") (Jan 2012): https://blog.whatsapp.com/1-million-is-so-2011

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

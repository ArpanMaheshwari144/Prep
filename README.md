# Prep — Backend Engineering Interview Workspace

Java / Spring backend interview prep — DSA, system design, projects, hands-on notes.
**Har heading/link click → seedha wahi note ya folder khul jaata.** Har section ke saath **Kya hai** + **Kyu matter karta** likha hai — kholne se pehle hi pata chal jaaye.

---

# 1. [DSA](08_DSA) — sorting + 18 pattern
**Kya:** pattern-wise solved problems (C++), unke REDO, aur pattern sheet. &nbsp; **Kyu:** interview ka **gate**. Pehle copy, phir code.

**Ginti (29-Dec-2026):** 232 sawaal + 239 REDO = **471 baar code likha**. Agla padaav 500.

- ★ **[PATTERN_SHEET](08_DSA/00_PATTERN_SHEET)** — har pattern ki ek file, 227 sawaal, neeche table me naam pe click. Har sawaal me:
  - **LeetCode / GFG link** — naam ke bagal ka number click karo, poora sawaal + constraint wahin (LeetCode Premium ho to GFG)
  - **SAWAAL** + ek example, aur **Pehchaan** (kya dekh ke ye pattern)
  - **TEMPLATE** — left me code, right me us line ki wajah
  - **Laal line** — copy karte waqt chupke se galat hone wali; theek neeche "Ye laal kyun" + chhota number
  - **`____` khaali jagah** — formula ratna nahi, example copy pe chala ke khud bharo
  - bhai sawaal = "upar wala copy kar, bas ye badla" (jaise Subarray Sum K = Two Sum hi hai)
  - **CODE** — link, apni original `.cpp` file
- **Shuru yahan:** [01 SHURU](08_DSA/00_PATTERN_SHEET/00_SHURUAAT/01_SHURU.md) (PEHLE YE, "n kitna?" se shuru · CODE PHATA / TEST LAAL? kram se dekh · DECISION · OA KA SAWAAL KHOLNA (kahani ke shabd -> pattern) · EDGE list · NAAM-SE-CONFUSE A-E · MATHS KA KHEL)
- **Pattern nahi baja / galat baja:** [02 BRUTE](08_DSA/00_PATTERN_SHEET/00_SHURUAAT/02_BRUTE.md) (ek cheez ya kram? · banda / jodi / tukda ke for loop · andar kya dekhna = X aur Y · lipta sawaal kholna)
- **Recursion me atke:** [16 BACKTRACKING ka sabse upar](08_DSA/00_PATTERN_SHEET/16_BACKTRACKING.md) (recursion = loop ke andar loop · roti wali misaal · pop ke baad kiska `i` badhta hai)
- **Chhoti tricks:** [03 TRICKS](08_DSA/00_PATTERN_SHEET/00_SHURUAAT/03_TRICKS.md) (lower / upper bound ungli table · pehle khatam / baad shuru = ulti list)
- **OA ke din:** [04 OA syntax](08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md) (upar C++ ke OA tools, phir Java) · [OA_TOOLS folder](08_DSA/03_HASHING/OA_TOOLS) (line todna, ghadi, Caesar: Server Error · Caesar Shift · CSV Marks · Shift Minutes)

| # | Sheet | Code | | # | Sheet | Code |
|---|---|---|---|---|---|---|
| 00 | [SORTING](08_DSA/00_PATTERN_SHEET/00_SORTING.md) | [folder](08_DSA/00_SORTING) | | 10 | [KADANE](08_DSA/00_PATTERN_SHEET/10_KADANE.md) | [folder](08_DSA/10_KADANE) |
| 01 | [TWO POINTER](08_DSA/00_PATTERN_SHEET/01_TWO_POINTER.md) | [folder](08_DSA/01_TWO_POINTER) | | 11 | [BIT MANIPULATION](08_DSA/00_PATTERN_SHEET/11_BIT_MANIPULATION.md) | [folder](08_DSA/11_BIT_MANIPULATION) |
| 02 | [SLIDING WINDOW](08_DSA/00_PATTERN_SHEET/02_SLIDING_WINDOW.md) | [folder](08_DSA/02_SLIDING_WINDOW) | | 12 | [TREES](08_DSA/00_PATTERN_SHEET/12_TREES.md) | [folder](08_DSA/12_TREES) |
| 03 | [HASHING](08_DSA/00_PATTERN_SHEET/03_HASHING.md) | [folder](08_DSA/03_HASHING) | | 13 | [GRAPHS](08_DSA/00_PATTERN_SHEET/13_GRAPHS.md) | [folder](08_DSA/13_GRAPHS) |
| 04 | [PREFIX SUM](08_DSA/00_PATTERN_SHEET/04_PREFIX_SUM.md) | [folder](08_DSA/04_PREFIX_SUM) | | 14 | [HEAP](08_DSA/00_PATTERN_SHEET/14_HEAP.md) | [folder](08_DSA/14_HEAP) |
| 05 | [MATRIX](08_DSA/00_PATTERN_SHEET/05_MATRIX.md) | [folder](08_DSA/05_MATRIX) | | 15 | [INTERVALS](08_DSA/00_PATTERN_SHEET/15_INTERVALS.md) | [folder](08_DSA/15_INTERVALS) |
| 06 | [STACK](08_DSA/00_PATTERN_SHEET/06_STACK.md) | [folder](08_DSA/06_STACK) | | 16 | [BACKTRACKING](08_DSA/00_PATTERN_SHEET/16_BACKTRACKING.md) | [folder](08_DSA/16_BACKTRACKING) |
| 07 | [BINARY SEARCH](08_DSA/00_PATTERN_SHEET/07_BINARY_SEARCH.md) | [folder](08_DSA/07_BINARY_SEARCH) | | 17 | [DP](08_DSA/00_PATTERN_SHEET/17_DP.md) | [folder](08_DSA/17_DP) |
| 08 | [LINKED LIST](08_DSA/00_PATTERN_SHEET/08_LINKED_LIST.md) | [folder](08_DSA/08_LINKED_LIST) | | 18 | [GREEDY](08_DSA/00_PATTERN_SHEET/18_GREEDY.md) | [folder](08_DSA/18_GREEDY) |
| 09 | [DESIGN](08_DSA/00_PATTERN_SHEET/09_DESIGN.md) | [folder](08_DSA/09_DESIGN) | | | | |

---

# 2. [HLD](04_HLD) — strong zone · 25 design
**Kya:** 25 poore design (scene-mock se bane, hand notes = sach, main file unse; cross-question usi kadam me) + neev (19 foundations) + hands-on demo. &nbsp; **Kyu:** interview ka pura ek round; favourite — yahan sabse confident.

- ★★ **[NAAM KI LIST](04_HLD/00_NAAM_KI_LIST.md)** — scene dekh ke muh se seedha naam: cache · circuit breaker · fail-open / closed · idempotency key · load shedding · concurrent limiter · DLQ · outbox · consistent hashing · logical shards · quorum · backoff + jitter · presigned URL · fan-out on write · row lock / atomic update · geohash / H3 · heartbeat · read-your-writes · snowflake · push · ES inverted index · sharding · CDN · Bloom filter · Saga / 2PC · write-through · sticky session. Har naam pe hand notes ki asli line ka link, ek click me wahi line.

- ★★ **MAIN FILE** ([SYSTEM_DESIGNS](04_HLD/SYSTEM_DESIGNS)) — poora design: Ek nazar (box dhaancha + chain) -> FR / NFR / Numbers / API -> kadam (round ke cross-Q apne kadam me "Ek aur jawab"), diagram. **POORA** = FR se ant tak + API.
  - [01 url-shortener](04_HLD/SYSTEM_DESIGNS/01_url_shortener/01_url_shortener.md) — **POORA** (FR se ant tak + API)
  - [02 rate-limiter](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/02_rate_limiter.md) — **POORA** (FR se ant tak + API)
  - [03 twitter-feed](04_HLD/SYSTEM_DESIGNS/03_twitter_feed/03_twitter_feed.md) — **POORA** (FR se ant tak + API)
  - [04 notification](04_HLD/SYSTEM_DESIGNS/04_notification_system/04_notification_system.md) — **POORA** (FR se ant tak + API)
  - [05 stock-broker](04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/05_stock_broker_trading.md) — **POORA** (FR se ant tak + API)
  - [06 payment](04_HLD/SYSTEM_DESIGNS/06_payment_system/06_payment_system.md) — **POORA** (FR se ant tak + API)
  - [07 file-upload](04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/07_file_upload.md) — **POORA** (FR se ant tak + API)
  - [08 news-aggregator](04_HLD/SYSTEM_DESIGNS/08_news_aggregator/08_news_aggregator.md) — **POORA** (FR se ant tak + API)
  - [09 bookmyshow](04_HLD/SYSTEM_DESIGNS/09_bookmyshow/09_bookmyshow.md) — **POORA** (FR se ant tak + API)
  - [10 distributed-cache](04_HLD/SYSTEM_DESIGNS/10_distributed_cache/10_distributed_cache.md) — **POORA** (FR se ant tak + API)
  - [11 google-docs-collab](04_HLD/SYSTEM_DESIGNS/11_google_docs_collab/11_google_docs_collab.md) — **POORA** (FR se ant tak + API)
  - [12 message-queue (design Kafka)](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/12_message_queue_kafka.md) — **POORA** (FR se ant tak + API) · [kafka_concepts (stadium)](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/kafka_concepts.md) · [Kafka ya RabbitMQ](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/kafka_ya_rabbitmq_kab_kaunsa.md)
  - [★13 mini-banking (JP ka sabse sambhavit)](04_HLD/SYSTEM_DESIGNS/13_banking_system/13_banking_system.md) — **POORA** (FR se ant tak + API)
  - [★14 chat/messaging (khud chala ke banaya)](04_HLD/SYSTEM_DESIGNS/14_chat_messaging/14_chat_messaging.md) — **POORA** (FR se ant tak + API)
  - [15 uber (Connaught Place se ghar)](04_HLD/SYSTEM_DESIGNS/15_uber/15_uber.md) — **POORA** (FR se ant tak + API)
  - [16 leaderboard (1 crore khiladi)](04_HLD/SYSTEM_DESIGNS/16_leaderboard/16_leaderboard.md) — **POORA** (FR se ant tak + API)
  - [17 e-commerce (mausi ka mart, Diwali sale)](04_HLD/SYSTEM_DESIGNS/17_ecommerce/17_ecommerce.md) — **POORA** (FR se ant tak + API)
  - [18 Netflix (Money Heist ka naya season)](04_HLD/SYSTEM_DESIGNS/18_netflix/18_netflix.md) — **POORA** (FR se ant tak + API)
  - [19 YouTube (reel wala scene)](04_HLD/SYSTEM_DESIGNS/19_youtube/19_youtube.md) — **POORA** (FR se ant tak + API)
  - [20 PUBG (Arpan + Claude ka squad, Pochinki)](04_HLD/SYSTEM_DESIGNS/20_pubg/20_pubg.md) — **POORA** (FR se ant tak + API)
  - [21 Inventory (Arpan ki online dukaan, teen godown)](04_HLD/SYSTEM_DESIGNS/21_inventory_system/21_inventory_system.md) — **POORA** (FR se ant tak + API)
  - [22 Where Is My Train (bina net / GPS ke train kahan)](04_HLD/SYSTEM_DESIGNS/22_where_is_my_train/22_where_is_my_train.md) — **POORA** (FR se ant tak + API)
  - [23 Yelp search (5 km ke andar burger)](04_HLD/SYSTEM_DESIGNS/23_yelp_search/23_yelp_search.md) — **POORA** (FR se ant tak + API)
  - [24 Zomato (Whitefield ke PG se Burger Singh)](04_HLD/SYSTEM_DESIGNS/24_zomato/24_zomato.md) — **POORA** (FR se ant tak + API)
  - [25 Google Maps (Whitefield se Wilson Garden)](04_HLD/SYSTEM_DESIGNS/25_google_maps/25_google_maps.md) — **POORA** (FR se ant tak + API) · 8 kadam (Silk Board ka truck, 50 lakh phone, metro upar jam neeche, galat mod, petrol pump, Hebbal underpass, Bellandur flyover, IPL ke baad MG Road)

- ★★ **HAND NOTES** — Arpan ke shabd, revision yahin se.
  - [01 URL (token counter)](04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [02 rate limiter (OTP button)](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [03 twitter (Ravi + King Kohli)](04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [04 notification (Arpan ka order)](04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [05 stock (Arpan-Ravi)](04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/STOCK_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [06 payment (dukaan pe pay)](04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [07 file upload (YouTube jaisa peeche)](04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/FILE_UPLOAD_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [08 news (Arpan News)](04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [09 BMS (do counter, ek seat)](04_HLD/SYSTEM_DESIGNS/09_bookmyshow/BMS_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [10 cache (profile page)](04_HLD/SYSTEM_DESIGNS/10_distributed_cache/CACHE_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [11 docs (trip plan doc)](04_HLD/SYSTEM_DESIGNS/11_google_docs_collab/DOCS_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [12 Kafka (stadium)](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [13 banking (bank branch)](04_HLD/SYSTEM_DESIGNS/13_banking_system/BANKING_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [14 chat (Arpan, Ravi, college-gang)](04_HLD/SYSTEM_DESIGNS/14_chat_messaging/CHAT_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [15 Uber (Connaught Place se ghar)](04_HLD/SYSTEM_DESIGNS/15_uber/UBER_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [16 Leaderboard (1 crore khiladi)](04_HLD/SYSTEM_DESIGNS/16_leaderboard/LEADERBOARD_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [17 E-commerce (mausi ka mart)](04_HLD/SYSTEM_DESIGNS/17_ecommerce/ECOMMERCE_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [18 Netflix (Money Heist ka naya season)](04_HLD/SYSTEM_DESIGNS/18_netflix/NETFLIX_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [19 YouTube (reel wala scene)](04_HLD/SYSTEM_DESIGNS/19_youtube/YOUTUBE_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [20 PUBG (Pochinki drop)](04_HLD/SYSTEM_DESIGNS/20_pubg/PUBG_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [21 Inventory (teen godown)](04_HLD/SYSTEM_DESIGNS/21_inventory_system/INVENTORY_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [22 Where Is My Train (patri, tower)](04_HLD/SYSTEM_DESIGNS/22_where_is_my_train/TRAIN_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [23 Yelp (5 km ke andar burger)](04_HLD/SYSTEM_DESIGNS/23_yelp_search/YELP_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [24 Zomato (Whitefield ke PG se Burger Singh)](04_HLD/SYSTEM_DESIGNS/24_zomato/ZOMATO_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [25 Google Maps (Silk Board, metro, galat mod)](04_HLD/SYSTEM_DESIGNS/25_google_maps/GOOGLE_MAPS_HAND_NOTES.md) — **POORA** (FR se ant tak + API)


- **[FOUNDATIONS](04_HLD/FOUNDATIONS)** — building-blocks (har design inhi se bante) — [01 hld-kya-hai](04_HLD/FOUNDATIONS/01_hld_kya_hai.md) · [02 capacity-estimation](04_HLD/FOUNDATIONS/02_capacity_estimation.md) · [03 load-balancing](04_HLD/FOUNDATIONS/03_load_balancing.md) · [04 caching](04_HLD/FOUNDATIONS/04_caching.md) · [05 replication](04_HLD/FOUNDATIONS/05_database_replication.md) · [06 sharding](04_HLD/FOUNDATIONS/06_database_sharding.md) · [07 message-queues](04_HLD/FOUNDATIONS/07_message_queues.md) · [08 CAP](04_HLD/FOUNDATIONS/08_cap_theorem.md) · [09 db-what-when](04_HLD/FOUNDATIONS/09_databases_what_when.md) · [10 ms-communication](04_HLD/FOUNDATIONS/10_ms_communication.md) · [11 reliability/SPOF](04_HLD/FOUNDATIONS/11_reliability_spof_cloud.md) · [12 elasticsearch](04_HLD/FOUNDATIONS/12_elasticsearch_search.md) · [13 snowflake-id](04_HLD/FOUNDATIONS/13_distributed_id_snowflake.md) · [14 jab-ilaaj-hi-bimari-bane](04_HLD/FOUNDATIONS/14_jab_ilaaj_hi_bimari_bane.md) · [15 CDN](04_HLD/FOUNDATIONS/15_cdn.md) · [16 DNS](04_HLD/FOUNDATIONS/16_dns.md) · [17 WAF](04_HLD/FOUNDATIONS/17_waf.md) · [18 monitoring](04_HLD/FOUNDATIONS/18_monitoring.md) · [19 url-browser-journey](04_HLD/FOUNDATIONS/19_url_browser_journey.md)

- **[KAHANIYAN](04_HLD/KAHANIYAN)** — tool kaise bana, sirf jaankari ke liye (interview ka sawaal nahi): [Redis](04_HLD/KAHANIYAN/redis.md) · [Kafka](04_HLD/KAHANIYAN/kafka.md) · [RabbitMQ](04_HLD/KAHANIYAN/rabbitmq.md)

- ★ **[TECH BLOGS](04_HLD/TECH_BLOGS.md)** — company ke asli blog, design ke hisaab se ek jagah (Kafka: 2011 paper + The Log + LinkedIn · chat: Discord · Uber: H3 + search (Elasticsearch) · Netflix: Open Connect · payment: Razorpay · TOTP · GitHub ka Redis rate limiter, Airbnb Orpheus double payment). Khaali time me ek din ek link; interview me "LinkedIn ne likha tha" bol sako.


> ★ Live chala ke dekha: [04 caching](04_HLD/FOUNDATIONS/04_caching.md) (Redis eviction, failover) · [07 message-queues](04_HLD/FOUNDATIONS/07_message_queues.md) (Kafka replay, rebalance)

- ★ **[HANDS_ON](04_HLD/HANDS_ON)** — "kya tootta", chala ke dekha:

| Demo (folder khulte hi README dikhega) | Kya dekha |
|---|---|
| [01 rate limiter + asli Redis](04_HLD/HANDS_ON/01_rate_limiter_redis) | Redis maara → fail-open · wapas aaya → ginti gaayab, blocked user phir allow |
| [02 INCR ke baad crash](04_HLD/HANDS_ON/02_incr_expire_crash) | TTL -1 → user hamesha block · Lua se INCR+EXPIRE ek saath → theek |
| [03 provider ka 429](04_HLD/HANDS_ON/03_provider_429) | naive retry: 1000 me 700 SMS phenke · throttle + backoff + queue: 1000/1000 |
| [04 event kahan khota](04_HLD/HANDS_ON/04_event_loss) | producer / Kafka / consumer pe crash → 5 me 3 khoye · outbox + acks=all + offset baad me + idempotent → 0 |
| [05 app ke andar fixed window](04_HLD/HANDS_ON/05_fixed_window_spring) | usercrud me 1 sec me 5 ki had, Spring controller me, 6th pe 429 |
| [06 idempotency map](04_HLD/HANDS_ON/06_idempotency_map) | 20 request ek saath: check-phir-daal = 2 order · putIfAbsent = 1 |
| [07 Nginx limiter](04_HLD/HANDS_ON/07_nginx_limiter) | nginx.conf se limit, burst=N pe N+1 pass, 503 |

---

# 3. JAVA + SPRING

### [01_JAVA](01_JAVA)
**Kya:** poori Java language + concurrency + design. &nbsp; **Kyu:** Java grill round ka core; multithreading + collections-internal = sabse zyada poochte.

- **[01_CORE_JAVA](01_JAVA/01_CORE_JAVA)** — language ki neev — [OOP](01_JAVA/01_CORE_JAVA/01_OOP) · [STRING](01_JAVA/01_CORE_JAVA/02_STRING) · [KEYWORDS](01_JAVA/01_CORE_JAVA/03_KEYWORDS) · [CORE_EXTRAS](01_JAVA/01_CORE_JAVA/04_CORE_EXTRAS) · [EXCEPTIONS](01_JAVA/01_CORE_JAVA/05_EXCEPTIONS)

- **[02_COLLECTIONS](01_JAVA/02_COLLECTIONS)** — *internal working* (interview-favourite: "HashMap andar kaise?") — [01 hashmap-internal](01_JAVA/02_COLLECTIONS/01_hashmap_internal.md) · [02 hashmap-vs-CHM](01_JAVA/02_COLLECTIONS/02_hashmap_vs_concurrenthashmap.md) · [03 arraylist](01_JAVA/02_COLLECTIONS/03_arraylist_internal.md) · [04 linkedlist](01_JAVA/02_COLLECTIONS/04_linkedlist_internal.md) · [05 iterator-vs-listiterator](01_JAVA/02_COLLECTIONS/05_iterator_vs_listiterator.md) · [06 hashmap/linkedhashmap/treemap](01_JAVA/02_COLLECTIONS/06_hashmap_linkedhashmap_treemap.md) · [07 hashset](01_JAVA/02_COLLECTIONS/07_hashset_internal.md) · [08 comparable-vs-comparator](01_JAVA/02_COLLECTIONS/08_comparable_vs_comparator.md) · [09 thenComparing](01_JAVA/02_COLLECTIONS/09_thencomparing_chained_sorting.md) · [10 fail-fast-vs-safe](01_JAVA/02_COLLECTIONS/10_fail_fast_vs_fail_safe.md) · [11 priorityqueue](01_JAVA/02_COLLECTIONS/11_priorityqueue_min_heap.md)
  - **[demo/](01_JAVA/02_COLLECTIONS/demo)** — chala ke dekhne wala code: [hashmap](01_JAVA/02_COLLECTIONS/demo/hashmap) · [concurrenthashmap](01_JAVA/02_COLLECTIONS/demo/concurrenthashmap)

- **[03_JAVA_8](01_JAVA/03_JAVA_8)** — functional style (har modern codebase me) — [01 lambda](01_JAVA/03_JAVA_8/01_lambda_expressions.md) · [02 functional-interface](01_JAVA/03_JAVA_8/02_functional_interface_pfcs.md) · [03 method-reference](01_JAVA/03_JAVA_8/03_method_reference.md) · [04 streams](01_JAVA/03_JAVA_8/04_streams_api.md) · [05 optional](01_JAVA/03_JAVA_8/05_optional.md) · [06 stream-cheatsheet](01_JAVA/03_JAVA_8/06_stream_methods_cheatsheet.md)
  - **[STREAM_PRACTICE](01_JAVA/03_JAVA_8/STREAM_PRACTICE)** — khud likhe hue stream sawaal (Q1 se Q17 + REDO)

- **[04_MULTITHREADING](01_JAVA/04_MULTITHREADING)** — *biggest grill-risk* (theory + runnable demos) — [01 basics](01_JAVA/04_MULTITHREADING/01_thread_basics.md) · [02 lifecycle](01_JAVA/04_MULTITHREADING/02_thread_lifecycle.md) · [03 join](01_JAVA/04_MULTITHREADING/03_join.md) · [04 synchronized](01_JAVA/04_MULTITHREADING/04_synchronized.md) · [05 volatile](01_JAVA/04_MULTITHREADING/05_volatile.md) · [06 atomic/CAS](01_JAVA/04_MULTITHREADING/06_atomic_integer_cas.md) · [07 deadlock](01_JAVA/04_MULTITHREADING/07_deadlock.md) · [08 wait-vs-sleep](01_JAVA/04_MULTITHREADING/08_wait_vs_sleep.md) · [09 notify](01_JAVA/04_MULTITHREADING/09_notify_deep_dive.md) · [10 executor/pool](01_JAVA/04_MULTITHREADING/10_executor_service_thread_pool.md) · [11 future-vs-completablefuture](01_JAVA/04_MULTITHREADING/11_future_vs_completablefuture.md) · [12 producer-consumer](01_JAVA/04_MULTITHREADING/12_producer_consumer.md) · [13 threadlocal](01_JAVA/04_MULTITHREADING/13_threadlocal.md) · [14 lock-toolkit](01_JAVA/04_MULTITHREADING/14_lock_toolkit.md)
  - **[practical/](01_JAVA/04_MULTITHREADING/practical)** — chala-ke-dekhe wale demos — [ThreadLocalDemo](01_JAVA/04_MULTITHREADING/practical/ThreadLocalDemo.java) · [SafePubDemo](01_JAVA/04_MULTITHREADING/practical/SafePubDemo.java) · [DeadlockDemo](01_JAVA/04_MULTITHREADING/practical/DeadlockDemo.java) · [RaceDemo](01_JAVA/04_MULTITHREADING/practical/RaceDemo.java) · [ProducerConsumer](01_JAVA/04_MULTITHREADING/practical/ProducerConsumer.java)

- **[05_SOLID](01_JAVA/05_SOLID)** — design principles (LLD + code-review me) — [01 kya/kyun](01_JAVA/05_SOLID/01_solid_kya_hai_kyu.md) · [02 S](01_JAVA/05_SOLID/02_S_single_responsibility.md) · [03 O](01_JAVA/05_SOLID/03_O_open_closed.md) · [04 L](01_JAVA/05_SOLID/04_L_liskov_substitution.md) · [05 I](01_JAVA/05_SOLID/05_I_interface_segregation.md) · [06 D](01_JAVA/05_SOLID/06_D_dependency_inversion.md)

- **[06_DESIGN_PATTERNS](01_JAVA/06_DESIGN_PATTERNS)** — GoF patterns (LLD ki bhasha) — [00 ek nazar](01_JAVA/06_DESIGN_PATTERNS/00_ek_nazar.md) · [01 builder](01_JAVA/06_DESIGN_PATTERNS/01_builder.md) · [02 singleton](01_JAVA/06_DESIGN_PATTERNS/02_singleton.md) · [03 factory](01_JAVA/06_DESIGN_PATTERNS/03_factory.md) · [04 observer](01_JAVA/06_DESIGN_PATTERNS/04_observer.md) · [05 adapter](01_JAVA/06_DESIGN_PATTERNS/05_adapter.md) · [06 strategy](01_JAVA/06_DESIGN_PATTERNS/06_strategy.md)
  - **[practice](01_JAVA/06_DESIGN_PATTERNS/practice)** — chala ke dekhne wala code: [DP1 Singleton](01_JAVA/06_DESIGN_PATTERNS/practice/DP1_Singleton.java) · [DP2 Factory](01_JAVA/06_DESIGN_PATTERNS/practice/DP2_Factory.java) · [DP3 Observer](01_JAVA/06_DESIGN_PATTERNS/practice/DP3_Observer.java) · [DP4 Adapter](01_JAVA/06_DESIGN_PATTERNS/practice/DP4_Adapter.java) · [DP5 Strategy](01_JAVA/06_DESIGN_PATTERNS/practice/DP5_Strategy.java)


- **[07_SYSTEM_WRITE](01_JAVA/07_SYSTEM_WRITE)** — CodeSignal / Airbnb jaisa round: class ke method likho, tests pass karo — [L1 Wallet](01_JAVA/07_SYSTEM_WRITE/L1_Wallet.java) · [Autodesk Banking](01_JAVA/07_SYSTEM_WRITE/Autodesk_Banking.java) · [Autodesk Working Hours](01_JAVA/07_SYSTEM_WRITE/Autodesk_WorkingHours.java) · [Working Hours L2](01_JAVA/07_SYSTEM_WRITE/Autodesk_WorkingHours_L2.java) · syntax sheet = [OA syntax (C++ + Java)](08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md)

- **[00_NOTES_BOOK](01_JAVA/00_NOTES_BOOK)** — poore Java notes ek kitaab me ([PDF](01_JAVA/00_NOTES_BOOK/Arpan_Java_Notes_V90.pdf) · [DOCX](01_JAVA/00_NOTES_BOOK/Arpan_Java_Notes_V90.docx)).

### [02_SPRING](02_SPRING)
**Kya:** Spring Boot, request ke raaste ke order me: bean bane -> API -> DB -> transaction -> security -> peeche ke kaam -> test. &nbsp; **Kyu:** backend role ka dil; proxy / @Transactional / N+1 = deep-grill ke pasandeeda sawaal.

**Aaj kya padhna hai? Naam dhoondho, click karo:**

**[01_BASICS](02_SPRING/01_BASICS)** — bean kaise banti, kaun jodta

| Kya padhna | File |
|---|---|
| Spring kya hai, kyun aaya | [01 spring kya hai](02_SPRING/01_BASICS/01_spring_kya_hai.md) |
| Bean, IoC container, singleton | [02 beans](02_SPRING/01_BASICS/02_beans_ioc_container.md) |
| @Autowired, @Service, constructor injection | [03 annotations + DI](02_SPRING/01_BASICS/03_annotations_di_types.md) |
| Proxy, self call kyun nahi chalta | [04 proxy](02_SPRING/01_BASICS/04_proxy_jdk_cglib.md) |
| Auto-configuration | [05 auto-config](02_SPRING/01_BASICS/05_autoconfiguration.md) |
| Sab ek nazar me | [06 visual](02_SPRING/01_BASICS/06_spring_basics_visual.md) |
| Profiles (local, prod ki alag setting) | [PROFILES folder](02_SPRING/01_BASICS/PROFILES) |
| Chala ke dekhna: annotation andar se | [ReflectionAnnotationDemo](02_SPRING/01_BASICS/practical/ReflectionAnnotationDemo.java) |

**[02_API](02_SPRING/02_API)** — request aayi, jawab gaya

| Kya padhna | File |
|---|---|
| Request ka poora raasta (REST flow) | [01 rest flow](02_SPRING/02_API/01_rest_flow.md) |
| GraphQL | [02 graphql](02_SPRING/02_API/02_graphql.md) |
| GET / POST, 200 / 401 / 404 / 500, exception handler | [03 status code](02_SPRING/02_API/03_status_code.md) |

**[03_DATABASE](02_SPRING/03_DATABASE)** — Java object se DB ki row

| Kya padhna | File |
|---|---|
| JPA aur Hibernate me farak | [01 jpa vs hibernate](02_SPRING/03_DATABASE/01_jpa_vs_hibernate.md) |
| N+1 | [02 N+1](02_SPRING/03_DATABASE/02_n_plus_1_problem.md) |
| LAZY, EAGER, LazyInitializationException | [03 lazy vs eager](02_SPRING/03_DATABASE/03_lazy_vs_eager.md) |
| Dirty checking (bina save() ke save) | [04 dirty checking](02_SPRING/03_DATABASE/04_dirty_checking.md) |
| First level cache | [05 first level cache](02_SPRING/03_DATABASE/05_first_level_cache.md) |
| Cascade, orphanRemoval | [06 cascade](02_SPRING/03_DATABASE/06_cascade_types.md) |
| @OneToMany, @ManyToOne, mappedBy | [07 relationships](02_SPRING/03_DATABASE/07_relationship_mappings.md) |
| @Query, JPQL, native, DTO | [08 @Query + DTO](02_SPRING/03_DATABASE/08_custom_query_dto.md) |
| QueryDSL (filter badalte rahein) | [09 querydsl](02_SPRING/03_DATABASE/09_querydsl.md) |

**[04_TRANSACTION](02_SPRING/04_TRANSACTION)** — sab ho ya kuch na ho

| Kya padhna | File |
|---|---|
| @Transactional | [01 transactional](02_SPRING/04_TRANSACTION/01_transactional_complete.md) |
| Optimistic locking, @Version | [02 optimistic locking](02_SPRING/04_TRANSACTION/02_optimistic_locking.md) |
| Propagation, isolation, rollback ek nazar me | [03 visual](02_SPRING/04_TRANSACTION/03_transactional_visual.md) |

**[05_SECURITY](02_SPRING/05_SECURITY)** — andar kaun aayega

| Kya padhna | File |
|---|---|
| JWT, filter, Spring Security | [01 jwt](02_SPRING/05_SECURITY/01_jwt_complete.md) |
| Access / refresh token ek nazar me | [02 visual](02_SPRING/05_SECURITY/02_jwt_visual.md) |

**[06_BACKGROUND](02_SPRING/06_BACKGROUND)** — user ruke nahi, kaam peeche

| Kya padhna | File |
|---|---|
| @Async, @Scheduled | [01 async + scheduled](02_SPRING/06_BACKGROUND/01_async_scheduled.md) |
| @Cacheable, @CacheEvict | [02 cache](02_SPRING/06_BACKGROUND/02_cache.md) |
| KafkaTemplate, @KafkaListener | [03 spring kafka](02_SPRING/06_BACKGROUND/03_spring_kafka.md) |

**[07_TESTING](02_SPRING/07_TESTING)** — sach me chal raha?

| Kya padhna | File |
|---|---|
| JUnit, Mockito, @Mock, @InjectMocks | [01 unit testing](02_SPRING/07_TESTING/01_unit_testing_mockito.md) |
| **Test FAIL hua, kahan dekhun?** (OA se pehle ek nazar) | [02 fail dikha](02_SPRING/07_TESTING/02_fail_dikha_kahan_dekhun.md) |

Kafka andar se = [kafka_concepts (stadium)](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/kafka_concepts.md) · Docker aur K8s = neeche [05_INFRA_DEEP](05_INFRA_DEEP/DEVOPS)

### [07_PROJECTS](07_PROJECTS) — hands-on Spring Boot
**Kya:** 6 chalne wale projects (5 Spring Boot + 1 plain Java). &nbsp; **Kyu:** resume-backing + "tumne kya banaya" ka live proof; **usercrud = saara Spring concept ek jagah hands-on**.

- [usercrud](07_PROJECTS/usercrud) — **main sandbox** (sab concept live) · [mini_payment_ms](07_PROJECTS/mini_payment_ms) · [todoapp](07_PROJECTS/todoapp) · [Microservices-CRUD](07_PROJECTS/Microservices-CRUD) · [InsuranceManagementSystem](07_PROJECTS/InsuranceManagementSystem) · [SimpleBankSystem](07_PROJECTS/SimpleBankSystem)

> ★ usercrud ke [docker-compose.yml](07_PROJECTS/usercrud/docker-compose.yml) me MySQL · Kafka · Redis (master + replica + 3 sentinel).

#### usercrud — live demo sandbox
> Har concept ka live demo (usercrud me) + uska theory note:

| Concept | Live demo (usercrud me) | Theory note (kya+kyu) |
|---------|-------------------------|-----------------------|
| Proxy · singleton · prototype · BeanPostProcessor | [SpringInternalsDemo](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/demo/SpringInternalsDemo.java) `/internals` | [proxy JDK-vs-CGLIB](02_SPRING/01_BASICS/04_proxy_jdk_cglib.md) |
| Lazy vs Eager · LazyInitException + 2 fix | [LazyDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/LazyDemoController.java) | [lazy-vs-eager](02_SPRING/03_DATABASE/03_lazy_vs_eager.md) |
| N+1 problem (live) | [N1Controller](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/N1Controller.java) · [N1Seeder](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/N1Seeder.java) | [N+1](02_SPRING/03_DATABASE/02_n_plus_1_problem.md) |
| Optimistic locking (@Version conflict) | [OptLockController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/OptLockController.java) | [optimistic-lock](02_SPRING/04_TRANSACTION/02_optimistic_locking.md) |
| QueryDSL dynamic query | [UserSearchController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/UserSearchController.java) · [QueryDslConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/config/QueryDslConfig.java) | [querydsl](02_SPRING/03_DATABASE/09_querydsl.md) |
| GraphQL (client picks fields) | [UserGraphQLController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/UserGraphQLController.java) | [graphql](02_SPRING/02_API/02_graphql.md) |
| @Async · @Scheduled | [AsyncDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/AsyncDemoController.java) · [DemoJobs](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/DemoJobs.java) | [async-scheduled](02_SPRING/06_BACKGROUND/01_async_scheduled.md) |
| @Cacheable · @CacheEvict | [CacheDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/CacheDemoController.java) · [CacheDemoService](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/service/CacheDemoService.java) | [cache](02_SPRING/06_BACKGROUND/02_cache.md) |
| Kafka produce/consume · DLQ · idempotency | [KafkaProducerController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/KafkaProducerController.java) · [KafkaConsumer](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/KafkaConsumer.java) · [KafkaConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/config/KafkaConfig.java) · [IdempotencyController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/IdempotencyController.java) | [spring-kafka](02_SPRING/06_BACKGROUND/03_spring_kafka.md) |
| JWT · Spring Security filter-chain | [AuthController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/AuthController.java) · [SecurityConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/security/SecurityConfig.java) | [jwt-complete](02_SPRING/05_SECURITY/01_jwt_complete.md) |
| volatile visibility (live) | [VolatileDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/VolatileDemoController.java) | [volatile](01_JAVA/04_MULTITHREADING/05_volatile.md) |
| Rate limiter | [RateLimitController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/RateLimitController.java) | [rate-limiter (HLD)](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/02_rate_limiter.md) |

---

# 4. BAAKI

### [03_LLD](03_LLD) — code me 11 design
**Kya:** classic OOP designs, poore working code me. &nbsp; **Kyu:** LLD round — class-nikaalna + patterns lagana **bolke** dikhana.

- [01 parking-lot](03_LLD/01_parking_lot) · [02 bookmyshow](03_LLD/02_bookmyshow) · [03 tictactoe](03_LLD/03_tictactoe) · [04 snake-ladder](03_LLD/04_snake_ladder) · [05 elevator](03_LLD/05_elevator) · [06 atm](03_LLD/06_atm_machine) · [07 bank-account](03_LLD/07_bank_account) · [08 shopping-cart](03_LLD/08_shopping_cart) · [09 library](03_LLD/09_library) · [10 vending-machine](03_LLD/10_vending_machine) · [11 hotel-booking](03_LLD/11_hotel_booking)

### [09_DATABASE](09_DATABASE)
**Kya:** DB internals hands-on (index/txn/lock). &nbsp; **Kyu:** backend + HLD ka data-layer — "query slow kyun / deadlock kaise" real Qs.

[01 indexing](09_DATABASE/01_indexing_practical.md) · [02 transaction-internals](09_DATABASE/02_transaction_internals.md) · [03 zero-downtime-add-column](09_DATABASE/03_zero_downtime_add_column.md) · [04 joins](09_DATABASE/04_joins.md) · [05 normalization](09_DATABASE/05_normalization.md) · [06 ACID](09_DATABASE/06_acid.md) · [07 isolation-levels](09_DATABASE/07_isolation_levels.md) · [08 deadlock](09_DATABASE/08_deadlock.md) · [09 window-functions](09_DATABASE/09_window_functions.md)

### [06_COMPARES](06_COMPARES) — 14 "X vs Y"
**Kya:** side-by-side tulna, ek-ek file. &nbsp; **Kyu:** rapid-fire — interviewer "farak batao" pooche to turant chahiye.

[01 sql-vs-nosql](06_COMPARES/01_sql_vs_nosql.md) · [02 tcp-vs-udp](06_COMPARES/02_tcp_vs_udp.md) · [03 http-vs-https](06_COMPARES/03_http_vs_https.md) · [04 monolith-vs-microservices](06_COMPARES/04_monolith_vs_microservices.md) · [05 stateful-vs-stateless](06_COMPARES/05_stateful_vs_stateless.md) · [06 sync-vs-async](06_COMPARES/06_sync_vs_async.md) · [07 authn-vs-authz](06_COMPARES/07_authentication_vs_authorization.md) · [08 process-vs-thread](06_COMPARES/08_process_vs_thread.md) · [09 concurrency-vs-parallelism](06_COMPARES/09_concurrency_vs_parallelism.md) · [10 rest-vs-graphql](06_COMPARES/10_rest_vs_graphql.md) · [11 http-versions](06_COMPARES/11_http_versions.md) · [12 ws-vs-sse-vs-polling](06_COMPARES/12_websockets_vs_sse_vs_long_polling.md) · [13 jwt-vs-oauth](06_COMPARES/13_jwt_vs_oauth.md) · [14 kafka-vs-rabbitmq](06_COMPARES/14_kafka_vs_rabbitmq.md)

### [10_BEHAVIORAL](10_BEHAVIORAL) — STAR
**Kya:** JP-fit STAR kahaniyaan (12 STAR + JP company + why JP). &nbsp; **Kyu:** pura behavioral round; "tell me about a time".

[01 JP-company](10_BEHAVIORAL/01_JP_COMPANY.md) · [02 why-JP](10_BEHAVIORAL/02_WHY_JP.md) · [03 STAR: HikariCP](10_BEHAVIORAL/03_STAR_HikariCP.md) · [04 STAR: WAF-IP](10_BEHAVIORAL/04_STAR_WAF_IP.md) · [05 STAR: payment](10_BEHAVIORAL/05_STAR_Doximity_Payment.md) · [06 STAR: mentoring](10_BEHAVIORAL/06_STAR_Mentoring.md) · [07 STAR: failure-JDK](10_BEHAVIORAL/07_STAR_Failure_JDK.md) · [08 STAR: SQLi-WAF](10_BEHAVIORAL/08_STAR_SQLi_WAF.md) · [09 STAR: SMS opt-out](10_BEHAVIORAL/09_STAR_SMS_OptOut.md) · [10 STAR: email dedup](10_BEHAVIORAL/10_STAR_Email_Dedup.md) · [11 STAR: MongoDB sync](10_BEHAVIORAL/11_STAR_MongoDB_Sync.md) · [12 STAR: Fargate subnets](10_BEHAVIORAL/12_STAR_Fargate_Subnets.md) · [13 STAR: $0 pricing](10_BEHAVIORAL/13_STAR_Zero_Pricing.md) · [14 STAR: Lambda throttle](10_BEHAVIORAL/14_STAR_Lambda_Throttle.md)

### [12_CODE_REVIEW](12_CODE_REVIEW)
**Kya:** PR-review round ka framework. &nbsp; **Kyu:** JP Superday me ~10 min ka asli PR — bug + style.

[PR review](12_CODE_REVIEW/PR_REVIEW.md) — upar DRILL KA HISAAB, phir chhoot rahe / pakde, checklist (12 jagah), FAISLA line.

### [11_GIT](11_GIT)
**Kya:** git ke woh corner jo interview/PR me aate. &nbsp; **Kyu:** code-review + daily workflow Qs.

[01 line-endings CRLF-vs-LF](11_GIT/01_line_endings_CRLF_vs_LF.md) · [02 stacked-PRs](11_GIT/02_stacked_PRs.md) · [03 merge-vs-rebase](11_GIT/03_merge_vs_rebase.md) · [04 index.lock](11_GIT/04_index_lock.md)

### [13_TOOLS](13_TOOLS)
**Kya:** roz ke tool ki tips. &nbsp; **Kyu:** library / Spring ka asli code khol ke dekhna (interface -> implementation), live coding me tez chalna.

[IntelliJ tips](13_TOOLS/INTELLIJ_TIPS.md) — Ctrl+Alt+B · Ctrl+N · Alt+F7.

### [05_INFRA_DEEP](05_INFRA_DEEP)
**Kya:** network/infra deep-dives + devops commands + chal-ke-dekhe demos. &nbsp; **Kyu:** HLD me "deploy/scale/monitor kaise" ki depth aur STAR ke liye asli material.

- CDN · DNS · WAF · monitoring · LB ke notes = [04_HLD/FOUNDATIONS](04_HLD/FOUNDATIONS). Yahan: [load-test demo](05_INFRA_DEEP/LOADTEST_SCALE_DEMO/NOTES.md)
- **[DEVOPS](05_INFRA_DEEP/DEVOPS)** — cheat-commands — [AWS](05_INFRA_DEEP/DEVOPS/AWS) · [DOCKER](05_INFRA_DEEP/DEVOPS/DOCKER) · [K8S](05_INFRA_DEEP/DEVOPS/K8S)
- **[DOCKER](05_INFRA_DEEP/DEVOPS/DOCKER)** — containerize + compose — [foundation](05_INFRA_DEEP/DEVOPS/DOCKER/01_foundation.md) · [spring+mysql](05_INFRA_DEEP/DEVOPS/DOCKER/02_spring_mysql_host.md) · [volumes](05_INFRA_DEEP/DEVOPS/DOCKER/03_volumes.md) · [transition](05_INFRA_DEEP/DEVOPS/DOCKER/04_transition.md) · [networks](05_INFRA_DEEP/DEVOPS/DOCKER/05_networks.md) · [compose](05_INFRA_DEEP/DEVOPS/DOCKER/06_docker_compose.md) · [reference](05_INFRA_DEEP/DEVOPS/DOCKER/07_reference.md) · [revision (visual)](05_INFRA_DEEP/DEVOPS/DOCKER/08_revision_visual.md) · [multistage](05_INFRA_DEEP/DEVOPS/DOCKER/09_multistage_builds.md) · [arg-vs-env](05_INFRA_DEEP/DEVOPS/DOCKER/10_arg_vs_env.md)
- **[K8S](05_INFRA_DEEP/DEVOPS/K8S)** — orchestration basics — [why/arch](05_INFRA_DEEP/DEVOPS/K8S/01_why_k8s_and_architecture.md) · [pod](05_INFRA_DEEP/DEVOPS/K8S/02_pod.md) · [deployment](05_INFRA_DEEP/DEVOPS/K8S/03_deployment.md) · [service](05_INFRA_DEEP/DEVOPS/K8S/04_service.md) · [ingress](05_INFRA_DEEP/DEVOPS/K8S/05_ingress.md) · [configmap/secret](05_INFRA_DEEP/DEVOPS/K8S/06_configmap_secret.md) · [practical: usercrud ka asli deployment](05_INFRA_DEEP/DEVOPS/K8S/PRACTICAL/01_practical_journey.md)
- **Hands-on demos:** [LB_DEMO](05_INFRA_DEEP/LB_DEMO) · [MONITORING_DEMO](05_INFRA_DEEP/MONITORING_DEMO) · [LOADTEST_SCALE_DEMO](05_INFRA_DEEP/LOADTEST_SCALE_DEMO)

---

> Har link actual repo file/folder pe jaata — click karo, seedha khul jaayega.

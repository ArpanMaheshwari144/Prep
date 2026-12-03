# Prep — Backend Engineering Interview Workspace

Java / Spring backend interview prep — DSA, system design, projects, hands-on notes.
**Har heading/link click → seedha wahi note ya folder khul jaata.** Har section ke saath **Kya hai** + **Kyu matter karta** likha hai — kholne se pehle hi pata chal jaaye.

```
SAFAR (March: khaali folder)  ->  aaj (3-Dec)
  Java + Spring poora · LLD 11 · 6 project
  HLD: 24 design (main file + hand notes) · 20 POORA (FR se ant tak + API) · FR / NFR naye saanche (SCALD) me 20 · 19 foundation · 7 hands-on
  DSA: 18 pattern · 195 problem + 180 REDO = 375 .cpp · pattern sheet (20 file, 191 sawaal)
  STAR 12 kahani · PR review framework · DB internals
```

---

## ★ PADHNE KA NAQSHA — aaj kya padhun, kahan hai

### 1. DSA — OA ka gate, sabse pehle
| Kya | Kahan |
|---|---|
| **Shuru yahan** | [00 SHURU](08_DSA/00_PATTERN_SHEET/00_SHURU.md) — PEHLE YE ("n kitna?" se shuru) · DECISION · EDGE · NAAM-SE-CONFUSE |
| **OA ke din** | [19 OA syntax](08_DSA/00_PATTERN_SHEET/19_JAVA_SYNTAX_OA.md) — upar C++ ke OA tools (stringstream, getline, minus %, time), phir Java |
| **18 pattern sheet** | [01 two ptr](08_DSA/00_PATTERN_SHEET/01_TWO_POINTER.md) · [02 SW](08_DSA/00_PATTERN_SHEET/02_SLIDING_WINDOW.md) · [03 hashing](08_DSA/00_PATTERN_SHEET/03_HASHING.md) · [04 prefix](08_DSA/00_PATTERN_SHEET/04_PREFIX_SUM.md) · [05 matrix](08_DSA/00_PATTERN_SHEET/05_MATRIX.md) · [06 stack](08_DSA/00_PATTERN_SHEET/06_STACK.md) · [07 BS](08_DSA/00_PATTERN_SHEET/07_BINARY_SEARCH.md) · [08 LL](08_DSA/00_PATTERN_SHEET/08_LINKED_LIST.md) · [09 design](08_DSA/00_PATTERN_SHEET/09_DESIGN.md) · [10 kadane](08_DSA/00_PATTERN_SHEET/10_KADANE.md) · [11 bit](08_DSA/00_PATTERN_SHEET/11_BIT_MANIPULATION.md) · [12 trees](08_DSA/00_PATTERN_SHEET/12_TREES.md) · [13 graphs](08_DSA/00_PATTERN_SHEET/13_GRAPHS.md) · [14 heap](08_DSA/00_PATTERN_SHEET/14_HEAP.md) · [15 intervals](08_DSA/00_PATTERN_SHEET/15_INTERVALS.md) · [16 backtracking](08_DSA/00_PATTERN_SHEET/16_BACKTRACKING.md) · [17 DP](08_DSA/00_PATTERN_SHEET/17_DP.md) · [18 greedy](08_DSA/00_PATTERN_SHEET/18_GREEDY.md) |
| **Code (195 + 180 REDO)** | [08_DSA](08_DSA) — har pattern ki ginti neeche [DSA section](#08_dsa--18-pattern--195-problem--180-redo--375-cpp) me |
| **Java me DSA** | [01_JAVA/10_DSA_IN_JAVA](01_JAVA/10_DSA_IN_JAVA) — kiye hue sawaal Java me, syntax ka haath |

### 2. HLD — tera strong zone
| Kya | Kahan |
|---|---|
| **24 design** (main file + hand notes, 20 POORA) | [SYSTEM_DESIGNS](04_HLD/SYSTEM_DESIGNS) — poori list neeche [HLD section](#04_hld--tera-strong-zone) me; revision = hand notes ka "Ek nazar" |
| **Neev** | [19 FOUNDATIONS](04_HLD/FOUNDATIONS) · [Kafka stadium](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/kafka_concepts.md) · [CAP](04_HLD/FOUNDATIONS/08_cap_theorem.md) |
| **Chala ke dekha** | [7 HANDS_ON](04_HLD/HANDS_ON) |

### 3. Java + Spring
| Kya | Kahan |
|---|---|
| **Java** | [01_JAVA](01_JAVA) — core · collections · Java 8 · multithreading · SOLID · patterns · testing |
| **OA: class + tests** | [09_SYSTEM_WRITE](01_JAVA/09_SYSTEM_WRITE) — L1 Wallet · Autodesk Banking · Working Hours |
| **Spring** | [02_SPRING](02_SPRING) — basics · @Transactional · JWT · Hibernate · Docker · K8s · Kafka · cache · async |
| **Projects** | [07_PROJECTS](07_PROJECTS) — usercrud = saara Spring live |

### 4. Baaki
[03_LLD](03_LLD) (11 design) · [09_DATABASE](09_DATABASE) (9) · [06_COMPARES](06_COMPARES) (14 "X vs Y") · [10_BEHAVIORAL](10_BEHAVIORAL) (STAR) · [12_CODE_REVIEW](12_CODE_REVIEW) (PR drill) · [11_GIT](11_GIT) · [13_TOOLS](13_TOOLS) · [05_INFRA_DEEP](05_INFRA_DEEP)

> ★ **Roz-revise pinned:** **[DSA Pattern Sheet](08_DSA/00_PATTERN_SHEET/00_SHURU.md)** (gate ki chaabi, 20 file: 00 + 18 pattern + OA syntax) · **[PR Review](12_CODE_REVIEW/PR_REVIEW.md)** (shikaar list)

---

## [08_DSA](08_DSA) — 18 pattern · 195 problem + 180 REDO = 375 .cpp
**Kya:** pattern-wise solved problems (sirf C++) + pattern sheet. &nbsp; **Kyu:** interview ka **gate** — pass karna hai. Ab naya nahi, sirf REVISE + redo.

- ★ **[PATTERN_SHEET](08_DSA/00_PATTERN_SHEET)** — "gate ki chaabi", 20 file (00 + 18 pattern + 19 OA syntax), 191 sawaal. Har sawaal: SAWAAL (e.g. + kyun) · CHAABI · WARNING (teri purani galti) · CODE (tera code).
  - [00 SHURU](08_DSA/00_PATTERN_SHEET/00_SHURU.md) (PEHLE YE, "n kitna?" se shuru · DECISION · EDGE list · NAAM-SE-CONFUSE A-E · MATHS KA KHEL)
  - [01 two pointer](08_DSA/00_PATTERN_SHEET/01_TWO_POINTER.md) · [02 sliding window](08_DSA/00_PATTERN_SHEET/02_SLIDING_WINDOW.md) · [03 hashing](08_DSA/00_PATTERN_SHEET/03_HASHING.md) · [04 prefix sum](08_DSA/00_PATTERN_SHEET/04_PREFIX_SUM.md) · [05 matrix](08_DSA/00_PATTERN_SHEET/05_MATRIX.md) · [06 stack](08_DSA/00_PATTERN_SHEET/06_STACK.md) · [07 binary search](08_DSA/00_PATTERN_SHEET/07_BINARY_SEARCH.md) · [08 linked list](08_DSA/00_PATTERN_SHEET/08_LINKED_LIST.md) · [09 design](08_DSA/00_PATTERN_SHEET/09_DESIGN.md)
  - [10 kadane](08_DSA/00_PATTERN_SHEET/10_KADANE.md) · [11 bit](08_DSA/00_PATTERN_SHEET/11_BIT_MANIPULATION.md) · [12 trees](08_DSA/00_PATTERN_SHEET/12_TREES.md) · [13 graphs](08_DSA/00_PATTERN_SHEET/13_GRAPHS.md) · [14 heap](08_DSA/00_PATTERN_SHEET/14_HEAP.md) · [15 intervals](08_DSA/00_PATTERN_SHEET/15_INTERVALS.md) · [16 backtracking](08_DSA/00_PATTERN_SHEET/16_BACKTRACKING.md) · [17 DP](08_DSA/00_PATTERN_SHEET/17_DP.md) · [18 greedy](08_DSA/00_PATTERN_SHEET/18_GREEDY.md) · [19 OA syntax: C++ tools + Java](08_DSA/00_PATTERN_SHEET/19_JAVA_SYNTAX_OA.md)

| # | Pattern | Problems | REDO | | # | Pattern | Problems | REDO |
|---|---------|----------|------|---|---|---------|----------|------|
| 01 | [TWO_POINTER](08_DSA/01_TWO_POINTER) | 18 | 11 | | 10 | [KADANE](08_DSA/10_KADANE) | 9 | 12 |
| 02 | [SLIDING_WINDOW](08_DSA/02_SLIDING_WINDOW) | 17 | 13 | | 11 | [BIT_MANIPULATION](08_DSA/11_BIT_MANIPULATION) | 1 | 2 |
| 03 | [HASHING](08_DSA/03_HASHING) | 16 | 18 | | 12 | [TREES](08_DSA/12_TREES) | 17 | 6 |
| 04 | [PREFIX_SUM](08_DSA/04_PREFIX_SUM) | 7 | 11 | | 13 | [GRAPHS](08_DSA/13_GRAPHS) | 13 | 11 |
| 05 | [MATRIX](08_DSA/05_MATRIX) | 4 | 7 | | 14 | [HEAP](08_DSA/14_HEAP) | 9 | 7 |
| 06 | [STACK](08_DSA/06_STACK) | 15 | 9 | | 15 | [INTERVALS](08_DSA/15_INTERVALS) | 4 | 5 |
| 07 | [BINARY_SEARCH](08_DSA/07_BINARY_SEARCH) | 13 | 12 | | 16 | [BACKTRACKING](08_DSA/16_BACKTRACKING) | 8 | 9 |
| 08 | [LINKED_LIST](08_DSA/08_LINKED_LIST) | 14 | 9 | | 17 | [DP](08_DSA/17_DP) | 20 | 18 |
| 09 | [DESIGN](08_DSA/09_DESIGN) | 3 | 6 | | 18 | [GREEDY](08_DSA/18_GREEDY) | 6 | 7 |

**Naya maal (25-Nov se, sirf nayi trick wale; list = PROGRESS):** [150 RPN](08_DSA/06_STACK/14_evaluate_reverse_polish_notation.cpp) + [REDO_1](08_DSA/06_STACK/14_evaluate_reverse_polish_notation_REDO_1.cpp) (stack) · [763 partition labels](08_DSA/18_GREEDY/06_partition_labels.cpp) + [REDO_1](08_DSA/18_GREEDY/06_partition_labels_REDO_1.cpp) (greedy, aakhri index) · [853 car fleet](08_DSA/06_STACK/15_car_fleet.cpp) (stack, `stack<double>`) · [518 coin change II](08_DSA/17_DP/16_coin_change_II.cpp) (DP, ginti = take + notTake) · [981 time based key-value](08_DSA/07_BINARY_SEARCH/13_time_based_key_value_store.cpp) (BS, aakhri waqt <= timestamp) · [143 reorder list](08_DSA/08_LINKED_LIST/14_reorder_list.cpp) + [REDO_1](08_DSA/08_LINKED_LIST/14_reorder_list_REDO_1.cpp) (stack, aakhir me `next = NULL`) · [787 cheapest flights](08_DSA/13_GRAPHS/13_cheapest_flights_k_stops.cpp) (queue {stops, node, dist}) · [count subsets K](08_DSA/17_DP/17_count_subsets_with_sum_k.cpp) / [count partitions diff](08_DSA/17_DP/18_count_partitions_with_difference.cpp) / [494 target sum](08_DSA/17_DP/19_target_sum.cpp) (DP) · [40 combination sum II](08_DSA/16_BACKTRACKING/08_combination_sum_ii.cpp) (sort + dupe skip) · [45 jump game II](08_DSA/18_GREEDY/07_jump_game_ii.cpp) (greedy, range l, r + farthest). Sab sheet me apne pattern ke neeche.

**Java me DSA (practice, 3-Dec se):** [01_JAVA/10_DSA_IN_JAVA](01_JAVA/10_DSA_IN_JAVA) — C++ me kiye hue sawaal Java me, sirf syntax ka haath chalane ko: [JumpGameII](01_JAVA/10_DSA_IN_JAVA/JumpGameII.java). Agle: heap (PriorityQueue), map / SW (HashMap).

---

## [04_HLD](04_HLD) — tera strong zone
**Kya:** 24 poore design (scene-mock se bane, hand notes = sach, main file unse; cross-question usi kadam me) + neev (19 foundations) + hands-on demo. &nbsp; **Kyu:** JP ka pura ek round; tera favourite — yahan sabse confident.

- ★★ **MAIN FILE** ([SYSTEM_DESIGNS](04_HLD/SYSTEM_DESIGNS)) — poora design: FR, NFR, kadam, diagram. **POORA** = FR se ant tak bol liya + API ho gaya. FR / NFR = user ki journey (FR) + SCALD (S scalability · C consistency · A availability, sirf jab faisla ho · L latency · D durability), har file me "X pe chala ke". Tasveer = [00_IMG](04_HLD/SYSTEM_DESIGNS/00_IMG).
  - [01 url-shortener](04_HLD/SYSTEM_DESIGNS/01_url_shortener/01_url_shortener.md) — **POORA** (FR se ant tak + API)
  - [02 rate-limiter](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/02_rate_limiter.md) — **POORA** (FR se ant tak + API)
  - [03 twitter-feed](04_HLD/SYSTEM_DESIGNS/03_twitter_feed/03_twitter_feed.md) — **POORA** (FR se ant tak + API)
  - [04 notification](04_HLD/SYSTEM_DESIGNS/04_notification_system/04_notification_system.md)
  - [05 stock-broker](04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/05_stock_broker_trading.md) — **POORA** (FR se ant tak + API)
  - [06 payment](04_HLD/SYSTEM_DESIGNS/06_payment_system/06_payment_system.md) — **POORA** (FR se ant tak + API)
  - [07 file-upload](04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/07_file_upload.md)
  - [08 news-aggregator](04_HLD/SYSTEM_DESIGNS/08_news_aggregator/08_news_aggregator.md)
  - [09 bookmyshow](04_HLD/SYSTEM_DESIGNS/09_bookmyshow/09_bookmyshow.md) — **POORA** (FR se ant tak + API)
  - [10 distributed-cache](04_HLD/SYSTEM_DESIGNS/10_distributed_cache/10_distributed_cache.md) — **POORA** (FR se ant tak + API)
  - [11 google-docs-collab](04_HLD/SYSTEM_DESIGNS/11_google_docs_collab/11_google_docs_collab.md)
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

- ★★ **HAND NOTES** — Arpan ke shabd, revision yahin se.
  - [01 URL (token counter)](04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [02 rate limiter (OTP button)](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [03 twitter (Ravi + King Kohli)](04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [04 notification (Arpan ka order)](04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md)
  - [05 stock (Arpan-Ravi)](04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/STOCK_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [06 payment (dukaan pe pay)](04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [07 file upload (YouTube jaisa peeche)](04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/FILE_UPLOAD_HAND_NOTES.md)
  - [08 news (Arpan News)](04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md)
  - [09 BMS (do counter, ek seat)](04_HLD/SYSTEM_DESIGNS/09_bookmyshow/BMS_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [10 cache (profile page)](04_HLD/SYSTEM_DESIGNS/10_distributed_cache/CACHE_HAND_NOTES.md) — **POORA** (FR se ant tak + API)
  - [11 docs (trip plan doc)](04_HLD/SYSTEM_DESIGNS/11_google_docs_collab/DOCS_HAND_NOTES.md)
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


- **[FOUNDATIONS](04_HLD/FOUNDATIONS)** — building-blocks (har design inhi se bante) — [01 hld-kya-hai](04_HLD/FOUNDATIONS/01_hld_kya_hai.md) · [02 capacity-estimation](04_HLD/FOUNDATIONS/02_capacity_estimation.md) · [03 load-balancing](04_HLD/FOUNDATIONS/03_load_balancing.md) · [04 caching](04_HLD/FOUNDATIONS/04_caching.md) · [05 replication](04_HLD/FOUNDATIONS/05_database_replication.md) · [06 sharding](04_HLD/FOUNDATIONS/06_database_sharding.md) · [07 message-queues](04_HLD/FOUNDATIONS/07_message_queues.md) · [08 CAP](04_HLD/FOUNDATIONS/08_cap_theorem.md) · [09 db-what-when](04_HLD/FOUNDATIONS/09_databases_what_when.md) (+ interview me kaunsa DB: 4 sawaal) · [10 ms-communication](04_HLD/FOUNDATIONS/10_ms_communication.md) (+ 3 service se maal jodna: timeout · breaker · PARTIAL) · [11 reliability/SPOF](04_HLD/FOUNDATIONS/11_reliability_spof_cloud.md) · [12 elasticsearch](04_HLD/FOUNDATIONS/12_elasticsearch_search.md) · [13 snowflake-id](04_HLD/FOUNDATIONS/13_distributed_id_snowflake.md) · [14 jab-ilaaj-hi-bimari-bane](04_HLD/FOUNDATIONS/14_jab_ilaaj_hi_bimari_bane.md) (HUB: LB, cache, limiter, queue, CAP, SPOF, CDN ki ek hi shakal) · [15 CDN](04_HLD/FOUNDATIONS/15_cdn.md) · [16 DNS](04_HLD/FOUNDATIONS/16_dns.md) · [17 WAF](04_HLD/FOUNDATIONS/17_waf.md) · [18 monitoring](04_HLD/FOUNDATIONS/18_monitoring.md) · [19 url-browser-journey](04_HLD/FOUNDATIONS/19_url_browser_journey.md)

- **[KAHANIYAN](04_HLD/KAHANIYAN)** — tool kaise bana, sirf jaankari ke liye (interview ka sawaal nahi): [Redis](04_HLD/KAHANIYAN/redis.md) · [Kafka](04_HLD/KAHANIYAN/kafka.md) · [RabbitMQ](04_HLD/KAHANIYAN/rabbitmq.md) (2007, JP Morgan ka AMQP; 2021 me Streams)


> ★ **DO FOUNDATION FILE ME LIVE HANDS-ON HAI** (padha hua nahi — CHALA KE dekha, har command + asli output):
> · [04 caching](04_HLD/FOUNDATIONS/04_caching.md) — eviction (`allkeys-lru` vs `volatile-lru`) · replication · read-only replica · haath-se failover → **split brain** · `stop` vs `kill` (RDB) · replica ≠ backup · **Sentinel se khud-b-khud failover 800ms me**
> · [07 message-queues](04_HLD/FOUNDATIONS/07_message_queues.md) — Kafka **replay** (offset reset) · **rebalance** (1→2→3→4 consumer, chautha khaali) · partition = parallelism ki chhat

- ★ **[HANDS_ON](04_HLD/HANDS_ON)** — cross-question ka "kya tootta" **chala ke dekha**; asli output + nichod har folder ke README me:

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

## [01_JAVA](01_JAVA)
**Kya:** poori Java language + concurrency + design. &nbsp; **Kyu:** Java grill round ka core; multithreading + collections-internal = sabse zyada poochte.

- **[01_CORE_JAVA](01_JAVA/01_CORE_JAVA)** — language ki neev — [OOP](01_JAVA/01_CORE_JAVA/01_OOP) (kya-hai · 4-pillars · abstract-vs-interface · overloading-vs-overriding · immutable · constructor-chaining · type-casting · instanceof) · [STRING](01_JAVA/01_CORE_JAVA/02_STRING) (immutable · builder/buffer) · [KEYWORDS](01_JAVA/01_CORE_JAVA/03_KEYWORDS) (static · final · this-vs-super) · [CORE_EXTRAS](01_JAVA/01_CORE_JAVA/04_CORE_EXTRAS) (jdk/jre/jvm · access-modifiers · wrapper/autobox · GC · enum · pass-by-value) · [EXCEPTIONS](01_JAVA/01_CORE_JAVA/05_EXCEPTIONS) (checked-vs-unchecked · try/catch/finally)

- **[02_COLLECTIONS](01_JAVA/02_COLLECTIONS)** — *internal working* (interview-favourite: "HashMap andar kaise?") — [01 hashmap-internal](01_JAVA/02_COLLECTIONS/01_hashmap_internal.md) · [02 hashmap-vs-CHM](01_JAVA/02_COLLECTIONS/02_hashmap_vs_concurrenthashmap.md) · [03 arraylist](01_JAVA/02_COLLECTIONS/03_arraylist_internal.md) · [04 linkedlist](01_JAVA/02_COLLECTIONS/04_linkedlist_internal.md) · [05 iterator-vs-listiterator](01_JAVA/02_COLLECTIONS/05_iterator_vs_listiterator.md) · [06 hashmap/linkedhashmap/treemap](01_JAVA/02_COLLECTIONS/06_hashmap_linkedhashmap_treemap.md) · [07 hashset](01_JAVA/02_COLLECTIONS/07_hashset_internal.md) · [08 comparable-vs-comparator](01_JAVA/02_COLLECTIONS/08_comparable_vs_comparator.md) · [09 thenComparing](01_JAVA/02_COLLECTIONS/09_thencomparing_chained_sorting.md) · [10 fail-fast-vs-safe](01_JAVA/02_COLLECTIONS/10_fail_fast_vs_fail_safe.md) · [11 priorityqueue](01_JAVA/02_COLLECTIONS/11_priorityqueue_min_heap.md)
  - **[demo/](01_JAVA/02_COLLECTIONS/demo)** — chala ke dekhne wala code: [hashmap](01_JAVA/02_COLLECTIONS/demo/hashmap) (H1-H6: index, takkar, spread, bucket, get, contract) · [concurrenthashmap](01_JAVA/02_COLLECTIONS/demo/concurrenthashmap) (C1-C4: takkar, concurrent, check-then-act, ilaaj)

- **[03_JAVA_8](01_JAVA/03_JAVA_8)** — functional style (har modern codebase me) — [01 lambda](01_JAVA/03_JAVA_8/01_lambda_expressions.md) · [02 functional-interface](01_JAVA/03_JAVA_8/02_functional_interface_pfcs.md) · [03 method-reference](01_JAVA/03_JAVA_8/03_method_reference.md) · [04 streams](01_JAVA/03_JAVA_8/04_streams_api.md) · [05 optional](01_JAVA/03_JAVA_8/05_optional.md) · [06 stream-cheatsheet](01_JAVA/03_JAVA_8/06_stream_methods_cheatsheet.md)

- **[04_MULTITHREADING](01_JAVA/04_MULTITHREADING)** — *biggest grill-risk* (theory + runnable demos) — [01 basics](01_JAVA/04_MULTITHREADING/01_thread_basics.md) · [02 lifecycle](01_JAVA/04_MULTITHREADING/02_thread_lifecycle.md) · [03 join](01_JAVA/04_MULTITHREADING/03_join.md) · [04 synchronized](01_JAVA/04_MULTITHREADING/04_synchronized.md) · [05 volatile](01_JAVA/04_MULTITHREADING/05_volatile.md) · [06 atomic/CAS](01_JAVA/04_MULTITHREADING/06_atomic_integer_cas.md) · [07 deadlock](01_JAVA/04_MULTITHREADING/07_deadlock.md) · [08 wait-vs-sleep](01_JAVA/04_MULTITHREADING/08_wait_vs_sleep.md) · [09 notify](01_JAVA/04_MULTITHREADING/09_notify_deep_dive.md) · [10 executor/pool](01_JAVA/04_MULTITHREADING/10_executor_service_thread_pool.md) · [11 future-vs-completablefuture](01_JAVA/04_MULTITHREADING/11_future_vs_completablefuture.md) · [12 producer-consumer](01_JAVA/04_MULTITHREADING/12_producer_consumer.md) · [13 threadlocal](01_JAVA/04_MULTITHREADING/13_threadlocal.md) · **[14 lock-toolkit](01_JAVA/04_MULTITHREADING/14_lock_toolkit.md)** (ReadWriteLock · Semaphore · CountDownLatch · CyclicBarrier — kaunsa kab)
  - **[practical/](01_JAVA/04_MULTITHREADING/practical)** — chala-ke-dekhe wale demos — [ThreadLocalDemo](01_JAVA/04_MULTITHREADING/practical/ThreadLocalDemo.java) (isolation + pool-leak + fix) · [SafePubDemo](01_JAVA/04_MULTITHREADING/practical/SafePubDemo.java) · [DeadlockDemo](01_JAVA/04_MULTITHREADING/practical/DeadlockDemo.java) · [RaceDemo](01_JAVA/04_MULTITHREADING/practical/RaceDemo.java) · [ProducerConsumer](01_JAVA/04_MULTITHREADING/practical/ProducerConsumer.java)

- **[05_SOLID](01_JAVA/05_SOLID)** — design principles (LLD + code-review me) — [01 kya/kyun](01_JAVA/05_SOLID/01_solid_kya_hai_kyu.md) · [02 S](01_JAVA/05_SOLID/02_S_single_responsibility.md) · [03 O](01_JAVA/05_SOLID/03_O_open_closed.md) · [04 L](01_JAVA/05_SOLID/04_L_liskov_substitution.md) · [05 I](01_JAVA/05_SOLID/05_I_interface_segregation.md) · [06 D](01_JAVA/05_SOLID/06_D_dependency_inversion.md)

- **[06_DESIGN_PATTERNS](01_JAVA/06_DESIGN_PATTERNS)** — GoF patterns (LLD ki bhasha) — [00 ek nazar](01_JAVA/06_DESIGN_PATTERNS/00_ek_nazar.md) · [01 builder](01_JAVA/06_DESIGN_PATTERNS/01_builder.md) · [02 singleton](01_JAVA/06_DESIGN_PATTERNS/02_singleton.md) · [03 factory](01_JAVA/06_DESIGN_PATTERNS/03_factory.md) · [04 observer](01_JAVA/06_DESIGN_PATTERNS/04_observer.md) · [05 adapter](01_JAVA/06_DESIGN_PATTERNS/05_adapter.md) · [06 strategy](01_JAVA/06_DESIGN_PATTERNS/06_strategy.md)
  - **[practice](01_JAVA/06_DESIGN_PATTERNS/practice)** — chala ke dekhne wala code: [DP1 Singleton](01_JAVA/06_DESIGN_PATTERNS/practice/DP1_Singleton.java) (DCL · Holder · Enum — 100 thread pe 1 object, enum reflection se nahi tootta) · [DP2 Factory](01_JAVA/06_DESIGN_PATTERNS/practice/DP2_Factory.java) (switch wala · Map registry — naya type bina factory chhede) · [DP3 Observer](01_JAVA/06_DESIGN_PATTERNS/practice/DP3_Observer.java) (naya listener bina publisher chhede · ek toota to baaki chale · ArrayList pe CME, CopyOnWrite pe theek) · [DP4 Adapter](01_JAVA/06_DESIGN_PATTERNS/practice/DP4_Adapter.java) (purana logger / vendor API apne shape me · Arrays.asList trap) · [DP5 Strategy](01_JAVA/06_DESIGN_PATTERNS/practice/DP5_Strategy.java) (if-else ki jagah class · runtime swap · lambda · Factory+Strategy · Comparator)


- **[07_STREAM_API_WRITE](01_JAVA/07_STREAM_API_WRITE)** — streams write-to-learn (Q1-Q17 + REDO).

- **[08_TESTING](01_JAVA/08_TESTING)** — [unit testing (JUnit + Mockito)](01_JAVA/08_TESTING/01_unit_testing_mockito.md) — mock/when/assert/verify + tautology-vs-logic + usercrud anchor.

- **[09_SYSTEM_WRITE](01_JAVA/09_SYSTEM_WRITE)** — CodeSignal / Airbnb jaisa round: class ke method likho, tests pass karo — [L1 Wallet](01_JAVA/09_SYSTEM_WRITE/L1_Wallet.java) (Airbnb OA wala sawaal: create · deposit · transfer · getBalance, 21 test) · [Autodesk Banking](01_JAVA/09_SYSTEM_WRITE/Autodesk_Banking.java) (asli OA sawaal, 18 test; upar 4 galti: ulta check · `==` se naam · target `put` chhoota · timestamp ko id samjha + bikhre output me debug ki tarkeeb) · [Autodesk Working Hours](01_JAVA/09_SYSTEM_WRITE/Autodesk_WorkingHours.java) (26-Nov retake ka sawaal, Level 1: addWorker · register · get; upar galti: compile error, Java me map null) · [Working Hours L2](01_JAVA/09_SYSTEM_WRITE/Autodesk_WorkingHours_L2.java) (Claude ka banaya: topNWorkers PQ se, 14 test) · syntax sheet = [19 OA syntax (C++ + Java)](08_DSA/00_PATTERN_SHEET/19_JAVA_SYNTAX_OA.md)

- **[10_DSA_IN_JAVA](01_JAVA/10_DSA_IN_JAVA)** — DSA ke kiye hue sawaal Java me (OA ke liye haath chalana): [JumpGameII](01_JAVA/10_DSA_IN_JAVA/JumpGameII.java).

- **[00_NOTES_BOOK](01_JAVA/00_NOTES_BOOK)** — poore Java notes ek kitaab me ([PDF](01_JAVA/00_NOTES_BOOK/Arpan_Java_Notes_V90.pdf) · [DOCX](01_JAVA/00_NOTES_BOOK/Arpan_Java_Notes_V90.docx)).

---

## [02_SPRING](02_SPRING)
**Kya:** Spring Boot internals + persistence + messaging + deployment. &nbsp; **Kyu:** backend role ka dil; proxy / @Transactional / Hibernate-N+1 / Kafka = deep-grill ke pasandeeda sawaal.

- **[01_basics](02_SPRING/01_basics)** — Spring ka andar-ka-jaadu (IoC/proxy) — [spring-kya-hai](02_SPRING/01_basics/01_spring_kya_hai.md) · [beans/IoC](02_SPRING/01_basics/02_beans_ioc_container.md) · [annotations/DI](02_SPRING/01_basics/03_annotations_di_types.md) (+ Lombok `@RequiredArgsConstructor` = constructor injection, PR ka jaal) · [proxy JDK-vs-CGLIB](02_SPRING/01_basics/04_proxy_jdk_cglib.md) · [auto-configuration](02_SPRING/01_basics/05_autoconfiguration.md)
  <br>&nbsp;&nbsp;↳ *live chal-ke-dekha:* proxy/singleton/prototype/BPP — demo `usercrud` project me (neeche [usercrud sandbox map](#usercrud--live-demo-sandbox))
  <br>&nbsp;&nbsp;↳ *concept-demo:* [ReflectionAnnotationDemo](02_SPRING/01_basics/practical/ReflectionAnnotationDemo.java) — "Spring annotation ko reflection se kaise padhta" (plain Java, koi Spring-dependency nahi; sirf concept dikhata)

- **[02_transactional](02_SPRING/02_transactional/01_transactional_complete.md)** — @Transactional complete (proxy pe tika, rollback/propagation/isolation).

- **[03_jwt_security](02_SPRING/03_jwt_security/01_jwt_complete.md)** — JWT + Spring Security filter-chain complete + **Filter vs Interceptor** (kaun kahan chalta, kab kya).

- **[04_profiles](02_SPRING/04_profiles)** — env-wise config — [basics](02_SPRING/04_profiles/01_basics.md) · [compose](02_SPRING/04_profiles/02_compose_integration.md) · [reference](02_SPRING/04_profiles/03_reference.md)

- **[05_HIBERNATE](02_SPRING/05_HIBERNATE)** — ORM ki asli samajh (N+1/lazy = interview gold) — [jpa-vs-hibernate](02_SPRING/05_HIBERNATE/01_jpa_vs_hibernate.md) · [N+1](02_SPRING/05_HIBERNATE/02_n_plus_1_problem.md) · [lazy-vs-eager](02_SPRING/05_HIBERNATE/03_lazy_vs_eager.md) · [dirty-checking](02_SPRING/05_HIBERNATE/04_dirty_checking.md) · [1st-level-cache](02_SPRING/05_HIBERNATE/05_first_level_cache.md) · [cascade](02_SPRING/05_HIBERNATE/06_cascade_types.md) · [relationships](02_SPRING/05_HIBERNATE/07_relationship_mappings.md) · [optimistic-lock](02_SPRING/05_HIBERNATE/08_optimistic_locking.md)

- **[06_DOCKER](02_SPRING/06_DOCKER)** — containerize + compose — [foundation](02_SPRING/06_DOCKER/01_foundation.md) · [spring+mysql](02_SPRING/06_DOCKER/02_spring_mysql_host.md) · [volumes](02_SPRING/06_DOCKER/03_volumes.md) · [transition](02_SPRING/06_DOCKER/04_transition.md) · [networks](02_SPRING/06_DOCKER/05_networks.md) · [compose](02_SPRING/06_DOCKER/06_docker_compose.md) · [reference](02_SPRING/06_DOCKER/07_reference.md) · [revision (visual)](02_SPRING/06_DOCKER/08_revision_visual.md) · [multistage](02_SPRING/06_DOCKER/09_multistage_builds.md) · [arg-vs-env](02_SPRING/06_DOCKER/10_arg_vs_env.md)

- **[07_K8S](02_SPRING/07_K8S)** — orchestration basics — [why/arch](02_SPRING/07_K8S/01_why_k8s_and_architecture.md) · [pod](02_SPRING/07_K8S/02_pod.md) · [deployment](02_SPRING/07_K8S/03_deployment.md) · [service](02_SPRING/07_K8S/04_service.md) · [ingress](02_SPRING/07_K8S/05_ingress.md) · [configmap/secret](02_SPRING/07_K8S/06_configmap_secret.md) · [practical: usercrud ka asli deployment](02_SPRING/07_K8S/PRACTICAL/01_practical_journey.md)

- **[08_VISUAL](02_SPRING/08_VISUAL)** — basics · rest-flow · transactional · jwt · profiles — ek-nazar revise.

- **[09_QUERYDSL](02_SPRING/09_QUERYDSL/01_querydsl.md)** — type-safe dynamic queries (Q-classes).
- **[10_SPRING_DATA_JPA](02_SPRING/10_SPRING_DATA_JPA/01_custom_queries_dto.md)** — custom @Query · DTO projection.
- **[11_GRAPHQL](02_SPRING/11_GRAPHQL/01_graphql.md)** — schema · @QueryMapping · client-picks-fields.
- **[12_ASYNC_SCHEDULING](02_SPRING/12_ASYNC_SCHEDULING/01_async_scheduled.md)** — @Async (chhotu ko kaam do, ruko mat) · @Scheduled (ghadi bulaye) · scheduler ka ek hi thread · 3 server = 3 report (ShedLock) · @Async memory me, kaam khona nahi to Kafka.
- **[13_CACHE](02_SPRING/13_CACHE/01_cache.md)** — @Cacheable · @CacheEvict.
- **[14_SPRING_KAFKA](02_SPRING/14_SPRING_KAFKA/01_spring_kafka.md)** — Spring Kafka: KafkaTemplate · @KafkaListener · DLT · concurrency · sticky partitioner trap (asli murmur2 se chala ke) · commit kaam ke baad = at-least-once · processedIds memory me = prod trap · usercrud. Andar ki samajh (partition, commit, outbox, disk pe register), stadium ki kahani me = [kafka_concepts](04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/kafka_concepts.md)

---

## [07_PROJECTS](07_PROJECTS) — hands-on Spring Boot
**Kya:** 6 chalne wale projects (5 Spring Boot + 1 plain Java). &nbsp; **Kyu:** resume-backing + "tumne kya banaya" ka live proof; **usercrud = saara Spring concept ek jagah hands-on**.

- [usercrud](07_PROJECTS/usercrud) — **main sandbox** (sab concept live) · [mini_payment_ms](07_PROJECTS/mini_payment_ms) ([learnings](07_PROJECTS/mini_payment_ms/LEARNINGS.md)) · [todoapp](07_PROJECTS/todoapp) · [Microservices-CRUD](07_PROJECTS/Microservices-CRUD) · [InsuranceManagementSystem](07_PROJECTS/InsuranceManagementSystem) · [SimpleBankSystem](07_PROJECTS/SimpleBankSystem) (plain Java: factory + observer + enum singleton)

> ★ **INFRA bhi isi compose me** ([docker-compose.yml](07_PROJECTS/usercrud/docker-compose.yml)) — MySQL · Kafka · **redis-master + redis-replica + 3 sentinel**.
> Un pe kiye gaye live demo ke notes HLD foundations me hain (niche 04_HLD dekh), project me nahi — kyunki wo **concept** ka saboot hain, app ka feature nahi.

#### usercrud — live demo sandbox
> Yahi wo "connection" hai. Notes (Spring/Java folder me) = **theory (kya + kyu)**. Neeche ki demo-files (`07_PROJECTS/usercrud` me = inka asli ghar) = **wahi cheez CHAL-KE**. Note isi demo ko link karta.

| Concept | Live demo (usercrud me) | Theory note (kya+kyu) |
|---------|-------------------------|-----------------------|
| Proxy · singleton · prototype · BeanPostProcessor | [SpringInternalsDemo](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/demo/SpringInternalsDemo.java) `/internals` | [proxy JDK-vs-CGLIB](02_SPRING/01_basics/04_proxy_jdk_cglib.md) |
| Lazy vs Eager · LazyInitException + 2 fix | [LazyDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/LazyDemoController.java) | [lazy-vs-eager](02_SPRING/05_HIBERNATE/03_lazy_vs_eager.md) |
| N+1 problem (live) | [N1Controller](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/N1Controller.java) · [N1Seeder](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/N1Seeder.java) | [N+1](02_SPRING/05_HIBERNATE/02_n_plus_1_problem.md) |
| Optimistic locking (@Version conflict) | [OptLockController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/OptLockController.java) | [optimistic-lock](02_SPRING/05_HIBERNATE/08_optimistic_locking.md) |
| QueryDSL dynamic query | [UserSearchController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/UserSearchController.java) · [QueryDslConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/config/QueryDslConfig.java) | [querydsl](02_SPRING/09_QUERYDSL/01_querydsl.md) |
| GraphQL (client picks fields) | [UserGraphQLController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/UserGraphQLController.java) | [graphql](02_SPRING/11_GRAPHQL/01_graphql.md) |
| @Async · @Scheduled | [AsyncDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/AsyncDemoController.java) · [DemoJobs](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/DemoJobs.java) | [async-scheduled](02_SPRING/12_ASYNC_SCHEDULING/01_async_scheduled.md) |
| @Cacheable · @CacheEvict | [CacheDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/CacheDemoController.java) · [CacheDemoService](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/service/CacheDemoService.java) | [cache](02_SPRING/13_CACHE/01_cache.md) |
| Kafka produce/consume · DLQ · idempotency | [KafkaProducerController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/KafkaProducerController.java) · [KafkaConsumer](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/KafkaConsumer.java) · [KafkaConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/config/KafkaConfig.java) · [IdempotencyController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/IdempotencyController.java) | [spring-kafka](02_SPRING/14_SPRING_KAFKA/01_spring_kafka.md) |
| JWT · Spring Security filter-chain | [AuthController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/AuthController.java) · [SecurityConfig](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/security/SecurityConfig.java) | [jwt-complete](02_SPRING/03_jwt_security/01_jwt_complete.md) |
| volatile visibility (live) | [VolatileDemoController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/VolatileDemoController.java) | [volatile](01_JAVA/04_MULTITHREADING/05_volatile.md) |
| Rate limiter | [RateLimitController](07_PROJECTS/usercrud/src/main/java/com/arpan/usercrud/controller/RateLimitController.java) | [rate-limiter (HLD)](04_HLD/SYSTEM_DESIGNS/02_rate_limiter/02_rate_limiter.md) |

---

## [03_LLD](03_LLD) — code me 11 design
**Kya:** classic OOP designs, poore working code me. &nbsp; **Kyu:** LLD round — class-nikaalna + patterns lagana **bolke** dikhana.

- [01 parking-lot](03_LLD/01_parking_lot) · [02 bookmyshow](03_LLD/02_bookmyshow) · [03 tictactoe](03_LLD/03_tictactoe) · [04 snake-ladder](03_LLD/04_snake_ladder) · [05 elevator](03_LLD/05_elevator) · [06 atm](03_LLD/06_atm_machine) · [07 bank-account](03_LLD/07_bank_account) · [08 shopping-cart](03_LLD/08_shopping_cart) · [09 library](03_LLD/09_library) · [10 vending-machine](03_LLD/10_vending_machine) · [11 hotel-booking](03_LLD/11_hotel_booking)

---

## [09_DATABASE](09_DATABASE)
**Kya:** DB internals hands-on (index/txn/lock). &nbsp; **Kyu:** backend + HLD ka data-layer — "query slow kyun / deadlock kaise" real Qs.

[01 indexing](09_DATABASE/01_indexing_practical.md) · [02 transaction-internals](09_DATABASE/02_transaction_internals.md) · [03 zero-downtime-add-column](09_DATABASE/03_zero_downtime_add_column.md) · [04 joins](09_DATABASE/04_joins.md) · [05 normalization](09_DATABASE/05_normalization.md) · [06 ACID](09_DATABASE/06_acid.md) · [07 isolation-levels](09_DATABASE/07_isolation_levels.md) · [08 deadlock](09_DATABASE/08_deadlock.md) · [09 window-functions](09_DATABASE/09_window_functions.md)

---

## [06_COMPARES](06_COMPARES) — 14 "X vs Y"
**Kya:** side-by-side tulna, ek-ek file. &nbsp; **Kyu:** rapid-fire — interviewer "farak batao" pooche to turant chahiye.

[01 sql-vs-nosql](06_COMPARES/01_sql_vs_nosql.md) · [02 tcp-vs-udp](06_COMPARES/02_tcp_vs_udp.md) · [03 http-vs-https](06_COMPARES/03_http_vs_https.md) · [04 monolith-vs-microservices](06_COMPARES/04_monolith_vs_microservices.md) · [05 stateful-vs-stateless](06_COMPARES/05_stateful_vs_stateless.md) · [06 sync-vs-async](06_COMPARES/06_sync_vs_async.md) · [07 authn-vs-authz](06_COMPARES/07_authentication_vs_authorization.md) · [08 process-vs-thread](06_COMPARES/08_process_vs_thread.md) · [09 concurrency-vs-parallelism](06_COMPARES/09_concurrency_vs_parallelism.md) · [10 rest-vs-graphql](06_COMPARES/10_rest_vs_graphql.md) · [11 http-versions](06_COMPARES/11_http_versions.md) · [12 ws-vs-sse-vs-polling](06_COMPARES/12_websockets_vs_sse_vs_long_polling.md) · [13 jwt-vs-oauth](06_COMPARES/13_jwt_vs_oauth.md) · [14 kafka-vs-rabbitmq](06_COMPARES/14_kafka_vs_rabbitmq.md)

---

## [10_BEHAVIORAL](10_BEHAVIORAL) — STAR
**Kya:** JP-fit STAR kahaniyaan (12 STAR + JP company + why JP, sab ek-ek baar bolke). &nbsp; **Kyu:** pura behavioral round; "tell me about a time" — har SUNDAY ek kahani dobara.

[01 JP-company](10_BEHAVIORAL/01_JP_COMPANY.md) · [02 why-JP](10_BEHAVIORAL/02_WHY_JP.md) · [03 STAR: HikariCP](10_BEHAVIORAL/03_STAR_HikariCP.md) · [04 STAR: WAF-IP](10_BEHAVIORAL/04_STAR_WAF_IP.md) · [05 STAR: payment](10_BEHAVIORAL/05_STAR_Doximity_Payment.md) · [06 STAR: mentoring](10_BEHAVIORAL/06_STAR_Mentoring.md) · [07 STAR: failure-JDK](10_BEHAVIORAL/07_STAR_Failure_JDK.md) · [08 STAR: SQLi-WAF](10_BEHAVIORAL/08_STAR_SQLi_WAF.md) · [09 STAR: SMS opt-out](10_BEHAVIORAL/09_STAR_SMS_OptOut.md) · [10 STAR: email dedup](10_BEHAVIORAL/10_STAR_Email_Dedup.md) · [11 STAR: MongoDB sync](10_BEHAVIORAL/11_STAR_MongoDB_Sync.md) · [12 STAR: Fargate subnets](10_BEHAVIORAL/12_STAR_Fargate_Subnets.md) · [13 STAR: $0 pricing](10_BEHAVIORAL/13_STAR_Zero_Pricing.md) · [14 STAR: Lambda throttle](10_BEHAVIORAL/14_STAR_Lambda_Throttle.md)

---

## [12_CODE_REVIEW](12_CODE_REVIEW)
**Kya:** PR-review round ka framework. &nbsp; **Kyu:** JP Superday me ~10 min ka asli PR — bug + style.

[PR review](12_CODE_REVIEW/PR_REVIEW.md) — sabse upar **0. DRILL KA HISAAB** (har drill ek line: kitne pakde, kya chhoota + "agla PR inhi pe") · 1. CHHOOT RAHE · 2. PAKDE JAA RAHE · 3. CHECKLIST (12 jagah), phir code ki har JAGAH ka section (class fields -> method params -> DB -> if -> write -> HTTP -> loop -> catch -> log -> return): code ki SHAKAL -> NAAM -> ASAR -> SAHI. End me **FAISLA** line, 3 blocker naam ke saath.

---

## [11_GIT](11_GIT)
**Kya:** git ke woh corner jo interview/PR me aate. &nbsp; **Kyu:** code-review + daily workflow Qs.

[01 line-endings CRLF-vs-LF](11_GIT/01_line_endings_CRLF_vs_LF.md) · [02 stacked-PRs](11_GIT/02_stacked_PRs.md) · [03 merge-vs-rebase](11_GIT/03_merge_vs_rebase.md) · [04 index.lock](11_GIT/04_index_lock.md)

---

## [13_TOOLS](13_TOOLS)
**Kya:** roz ke tool ki tips. &nbsp; **Kyu:** library / Spring ka asli code khol ke dekhna (interface -> implementation), live coding me tez chalna.

[IntelliJ tips](13_TOOLS/INTELLIJ_TIPS.md) — Ctrl+Alt+B (interface ka asli code) · Ctrl+N (koi bhi class) · Alt+F7 (kahan use hua) · "Cannot find declaration" ka ilaaj · Maven project apne folder se kholo

---

## [05_INFRA_DEEP](05_INFRA_DEEP)
**Kya:** network/infra deep-dives + devops commands + chal-ke-dekhe demos. &nbsp; **Kyu:** HLD me "deploy/scale/monitor kaise" ki depth aur STAR ke liye asli material.

- CDN · DNS · WAF · monitoring · LB ke notes = [04_HLD/FOUNDATIONS](04_HLD/FOUNDATIONS). Yahan: [load-test demo](05_INFRA_DEEP/LOADTEST_SCALE_DEMO/NOTES.md)
- **[DEVOPS](05_INFRA_DEEP/DEVOPS)** — cheat-commands — [AWS](05_INFRA_DEEP/DEVOPS/AWS) · [DOCKER](05_INFRA_DEEP/DEVOPS/DOCKER) · [K8S](05_INFRA_DEEP/DEVOPS/K8S) (helm + setup-journey)
- **Hands-on demos:** [LB_DEMO](05_INFRA_DEEP/LB_DEMO) (nginx-lb.conf) · [MONITORING_DEMO](05_INFRA_DEEP/MONITORING_DEMO) (prometheus.yml) · [LOADTEST_SCALE_DEMO](05_INFRA_DEEP/LOADTEST_SCALE_DEMO)

---

> Har link actual repo file/folder pe jaata — click karo, seedha khul jaayega.

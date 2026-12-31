# HLD NAAM KI LIST

> Arpan bhai, kahani tujhe aati hai. Ye page sirf NAAM ke liye hai: scene dekh ke muh se seedha naam nikle.
> Har naam: **Sawaal** (jo poochha tha) -> **Tera jawab** (tere shabd) -> **Iska naam**. Pehle sawaal padh, khud bol, phir neeche milao.
> Har naam ke saath tere hi notes ki line, aur link pe ek click me wahi line khulti hai.
> Roz HLD slot me 2-3 naam ki practice, jo naam aaye wo yahan judta jaata hai.

<br>

### CACHE (Redis / app ke andar local cache)

- **Sawaal (15-Dec):** ek app ka "today's offers" page ek second me lakhon log kholte hain. Har baar wahi data DB se padhna pad raha hai, aur DB haanf raha hai. Data din me ek-do baar hi badalta hai. Beech me kya lagayega?
- **Tera jawab:** parchi laga dunga. Baar-baar office (DB) nahi jaunga, ek parchi pe likh ke rakh lunga aur sabko wahi data deta rahunga.
- **Iska naam:** CACHE (Redis, ya app ke andar local cache).
- **Notes ki kahani:** parchi. Ek baar DB (bada register) se padho, phir sabko parchi se do.
- **Tere notes:**
  - [URL kadam 3: "chhota register pehle (cache, Redis)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L24)

<br>

### CIRCUIT BREAKER (OPEN / HALF-OPEN / CLOSED)

- **Sawaal (15-Dec):** teri payment service bahar ke bank ka API call karti hai. Bank down hai, to har call 30 second latak ke fail ho rahi hai. Saare thread usi intezaar me phase hain, aur baaki kaam (order dekhna, profile) bhi atak gaye. Kya karega, aur us tareeke ka naam kya hai?
- **Tera jawab:** uske intezaar me nahi baithunga, baar-baar call nahi karunga. 5-6 baar fail (threshold) hua to us pe call band, baaki service apna kaam karti rahe. Thodi der baad dekho, kaam kar raha hai to wapas chalu. (Naam bhoola, "backoff / jitter" bola tha.)
- **Iska naam:** CIRCUIT BREAKER. Call band = OPEN, "tu theek hai?" wali ek-do call = HALF-OPEN, wapas normal = CLOSED.
- **Backoff / jitter se farak:** backoff + jitter = retry ke beech kitna ruko (1s, 2s, 4s + thoda random). Circuit breaker = call hi band.
- **Naam ulta lagta (20-Dec, motu bhai: "call band ka naam OPEN, normal ka CLOSED, waah kya naamkaran"):** ghar ke bijli ke circuit jaisa socho. Circuit KHULA (OPEN) = taar toota, current nahi jaata = call band. Circuit BAND (CLOSED) = taar juda, current jaata = sab normal. Darwaza nahi, taar.
- **Notes ki kahani:** 3-4 baar fail -> us pe call band (OPEN). Beech-beech me "tu theek hai?" (HALF-OPEN). Chal gaya to wapas normal (CLOSED).
- **Tere notes:**
  - [Notification: "2-3 baar fail to traffic backup se", "tu theek hai?"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L227)
  - [Payment: "PSP 3-4 baar chup to dead mark"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L260)
  - [News: "har site ka circuit breaker"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md?plain=1#L145)
  - [Kafka: "sab DLQ me nahi, pehle dekhunga waqai band"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md?plain=1#L408)
  - [BMS: "doosra PSP"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/09_bookmyshow/BMS_HAND_NOTES.md?plain=1#L324)

<br>

### FAIL-OPEN / FAIL-CLOSED

- **Sawaal (15-Dec):** tera rate limiter har request pe Redis me count check karta hai. Ek din Redis gir gaya, count padh hi nahi sakte. Ab aane wali request ko jaane dega ya rokega? Dono faislon ke naam kya hain, aur kab kaunsa?
- **Tera jawab:** payment aur OTP pe band karna padega (OTP pe chor dhadadhad bhejega), baaki (signup, feed) ko jaane do.
- **Iska naam:** FAIL-OPEN = request jaane do (feed, signup). FAIL-CLOSED = request roko (OTP, payment, scan se pehle download).
- **Matlab (ek line):** jaanch karne wala hissa (Redis / scanner) hi gir jaaye to faisla: darwaza khula rakho (OPEN) ya band (CLOSED). Nuksaan chhota to OPEN, paisa / chori ka darr to CLOSED.
- **Interview me ek line:** "Redis down ho to non-critical paths fail-open rakhunga, OTP aur payment fail-closed."
- **Notes ki kahani:** club ka bodyguard: VIP ko mat roko, aira-gaira ko roko. Redis gira to har gateway apni kachchi ginti se had lagaye (had / N).
- **Tere notes:**
  - [Rate limiter: "bouncer ki diary (Redis) giri, dono khule, bouncer 5-5"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md?plain=1#L235)
  - [URL: "copy bhi giri to fail open, sab DB se"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L175)
  - [File upload: "CLEAN tak download nahi" = fail-closed](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/FILE_UPLOAD_HAND_NOTES.md?plain=1#L345)

<br>

### IDEMPOTENCY KEY

- **Sawaal (15-Dec):** user ne "Pay Rs 500" dabaya. Request server tak gayi, paisa kat bhi gaya, par jawab aate waqt user ka net chala gaya. App ko jawab nahi mila, to app ne wahi request dobara bhej di. Rs 500 do baar na kate: server ko kaise pata chalega ki ye wahi purani request hai? Naam kya?
- **Tera jawab:** pehli baar payment ke saath ek ID rakh lenge ("arpan123"). Net gaya, retry hua, ya user ne dhadadhad do baar dabaya, wahi ID dobara aayi = ye pehle process ho chuka, dobara nahi karna.
- **Iska naam:** IDEMPOTENCY KEY.
- **Matlab (ek line):** ek hi kaam kitni bhi baar aaye (retry, double click, Kafka se dobara), asar sirf EK baar. Client har request ke saath ek pakki ID bhejta, server pehle ID dekhta: mili to purana result lautao, nahi mili to kaam karo + ID likh lo.
- **Interview me ek line:** "Har payment request pe client ek idempotency key bhejega; server pehle key dekhega, mili to purana result lautayega, dobara charge nahi." Kafka me yahi = idempotent consumer.
- **Tere notes:**
  - [Payment: "Pay do baar dabaya, phone ki key, server reject"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L203)
  - [Stock: "chaabi ka taala, wahi chaabi dobara = nikal"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/STOCK_HAND_NOTES.md?plain=1#L143)
  - [Uber: "ID jodna bas, sab me ID jodna"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/15_uber/UBER_HAND_NOTES.md?plain=1#L253)
  - [Kafka: "pakki id, dobara aaye to phenko" (idempotent consumer)](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md?plain=1#L324)

<br>

### LOAD SHEDDING

- **Sawaal (15-Dec):** big sale ka din, server poora bhar gaya. Request aa rahi: login, payment / order, "aapke liye recommended", analytics click. Naya server 5-10 min me aayega. Tab tak sab dheema na pade, kya karega?
- **Tera jawab:** login, payment, order ko jaane do; recommended list aur analytics click ko abhi roko.
- **Iska naam:** LOAD SHEDDING.
- **Rate limiter se farak:** rate limiter = ek-ek user ki had (ek bande ki minute me 5). Load shedding = server bhara, hum tay karte kaunsa kaam abhi phenko. (Tune pehle "rate limiter" bola tha, isliye ye line.)
- **LOGICAL SHARDS se mat milana (naam milta-julta):** SHEDDING = PHENKNA, yahan REQUEST jaati hai (sale ka din, analytics roko). SHARDS = TUKDE, wahan DATA bantta hai (shaadi ka hall, neeche list me).
- **Tere notes:**
  - [Rate limiter: "server hi bhar gaya, kam zaroori pehle hatao"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md?plain=1#L324)

<br>

### CONCURRENT LIMITER (ek waqt pe kitni chal rahi, ghadi nahi)

- **Sawaal (19-Dec):** "order history PDF" 10 second leti, tab tak server ka ek thread pakde. Had hai 1 second me 5, Ravi har second theek 5 bhejta. 10 second baad server pe 50 PDF chal rahi, saari Ravi ki, baaki ka login atka. Gate ka bouncer chup, had todi hi nahi. Kya karoge, naam?
- **Tera jawab:** bank ka guard. 5-5 bhejta rahun aur andar bheed lag gayi to fayda kya? Andar 10 ho gaye to sab ruko; 2-3 nikle to agle 2-3 andar, 3-4 nikle to agle 3-4. Jitne nikle, utne andar.
- **Iska naam:** CONCURRENT LIMITER. Bank ka guard ghadi nahi dekhta, ginti dekhta ki abhi andar kitne. Request khatam hui tabhi agli andar.
- **Rate limiter se farak:** gate ka bouncer (rate limiter) ghadi dekhta (kitni AAYI), concurrent limiter ginti (kitni abhi CHAL rahi). Lambi request (PDF, report) pe doosra zaroori; dono saath lagte.
- **Notes ki kahani:** "bank ka guard: andar 10 bhare to ruko, jitne nikle utne andar".
- **Tere notes:**
  - [Rate limiter: "Main bank ka guard hoon ... jitne nikle, utne andar"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md?plain=1#L399)

<br>

### DLQ (DEAD LETTER QUEUE)

- **Sawaal (16-Dec):** Kafka se order ke message aa rahe, worker ek-ek utha ke SMS bhejta. Ek message ka phone number kharab, 3 retry, teeno fail, peeche hazaaron achhe message ruke. Us ek ke saath kya, taaki line chale aur wo kho bhi na jaaye?
- **Tera jawab:** seedha naam, "dead letter".
- **Iska naam:** DLQ (Dead Letter Queue).
- **Notes ki kahani:** stadium. "Koi line rok ke khada hai, baar-baar fail ho raha: bouncer use nikaale, DLQ me daal ke investigate karo." Line chalti rahi, message khoya bhi nahi.
- **Kab nahi:** SMS company hi band ho to sab DLQ me nahi. Wahan CIRCUIT BREAKER + backup company. DLQ tab, jab backup bhi fail bole = number hi galat.
- **Interview me ek line:** "After a few retries, I move the bad message to a dead letter queue, so one bad message doesn't block the rest. We check it later."
- **OUTBOX se farak:** outbox = khabar BHEJNE SE PEHLE na khoye. DLQ = khabar PAHUNCHNE KE BAAD line na roke.
- **Tere notes:**
  - [Kafka: "bouncer use nikaale, DLQ me daal ke investigate karo"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md?plain=1#L387)
  - [Notification: "galat number = DLQ"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L52)

<br>

### OUTBOX

- **Sawaal (16-Dec):** order DB me save hua, Kafka pe event jaane se theek pehle server gira. Order DB me pada, kisi ko khabar nahi. Aisa kya ki DB me likha to event bhi pakka jaaye?
- **Tera jawab:** DB me hi status rakh lo, `sent = false`. Kafka pe chala gaya to `sent = true`. Jab tak false hai, pata hai abhi nahi gaya. Dobara gaya to consumer idempotent hai, ek hi baar chalega.
- **Iska naam:** OUTBOX pattern.
- **Notes ki kahani:** vasiyat. "Pehle kahin likh de ki main ye khabar daalunga, order ke saath hi. Jaise baap marne se pehle vasiyat likh ke jaata hai. Baad me koi utha ke Kafka me daal dega."
- **Kaise chalta:** order + outbox row (`sent = false`) EK hi DB transaction me. Chhotu (relay) false wali row uthata -> Kafka -> `sent = true`. Server gira to bhi row DB me hai, chhotu wapas aake bhej dega.
- **Interview me ek line:** "I save the order and the event in the same database transaction. A relay then sends the event to Kafka, so a crash can't lose it."
- **Tere notes:**
  - [Notification: "vasiyat: order ke saath hi likh de"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L130)

<br>

### CONSISTENT HASHING

- **Sawaal (16-Dec):** cache me 4 Redis, key ka server `hash(key) % 4`. 5va joda, `% 5` hua, lagbhag har key ka server badla, saari bheed DB pe. Naya server jude to sirf thodi keys hilein, kaise?
- **Tera jawab:** gol dabbe me khada kar do. Insaanon ki gol zanjeer, naya aadmi beech me aaye to sirf aas-paas ke do hilte, poori zanjeer nahi.
- **Iska naam:** CONSISTENT HASHING.
- **Tere notes:**
  - [URL: "10vi almari, mod se sab badle, gol chakkar"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L260)

<br>

### LOGICAL SHARDS (hisse pehle se kate, almari baad me)

- **Sawaal (19-Dec):** data `user_id % almari` se baanta (almari = DB machine). Almari badhai to mod se lagbhag har user ka ghar badal gaya, crore rows khiskaani padi. Ring nahi lagana, mod hi rakhna. Shuru me kya karte, naam?
- **Tera jawab:** shaadi me 800 soche, aaye 200; poora hall pehle din se liya to khaali hall ka kiraya. To aisa hall jiske hisse pehle se kate hain, paisa utna jitna use kiya. Log aaye to agla hissa khol do.
- **Iska naam:** LOGICAL SHARDS. Pehle din hi bahut saare chhote hisse, user ka hissa = hash % hisse (ye ginti kabhi nahi badalti, to user ka hissa kabhi nahi badalta). Shuru me ek almari pe kai hisse; nayi almari aayi to kuch POORE hisse utha ke wahan, bas "hissa kis almari pe" ki chhoti list badli.
- **Consistent hashing se farak:** dono ka kaam ek (almari badhe to sab na hile). Ring wala tareeka = DB khud ring chalaye (Cassandra). Pehle se kate hisse = jab DB ring nahi chalata (Postgres / MySQL), aur mod ka seedha hisaab chahiye.
- **LOAD SHEDDING se mat milana (naam milta-julta):** SHARDS = TUKDE, DATA bantta hai (shaadi ka hall). SHEDDING = PHENKNA, REQUEST jaati hai (sale ka din, upar list me).
- **Notes ki kahani:** "shaadi ka hall: hisse pehle se kate, jitna use utna paisa".
- **Tere notes:**
  - [URL: "Shaadi me 800 soche the, aaye 200 ... hall jiske hisse pehle se kate hain"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L268)

<br>

### QUORUM

- **Sawaal (16-Dec):** data 3 server pe copy. Photo badli, "ho gaya" ek server ke confirm pe. Turant padhna doosre server se, purani photo dikhi. Har baar teeno ka intezaar kiye bina nayi photo kaise?
- **Tera jawab:** `W + R > N`, naam quorum.
- **Iska naam:** QUORUM (`W + R > N`, jaise 3 me 2 pe likho, 2 se padho).
- **Tere notes:**
  - [URL: "do me likho, do se padho"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L41)
  - [Twitter: "mast DP gaayab, do pe likho do se padho"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md?plain=1#L79)

<br>

### EXPONENTIAL BACKOFF + JITTER

- **Sawaal (16-Dec):** bahar ka payment provider 30 sec gira. 10,000 request fail, sab har 1 sec pe ek saath retry. Provider uthte hi 10,000 ek saath girti, wo phir gir jaata. Retry ka kya tareeka?
- **Tera jawab:** dheere-dheere, jaise sote bande ko uthate: pehle halka dhakka, phir ruk ke, phir zor se (1, 2, 4 sec). Aur sab ek saath hamla na karein: backoff karoge to jitter saath hi, thoda random to daalna padega, warna dikkat.
- **Iska naam:** EXPONENTIAL BACKOFF (gap badhte jaana) + JITTER (sab ek saath na toot padein).
- **Do alag tukde:** backoff = EK request ka intezaar badhta (1, 2, 4). Jitter = har request ke intezaar me thoda RANDOM aage-peeche, taaki 10,000 alag-alag pal pe pahunchein. Saath lagte hain, isliye naam saath bolte.
- **Tere notes:**
  - [Notification: "1, 2, 5 sec, aur thoda aage-peeche (6, 5)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L253)

---

### PRESIGNED URL

- **Sawaal (17-Dec):** users phone se 2 GB video upload kar rahe. Har video pehle app server pe aati, phir S3. Server ki bandwidth aur memory khatam. Video server ko touch kiye bina seedha S3 me jaaye, par S3 sabke liye khula bhi na ho. Kya karega, naam kya?
- **Tera jawab:** bank ka LOCKER. Pura bank tera nahi, sirf tera locker. Pehle manager (hamara server) ke paas jaao, wo ek TOKEN deta hai; token se sirf apna locker khulta, sabke nahi. Client server se bole "video upload karni", server S3 ka token / link de aur DB me likh le; client seedha S3 me daale; S3 upload ke baad event bheje, hum DB se milayein.
- **Iska naam:** PRESIGNED URL (S3 ka thodi der ke liye, ek hi file ka signed link).
- **Notes ki kahani:** "kahin aur bhej, apne server pe na la".
- **Tere notes:**
  - [Twitter: "50,000 log 1 GB video -> apne server pe na lao, seedha S3 (presigned URL)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md?plain=1#L62)

---

### FAN-OUT ON WRITE

- **Sawaal (17-Dec):** Rahul post karta, 300 followers. Har follower feed khole to server unke 500 following ke latest post DB se uthata, jodta, sort karta. Feed dheemi. Rahul ke post karte hi aisa kya ki feed kholte waqt jodna hi na pade?
- **Tera jawab:** LIBRARY. 10 log roz aate, har baar khud book dhoondhte, bheed. Library wale ko pata hai kaun kaunsi book padhta, to pehle se utha ke unki DESK pe rakh do; aao, padho, niklo. Yahan: post aate hi followers ki feed pehle se bana ke PUSH kar do, app khule to feed garma-garam.
- **Iska naam:** FAN-OUT ON WRITE (push model; har follower ka pehle se bana inbox, Redis). Ulta = FAN-OUT ON READ (Kohli jaise crore followers pe; dono saath = hybrid).
- **Kohli wala hissa (teri library me hi):** library me 1 crore log aa gaye, to crore logon ki desk pe to rakh nahi sakte. Yahan bol do "bhai, tum apna khud dekh lo" = FAN-OUT ON READ.
- **Notes ki kahani:** "apne paas rakhunga, dost apna mujhe de do".
- **Tere notes:**
  - [Twitter: "500 logon ke tweet milao, feed 6-7 sec -> pehle se har user ka dabba (Redis inbox, fan-out on write)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md?plain=1#L42)

---

### ROW LOCK / ATOMIC UPDATE (check + kaato ek saath)

- **Sawaal (17-Dec):** wallet me Rs 1000. Ek second me do phone se Rs 800 aur Rs 700. Dono request ne 1000 padha, dono ne kaata, account minus. DB level pe kya karoge?
- **Tera jawab:** do raaste. (1) account pe LOCK, ek request andar, baaki ruki; mehenga, bahut cheezein rukti. (2) isliye DEKHNA aur GHATANA ek hi baar me: 800 aayi, dekha + ghataya, khatam; 700 aayi, balance nahi, mana.
- **Iska naam:** (1) ROW LOCK = `SELECT ... FOR UPDATE` (pessimistic lock). (2) ATOMIC CONDITIONAL UPDATE = `UPDATE ... SET balance = balance - 800 WHERE balance >= 800` (ek query me check + kaato; SCALD ka C).
- **Notes ki kahani:** "dekhna aur kaatna ek order me".
- **Tere notes:**
  - [Banking: "600 me do counter pe 500-500 -> dekhna aur kaatna ek order me (WHERE balance >= 500, row lock)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/13_banking_system/BANKING_HAND_NOTES.md?plain=1#L40)
  - [Banking: "lock lagao, ek-ek karke, pehle dekho phir kaato" = SELECT ... FOR UPDATE](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/13_banking_system/BANKING_HAND_NOTES.md?plain=1#L228)

---

### GEOHASH / H3 (shehar ko dabbon me baanto)

- **Sawaal (17-Dec):** shehar ke 2 lakh drivers ki live lat / long. User ko 2 km ke andar wale chahiye. Har request pe 2 lakh ki distance naap rahe, dheema. Shehar ko kaise todoge?
- **Tera jawab:** Arpan CP pe khada, driver ISBT, AIIMS, Lajpat Nagar, Gurgaon tak. Door wale ko request bhejne ka matlab nahi. Arpan ki jagah ke aas-paas chhoti lakeer (radius) kheencho, usme driver dekho; koi nahi to radius bada karo, phir aur bada. Uber yahi hexagon se karta.
- **Iska naam:** GEOHASH (shehar ko grid ke dabbon me, sirf apna + padosi dabba). Uber ka hexagon wala = **H3**. Radius bada karna = aas-paas ke ring / padosi dabbe jodna.
- **Notes ki kahani:** "naksha dabbon me, sirf apna dabba".
- **Tere notes:**
  - [Uber: "5 lakh driver ka fasla naap raha -> naksha dabbon me, sirf apna dabba (geohash)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/15_uber/UBER_HAND_NOTES.md?plain=1#L35)

---

### HEARTBEAT (+ TTL)

- **Sawaal (17-Dec):** driver ka phone band / tunnel me net gaya, server pe abhi bhi "online", ride assign ho rahi. Server ko kaise pata ki driver zinda hai?
- **Tera jawab:** uska PHONE hi uski pehchaan. Phone se lagaataar baat karte raho, har 4-5 sec "haan bhai zinda hai" (1-2 sec nahi, lakhon driver, server phat jaayega). 1-2 baar jawab nahi aaya to list se hata do. Wapas aaye, phone phir signal bheje, wapas list me.
- **Iska naam:** HEARTBEAT (har kuch sec "main zinda hoon"). List me entry pe TTL: heartbeat na aaye to apne aap expire.
- **Notes ki kahani:** "tu hai kya?" Jawab nahi to ghar bhejo.
- **Tere notes:**
  - [Twitter: "worker 7 gira -> 'tu hai kya?', naya banda (heartbeat, retry, checkpoint)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md?plain=1#L65)

---

### READ-YOUR-WRITES (likhne ke baad thodi der primary / leader se padho)

- **Sawaal (18-Dec):** Twitter jaisa app, tune bio badli aur save dabaya. Write primary DB me gaya, padhna replica se. Refresh kiya to purani bio dikhi, replica peeche hai. Baaki logon ko 2 sec purani chalegi, par TUJHE apni badli cheez turant dikhni chahiye. Kya karega, naam kya?
- **Tera jawab:** primary pe likha, to thodi der ke liye primary se hi padha do, itne me replica sync ho jaayegi. Zindagi bhar nahi, sirf kuch der (replica sync hone tak), to primary itna jhel legi; phir wapas replica se.
- **Iska naam:** READ-YOUR-WRITES (leader read). Trade-off: us der tak read primary pe = primary pe thoda bojh.
- **Notes ki kahani:** "thodi der leader se padhwa do".
- **Tere notes:**
  - [Twitter: "thodi der leader se padhwa do" = read-your-writes / leader read, "leader pe bojh" = trade-off](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/03_twitter_feed/TWITTER_HAND_NOTES.md?plain=1#L507)

---

### SNOWFLAKE ID / SERVER SEQUENCE (order server tay kare, phone ki ghadi nahi)

- **Sawaal (18-Dec):** group chat, Arpan 1:02 pe bheje, Ravi 1:03 pe; Ravi ka phone New Zealand ki ghadi pe, aage bhaagta. Phone ke time se order lagao to Ravi upar. Number kaun aur kaise de ki order sahi aaye aur lakhon message me takraaye nahi?
- **Tera jawab:** phone ki ghadi dekhni hi nahi (Ravi chaand pe baitha ho to bhi). Server ki ghadi aur server ka number tay karega. Saare server UTC me chalte, time sabka ek. Jo server pe pehle aaya, wahi pehle: Arpan ka pehle aaya to Arpan pehla, phir Ravi. Hamesha kram se.
- **Iska naam:** SNOWFLAKE ID (server ka number: andar timestamp + machine + sequence, kabhi takraata nahi) ya simple SEQUENCE. Phone ki ghadi pe bharosa nahi = clock skew.
- **Notes ki kahani:** "number server lagaye, phone ki ghadi nahi".
- **Tere notes:**
  - [Chat: "Ravi New Zealand me, ghadi aage; server tay karega, PUBG jaisa" = Snowflake / sequence](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/14_chat_messaging/CHAT_HAND_NOTES.md?plain=1#L336)

---

### PUSH: WEBSOCKET + REDIS PUB/SUB (poll nahi)

- **Sawaal (18-Dec):** stock app, Reliance ka bhaav har second badalta, 10 lakh log screen khol ke baithe. Har phone har second "naya bhaav do" poochhe to server baith jaata. Bhaav badalte hi khud sabke phone pe kaise? Naam kya?
- **Tera jawab:** chat jaisa hi. Bhaav RAM me rakho, server tak (DB tak) na jaaye. Bhaav badla to khud sabke phone me daal do, wo poochhenge nahi. Jaise WhatsApp pe Ravi ka message khud aa jaata, refresh nahi karte.
- **Iska naam:** PUSH = khula taar (WEBSOCKET) + REDIS PUB/SUB (RAM wala Redis, ek bhaav badla to sab sunne waalon tak). Ulta = POLL (har second poochhna).
- **Notes ki kahani:** "follow kiya to khud aata" (chat me kar chuke).
- **Dono ka kaam alag:**

```
bhaav badla
    |
Redis PUB/SUB          server se SERVER tak       "Reliance" channel pe ek baar bola
    |   |   |
   S1  S2  S3          jo-jo server sun raha, sabko mila
    |   |   |
WEBSOCKET              server se PHONE tak        khula taar, sabke phone pe
```

- **Pub/sub ki kahani (chhota ladka, 30-Oct):** saamne 10 ladke khade hain. Maine ek chhote ladke ko kaha: "jo address tere paas hai, use le ke chala ja, wahan jo aadmi mile use ye pakda de." 10 ladke = 10 server, chhota ladka = Redis pub/sub.
- **Sabko batana ho to (CarryMinati):** 100 log saamne khade, poochha "kise video chahiye?", 50 ne haath uthaya, bas unhi 50 ko do. Haath uthana = SUBSCRIBE.
- **Pub/sub yaad nahi rakhta:** ladka building ke bahar khada hoke ek hi baar chillata hai. Us pal jo server band tha, usne suna hi nahi, ladka dobara nahi chillayega. Bhaav me chalta hai (agle second naya), chat me nahi, isliye message pehle DB me.
- **Tere notes:**
  - [Chat: "jo address tere paas hai, use le ke chala ja" = pub/sub](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/14_chat_messaging/CHAT_HAND_NOTES.md?plain=1#L188)
  - [Docs: "ladka chillaya, server 7 ne suna hi nahi" = pub/sub ek hi baar bolta](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/11_google_docs_collab/DOCS_HAND_NOTES.md?plain=1#L374)
  - [Stock: "Chat me kar chuke" = khula taar (WebSocket) + Redis pub/sub; "follow kiya to khud aata" = push, poll nahi](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/STOCK_HAND_NOTES.md?plain=1#L336)

---

### WEBSOCKET ya WEBHOOK (dono "W", isliye ulajhte hain)

```
WEBSOCKET      server  <->  PHONE        taar khula rehta, dono taraf, lagataar
               WhatsApp message, stock ka bhaav

WEBHOOK        server   ->  SERVER       taar nahi, ek HTTP POST: "kaam ho gaya, ye le"
               Razorpay hamari payment service ko: "order 101 ka paisa aa gaya"
```

- **Socket** = plug laga hua hai, current lagataar chal raha.
- **Hook** = kaanta daal ke chhod diya. Razorpay ko apna URL de diya, machhli phansi to wahi URL bajega.
- **Kab kaunsa:** user ki screen pe live dikhana = WebSocket. Bahar ki company ko hamare server ko khabar deni = Webhook.
- **Webhook ke do dhyaan:** wahi khabar do baar aa sakti hai (IDEMPOTENCY KEY), koi nakli POST bhej sakta hai (SIGNATURE check).
- **Bolna ho to:** "A WebSocket is a persistent two-way connection between client and server. A webhook is a one-off HTTP callback from one server to another when an event happens."
- **Tere notes (webhook):**
  - [Payment: "PSP ka event" = webhook, pakka jawab ke teen raaste](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L169)
  - [Notification: "ek time ke baad company batayegi, sent ya fail" = webhook](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L300)

---

### ELASTICSEARCH: INVERTED INDEX + FUZZY SEARCH

- **Sawaal (18-Dec):** news app, DB me 5 crore khabar. User likhe "Kohli century", har khabar ki poori likhai padh ke dhoondho to 8 sec. Turant kaise, kis cheez me rakhoge, naam kya?
- **Tera jawab:** alag dabbe me rakho, DB me nahi; DB me kitna bhi index karo, khabar badhti jaayegi, dikkat. Purani khabar (5 saal) archive me, DB me rahe par search ke dabbe me jagah na ghere. Dabba aisa jo spelling galat hone pe bhi de: Zomato pe "BRIYANI" likho tab bhi biryani mile.
- **Iska naam:** ELASTICSEARCH (alag search dabba). Andar INVERTED INDEX: har shabd ke saamne khabar ki list, kitaab ke peeche ke index jaisa ("Kohli" -> khabar 3, 7, 9). Galat spelling pe bhi mile = FUZZY SEARCH (tune "false positive" bola tha; naam fuzzy hai).
- **Notes ki kahani:** "Kohli century pe 8 sec gola -> alag dabba".
- **Tere notes:**
  - [News: "Kohli century" pe 8 sec gola -> Elasticsearch, alag dabba (inverted index)](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md?plain=1#L381)

---

### SHARDING (hash se tukde; ring = consistent hashing)

- **Sawaal (18-Dec):** URL shortener, data 90 TB, ek DB machine me nahi samaata. Kaise baantoge, aur chhota link aaye to kis machine pe pada, kaise pata?
- **Tera jawab:** Cassandra ye khud karta: dabbon me baant diya, ring bani; link ka hash nikla, jis dabbe ka hissa usme gaya, kaam khatam.
- **Iska naam:** SHARDING (data ke tukde alag machine pe, hash se tay: same link hamesha usi tukde pe). Ring wala tareeka = CONSISTENT HASHING (upar list me). Interview me pehle "sharding" bolo, phir "Cassandra ye ring se karta".
- **Notes ki kahani:** "90 TB, ek almari me nahi -> tukde, hash se baanto".
- **Tere notes:**
  - [URL: "90 TB ... 10 TB ke 9 tukde, hash se baant do, same aaye to usi tukde pe" (sharding)](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L248)

---

### CDN (video paas ke server pe, "mall" jaisa)

- **Sawaal (19-Dec):** Kanpur me Netflix ka naya episode US ke server se aa raha, sab India walon ka atak-atak ke chal raha. Video ek baar ban gaya, kabhi badlega nahi. Kya karoge, dabbe ka naam?
- **Tera jawab:** Money Heist ek baar shoot ho gaya, Netflix baar-baar reshoot nahi karta; aisi na badalne wali cheez ek dabbe me rakh lo. Jaise Nike Jordan ke joote dekhne log factory (Singapore / US) nahi jaate, paas ke MALL me jaate. Netflix bhi kehta: tum humare paas mat aao, hum wahi cheez tumhare paas bhej dete.
- **Iska naam:** CDN (Content Delivery Network). Paas wala mall = EDGE server (user ke shehar ke paas copy); factory = ORIGIN (S3 jaisa, asli video). Na badalne wali cheez (video, photo, JS) hi CDN pe, kyunki badalti cheez ki copy purani ho jaati.
- **Notes ki kahani:** "Money Heist pen drive me, sabko baant raha" + aaj "Nike factory nahi, paas ka mall".
- **Tere notes:**
  - [Netflix: "video ban gaya, ab update nahi hogi, isliye apne paas rakh sakte" (CDN dabba)](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/18_netflix/NETFLIX_HAND_NOTES.md?plain=1#L136)

---

### BLOOM FILTER ("pakka nahi dekha" / "shayad dekha")

- **Sawaal (19-Dec):** news app, 5 source se ek hi khabar aa sakti. Har nayi khabar pe "pehle aa chuki?" poochhna, DB me crore khabar, har baar DB dheema. Chhota tez dabba jo bole "pakka nahi dekhi" ya "shayad dekhi", naam?
- **Tera jawab:** seedha naam BLOOM FILTER. Khabar ko hash karo, kuch khaane 1 karo. Check pe sab khaane 1 mile = "shayad dekhi, DB me dekh lo"; ek bhi 0 = "pakka nahi dekhi", clean bowled.
- **Iska naam:** BLOOM FILTER. "Nahi" hamesha sahi; "haan" kabhi-kabhi galat (false positive), isliye "haan" pe DB se pakka karo. Thodi si jagah me crore khabar.
- **Notes ki kahani:** "paanch source pe ek hi khabar -> pehle dekha? ka tez jawab".
- **Tere notes:**
  - [News: "duplicate hata sakte ... Bloom filter use kar sakte, usse repetition nahi hogi"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md?plain=1#L197)

---

### SAGA / 2PC (do alag jagah ka paisa)

- **Sawaal (19-Dec):** wallet ka paisa hamare DB me, dukaan ka khaata ICICI me. Wallet se 500 kate, ICICI ne FAILED bola; ek DB transaction nahi chalega. Kya karoge, naam? Aur "pehle sabse poochho sab taiyaar ho, phir kaato" kyun nahi, uska naam?
- **Tera jawab:** SAGA: koi jaadu nahi, peeche-peeche ROLLBACK, kadam-kadam. Jaise galat mod mud gaye to wahi galiyan ulti pakad ke wapas shuru pe, phir doosra raasta. Alag system hain, isliye ek transaction me nahi kar sakte. 2PC: 5 bandon ko kaam diya, 4 ne khatam kiya, 5ve ki wajah se sabka ruk gaya, kyunki sabki report chahiye. Teacher: 40 aayenge tabhi test; 5 bachchon ki van kharab, 35 ka test bhi ruk gaya.
- **Iska naam:** SAGA = har kadam ka ULTA kadam (compensating action): ICICI FAILED -> wallet me 500 wapas + ledger me ulti line. 2PC (TWO-PHASE COMMIT) = pehle "taiyaar?" (prepare), sab haan bolein tabhi "karo" (commit); ek dheema / gira to sab ruke (blocking). Bahar ka bank hamare "taiyaar?" ka jawab deta bhi nahi, isliye payment me SAGA.
- **Notes ki kahani:** "wallet se kata, ICICI ne FAILED bola -> sab ulta" + "slow dost se mera paper chhoota (2PC nahi)".
- **Tere notes:**
  - [Payment: "Alag-alag server hain to saga hi hamare paas hai"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L319)

---

### WRITE-THROUGH (badla to turant parchi pe bhi)

- **Sawaal (19-Dec):** cricket app, live score bar, har ball badle. Lakhon log Redis (parchi) se padhte. Score badla par parchi pe purana, log 2 ball purana dekh rahe. Kya karoge, naam?
- **Tera jawab:** cache rakhna majboori, warna 2 crore log har ball DB pe aur system century se pehle bye-bye. TTL laga do (10-30 sec), par match me 3-4 sec me cheez badalti, chhakka laga to TTL ke bharose purana dikhega. Isliye kuch badla to turant DB se sahi value utha ke Redis me rakh do; match critical ho to ek job jo cache aur DB hamesha saath update rakhe: chhakka laga, cache update.
- **Iska naam:** WRITE-THROUGH (update on write): score DB me likhte hi parchi pe bhi naya likho, TTL ke bharose nahi. TTL = sirf backup / kam badalne wali cheez (profile).
- **Notes ki kahani:** "score badla to chhotu turant jaake parchi pe naya score likh de, umar ke bharose nahi".
- **Tere notes:**
  - [Cache: "Score har ball badalta ... chhotu turant jaake parchi pe naya score likh de"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/10_distributed_cache/CACHE_HAND_NOTES.md?plain=1#L252)

---

### STICKY SESSION (same user hamesha same server pe)

- **Sawaal (19-Dec):** account me 500, ek second me Netflix 400 + UPI 300, LB ne alag server pe bheje. "Dono ek hi server pe bhej do" = naam? Chalega?
- **Tera jawab:** same user ko same line me bhejo, jaise ladies hamesha ladies wali line me. Phir khud pakda: ek server pe bhi do thread ek saath 500 padhenge, isliye asli ilaaj wahi purana: select + update EK saath (atomic). Sticky sirf alag server wali baat hatata, dikkat nahi.
- **Iska naam:** STICKY SESSION (LB same user ko hamesha usi server pe bheje). Paise ki double-katai pe kaam NAHI: ek server pe bhi do thread; ilaaj = ROW LOCK / ATOMIC UPDATE (upar list me), jo alag server pe bhi chalta. Sticky ka asli kaam: server ki memory me padi cheez (login session) tak wahi user pahunche.
- **Notes ki kahani:** "Netflix + UPI alag server pe -> sticky nahi; lock lagao, ek-ek karke".
- **Tere notes:**
  - [Banking: "Sticky bhi kar sakte ... par chhodo ... ek second me wahan bhi dono aa sakti. Lock lagao aur kaato"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/13_banking_system/BANKING_HAND_NOTES.md?plain=1#L226)

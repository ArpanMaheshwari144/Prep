# HLD NAAM KI LIST

> Arpan bhai, kahani tujhe aati hai. Ye page sirf NAAM ke liye hai: scene dekh ke muh se seedha naam nikle.
> Har naam ke saath tere hi notes ki line, aur link pe ek click me wahi line khulti hai.
> Roz HLD slot me 2-3 naam ki practice, jo naam aaye wo yahan judta jaata hai.

<br>

### CACHE (Redis / app ke andar local cache)

- **Kab bolna:** wahi data baar-baar padha ja raha, DB haanf raha, data kam badalta hai.
- **Teri kahani:** parchi. Ek baar DB (bada register) se padho, phir sabko parchi se do.
- **Tere notes:**
  - [URL kadam 3: "chhota register pehle (cache, Redis)"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L24)

<br>

### CIRCUIT BREAKER (OPEN / HALF-OPEN / CLOSED)

- **Kab bolna:** bahar ki service (bank, PSP, SMS company) down hai, har call latak ke fail, tere thread phase, baaki kaam bhi atka.
- **Teri kahani:** 3-4 baar fail -> us pe call band (OPEN). Beech-beech me "tu theek hai?" (HALF-OPEN). Chal gaya to wapas normal (CLOSED).
- **Backoff / jitter se farak:** backoff + jitter = retry ke beech kitna ruko (1s, 2s, 4s + thoda random). Circuit breaker = call hi band.
- **Tere notes:**
  - [Notification: "2-3 baar fail to traffic backup se", "tu theek hai?"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/04_notification_system/NOTIFICATION_HAND_NOTES.md?plain=1#L227)
  - [Payment: "PSP 3-4 baar chup to dead mark"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L260)
  - [News: "har site ka circuit breaker"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/08_news_aggregator/NEWS_HAND_NOTES.md?plain=1#L145)
  - [Kafka: "sab DLQ me nahi, pehle dekhunga waqai band"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md?plain=1#L393)
  - [BMS: "doosra PSP"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/09_bookmyshow/BMS_HAND_NOTES.md?plain=1#L324)

<br>

### FAIL-OPEN / FAIL-CLOSED

- **Kab bolna:** jis dabbe se faisla hota tha (rate limiter ka Redis, scan) wahi gir gaya.
- **FAIL-OPEN** = request jaane do (feed, signup). **FAIL-CLOSED** = request roko (OTP, payment, scan se pehle download).
- **Teri kahani:** club ka bodyguard: VIP ko mat roko, aira-gaira ko roko. Redis gira to har gateway apni kachchi ginti se had lagaye (had / N).
- **Tere notes:**
  - [Rate limiter: "guard ka Redis gira, dono khule, bouncer 5-5"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md?plain=1#L234)
  - [URL: "copy bhi giri to fail open, sab DB se"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/01_url_shortener/URL_HAND_NOTES.md?plain=1#L174)
  - [File upload: "CLEAN tak download nahi" = fail-closed](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/07_file_upload_validate_system/FILE_UPLOAD_HAND_NOTES.md?plain=1#L345)

<br>

### IDEMPOTENCY KEY

- **Kab bolna:** wahi request dobara aa sakti hai (net gaya, app ne retry kiya, user ne do baar dabaya) aur kaam do baar nahi hona chahiye (paisa, order, SMS).
- **Teri kahani:** pehli request ke saath ek ID ("arpan123"). Wahi ID dobara aayi = ye pehle ho chuka, dobara mat karo.
- **Tere notes:**
  - [Payment: "Pay do baar dabaya, phone ki key, server reject"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/06_payment_system/PAYMENT_HAND_NOTES.md?plain=1#L203)
  - [Stock: "chaabi ka taala, wahi chaabi dobara = nikal"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/05_stock_broker_trading/STOCK_HAND_NOTES.md?plain=1#L143)
  - [Uber: "ID jodna bas, sab me ID jodna"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/15_uber/UBER_HAND_NOTES.md?plain=1#L253)
  - [Kafka: "pakki id, dobara aaye to phenko" (idempotent consumer)](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/12_message_queue_kafka/KAFKA_HAND_NOTES.md?plain=1#L324)

<br>

### LOAD SHEDDING

- **Kab bolna:** poora server hi bhar gaya (sale, bheed), naya server aane me waqt, sab ek saath dheema na pade.
- **Teri kahani:** zaroori ko jaane do (login, payment, order), kam zaroori ko abhi roko (recommendation, analytics click).
- **Rate limiter se farak:** rate limiter = ek-ek user ki had (ek bande ki minute me 5). Load shedding = server bhara, hum tay karte kaunsa kaam abhi phenko.
- **Tere notes:**
  - [Rate limiter: "server hi bhar gaya, kam zaroori pehle hatao"](https://github.com/ArpanMaheshwari144/Prep/blob/main/04_HLD/SYSTEM_DESIGNS/02_rate_limiter/RATE_LIMITER_HAND_NOTES.md?plain=1#L323)

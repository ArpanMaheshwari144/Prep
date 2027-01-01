# Message queue (Kafka): stadium ki kahani

Match ka din, stadium ke bahar bahut bheed. Bahar ticket counter (Order Service) se fan nikalte hain, gate pe admin
line sambhalta hai, aur andar checker ka kamra aur counter hain (SMS, Fraud). Har fan ek khabar hai ("Arpan ne order
kiya"). Kaam: har fan andar pahunche, koi gum na ho, koi do baar punch na ho, aur ek atka to baaki na rukein.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
+-------------+     +-----+     +--------------------+     +----------------------------+     +-------------------+
| Arpan ka    | --> | LB  | --> | Order Service      | --> | Kafka                      | --> | Email worker      |
| phone       |     +-----+     | (producer)         |     | (3 broker machine, har ek  |     | Inventory worker  |
| (Order)     |                 | DB me order save   |     |  ki disk pe log + copy;    |     | SMS worker        |
+-------------+                 | + outbox parchi    |     |  gate = partition)         |     | (har ek apna      |
                                +--------------------+     +----------------------------+     |  kamra = group)   |
                                                                                              +-------------------+

saath me:
  · Order Service --> DB + vasiyat (outbox) --> Kafka (stadium: gate = partition, line = topic)
  · admin "likh di" tabhi jab copy bhi likhi (acks=all)
  · order id se gate (partition key) -> ek order ka order pakka
  · har worker (Email, Inventory, SMS, Fraud, Analytics) apna alag room (consumer group)
  · parchi / bookmark (offset)
  · pakki id se dohra phenko
  · kharab ticket DLQ
  · counter band = circuit breaker

 1   stadium ke bahar bheed, sab ghus rahe         ->  admin, line banao (Kafka); spike sambhalo, apni raftaar (async)
 1b  Order Service khud SMS, Fraud ko call         ->  ek dheema to sab dheema; beech me line (decouple)
 1c  app ke andar async thread kyun nahi           ->  thread gira to kaam gaya; Kafka disk pe + offset
 1d  RabbitMQ jaisi aam queue kyun nahi            ->  wahan padha to hata (ticket phaad); Kafka me khabar rehti
 1e  Kafka kab nahi                                ->  jawab turant chahiye (REST)
 2   line me ek aadmi nikla, sab atke              ->  seat booked, wahi baithega (offset)
 2b  Fraud me bug, 2 din galat kaam                ->  khabar 7 din disk pe, bookmark 2 din peeche (replay)
 2c  bookmark wala register hi toota               ->  apna main register (DB) me bhi bookmark; Kafka pe akela bharosa nahi
 3   ek admin se nahi sambhal rahi                 ->  aur gate, har gate ki apni line (partition), gate hash se
 3b  #A7 ka paid aur shipped alag gate pe          ->  order id se ek gate (partition key)
 3c  baad me gate 10 se 20                         ->  hash badle, order toote; shuru se zyada gate
 3d  ek key bahut garam (bada seller)              ->  key me number jodo (salting); us key ka poora order nahi
 4   har ticket 3 baar punch                       ->  ek kamre me bitha do (consumer group)
 4b  security wale bhi usi kamre me                ->  alag room (alag group); pehle ticket to nayi line ticket_ok
 4c  scanner hang, 10 min sab atke                 ->  2-3 scanner ek room me (zyada consumer, rebalance)
 5   admin ne "likh di" bola, phir gira            ->  copy bhi likhe, tab "likh di" (acks=all, min.insync=2)
 6   punch ke baad, register se pehle gira         ->  pehle aaya hai? check (idempotency, eventId)
 6b  SMS gaya, bookmark se pehle gira              ->  pakki id, dobara aaye to phenko (idempotent consumer)
 6c  pehle kaam ya pehle bookmark                  ->  pehle kaam (at-least-once), dohra pakki id se phenko
 6d  exactly once kyun nahi                        ->  Kafka EOS sirf Kafka se Kafka; SMS bahar ki cheez
 7   Order Service gate tak bhejne se pehle gira   ->  pehle vasiyat likh de (outbox, DB table) + relay
 7b  DB hi gir jaaye                               ->  outbox DB ki table hi; DB ki replica se chalega
 7c  Kafka 10 min band, service ka apna DB nahi    ->  apni machine ki disk pe file me likh lo, baad me bhejo
 8   galat ticket baar-baar, line atki             ->  line se hata (DLQ); gate pe hi rok (validation)
 8b  2-3 baar dekha, phir bhi wahi                 ->  backoff ke saath retry, phir DLQ (bhandara)
 8c  pay DLQ me, cancel chal gayi, order toota      ->  A2 ruka to A3 bhi ruka (same key parking)
 9   SMS counter 10 min band, sab DLQ me           ->  waqai band? check (circuit breaker); traffic doosri SMS company
10   7 din peeche, purana panna phat jaata         ->  pehle consumer badhao, phir partition
10b  10 checker par gate ek                        ->  9 khaali baithe; gate bhi baanto
10c  aaj 1 din, kal 2 din peeche                   ->  alert (consumer lag alert)
10d  alert ke baad bhi peeche                      ->  bookmark skip nahi; alag topic / S3 me daalo ya retention badhao
```

## FR / NFR / Numbers / API (interview me pehle 2 minute)

```
FR / NFR (ratna nahi, har baar khud nikaalo; dono chhote, max 3-4):
FR   System kya karega? App khol, user ki journey pe chal: kya-kya karta hai.
NFR  System kaise chale? SCALD:
     S  Scalability        kis bheed pe toot sakta (mota shabd, aage baat ke liye)
     C  Consistency        galat cheez na ho (atomic: check aur ghatao ek saath · idempotent: dobara request = ek hi baar)
     A  Availability       band to koi na ho; likho tabhi jab faisla ho: kuch gira to C > A ya A > C, ya ek hissa gira to baaki chalein
     L  Latency            kitna tez
     D  Durability         kho na jaaye
     Chhanni: jo hamare haath me nahi wo NFR nahi. Kafka / Redis NFR me nahi, design me aate hain.
```

Kafka pe chala ke (yahan user ek service hai):
```
FR   Order Service khabar daale aur aage badh jaaye · SMS / Fraud / Analytics apni raftaar se padhein
NFR  S  roz 5-7 crore khabar, achanak bheed aaye tab bhi chale
     C  ek order ki khabar order me (order, pay, cancel) · do baar aaye to bhi kaam ek baar
     A  ek service dheemi ho ya ek kharab khabar aaye, to baaki line na ruke
     D  khabar kabhi na khoye
```

**Arpan (round, 2-Dec, user kaun):** User seedha Kafka me nahi jaata: Arpan ne Order dabaya, to Amazon ka Order Service order save karke Kafka me daalta hai (producer), aur Amazon ke hi worker (email, inventory) use uthate hain (consumer).

```
Numbers ~20 crore user · roz 5-7 crore khabar (bheed me aur zyada)
```

```
API     POST  /send     -> message line me daalo (producer)
        GET   /poll     -> agle message lao (consumer, offset se aage)
        GET   /peek     -> dekho, par uthao nahi
```

**Kafka khud kahan rehta (2-Dec):** Apache Kafka ek third party middleware, Postgres jaisa software: alag machines pe install (ya AWS MSK), wahi Kafka ke server. Log unhi machines ki disk pe ek file, har message aakhir me judta; koi alag DB nahi, copy doosri machine ki disk pe; service seedha Kafka ko bhejti, beech me LB nahi.
**Asli naam:** brokers · disk pe append-only log (har partition ki file) · replica doosre broker pe · producer seedha leader broker ko.

**Arpan (Kafka hai kya, 2-Dec):** Kafka ek register hai jisme bas likhte jao, pel ke likhte jao; jise jo chahiye wo apni jagah (offset) se le le. Arpan ka order hua, email bhejna, SMS bhejna, sab likha jaata, offset aage badhta. Kahin gadbad hui to offset peeche karke dobara chala lo (replay). Kafka ke andar LB nahi hota.
**Asli naam:** distributed append-only log · consumer group apne offset se padhta · padhne se mitta nahi, isliye replay.

**▸ Stadium ki tasveer: bada gola, chhota gola (Arpan, 2-Dec)**

```
              bahar: har gate pe line (line = topic "orders")
         |  |  |                                   |  |  |
    +----v--v--v-----------------------------------v--v--v----+
    |  BADA GOLA = Kafka                                       |
    |  gate 0      gate 1      gate 2  ...  (gate = partition) |
    |  ticket checker har gate pe: "aa gaya" register me likha |
    |  (broker, register = disk pe log)                        |
    |                                                          |
    |   andar ke dabbe (consumer group, har ek apni jaanch):   |
    |   [ security check ]  [ email ]  [ inventory ]           |
    |   hathiyar / bakchodi mili -> wahin se bahar (DLQ)       |
    |                                                          |
    |        +-----------------------------------+             |
    |        |  CHHOTA GOLA = asli stadium       |             |
    |        |  kaam poora: DB me save,          |             |
    |        |  email gaya, maal kam hua         |             |
    |        +-----------------------------------+             |
    +----------------------------------------------------------+
```

1. Bada gola, bahut gate, har gate pe line. Line hi Kafka hai; line me lag gaye to order tay.
2. Gate ka ticket checker sirf register me likhta hai "aa gaya" aur andar bhejta hai, jaanch nahi karta.
3. Andar dabbe (security, email, inventory) = hamari services, asli jaanch yahi; gadbad wala yahin se bahar (DLQ).
4. Chhota gola = asli stadium, jahan kaam poora hota hai.

**▸ Kafka ke andar: ek order ka safar (2-Dec)**

```
 Arpan: order #101 PAY, phir #101 CANCEL
        |
        v
 +---------------------------+
 | Ticket counter            |   Order Service (producer)
 | key = order id (101)      |   hash(101) -> gate 0: PAY aur CANCEL ek hi gate,
 +---------------------------+   isliye order nahi bigadta
        |
        v   STADIUM KE BAHAR: bheed, line lagi (line = topic "orders")
 +=========================== STADIUM "orders" ===============================+
 |                                                                            |
 |  GATE 0 (partition 0)                 GATE 1 (partition 1)                 |
 |  +------------------------------+     +------------------------------+     |
 |  | admin = Broker 2 (LEADER)    |     | admin = Broker 3 (LEADER)    |     |
 |  | register (disk pe .log):     |     | register:                    |     |
 |  |  0: #101 PAY                 |     |  0: #205 PAY                 |     |
 |  |  1: #101 CANCEL  <- aakhir me|     |  ...                         |     |
 |  +------------------------------+     +------------------------------+     |
 |     register ki copy: Broker 3, 1        copy: Broker 1, 2                 |
 |     (admin se dekh ke utaarte)                                             |
 |                                                                            |
 |   ---------------- STADIUM KE ANDAR: log andar chale gaye ---------------  |
 |                                                                            |
 |  +------------------------+      +------------------------+                |
 |  | Email kamra (group)    |      | Inventory kamra        |                |
 |  | checker 1, checker 2   |      | checker 1              |                |
 |  | bookmark: gate0 -> 2   |      | bookmark: gate0 -> 1   |                |
 |  +------------------------+      +------------------------+                |
 +============================================================================+
   har kamre ka apna bookmark (offset): Email dono padh chuka,
   Inventory abhi CANCEL padhega. Padhne se register se kuch nahi mitta.
```

1. Ticket counter (Order Service) order id se gate chunta hai. Same order hamesha same gate me jaata hai, isliye PAY pehle aur CANCEL baad me hi rehta hai.
2. Gate ka admin (leader broker) apne register ke aakhir me jodta hai. Register ki do copy doosre brokers pe rehti hain.
3. Andar har kamra (consumer group) apne bookmark (offset) se padhta hai. Padhne se kuch mitta nahi, isliye dono kamre alag raftaar se chal sakte hain.

---

## 1. Bheed ek saath ghus rahi (admin ki line)

Stadium ke bahar bahut bheed, sab ek saath andar ghusna chahte hain. To ek admin ne bola: line banao, ek-ek karke
jao, seat mili to baith jao. Bas yahi hai Kafka mere
liye: bheed ko kaabu karne wala banda, bheed ko rokne wala. Spike aaya, usne rok diya.

**Asli naam:** bheed ko kaabu karne wala = Kafka (beech ki queue / broker), line = topic (`orders`), fan =
khabar (event), ticket counter = producer (Order Service), andar ke counter = consumer (SMS, Fraud). Line banao,
ek-ek karke jao = khabar line me, padhne wale apni raftaar se (async). Spike aaya, rok diya = spike / load sambhalna (buffer). Khabar disk pe likhi jaati hai aur padhne se mit-ti nahi,
isliye ek hi khabar SMS aur Fraud dono padh lete hain, aur peeche ja ke dobara bhi padh sakte hain (RabbitMQ me ack
hote hi queue se hat jaati, dobara nahi padh sakte).

**Isi pe ek aur misaal (tube):** idhar se daalo = producer, line = Kafka, udhar se nikaalo = consumer. **Maan lo async thread kyun
nahi:** thread gira to sab gaya, kaam disk pe chahiye. **RabbitMQ kyun nahi:** padhi to hata deta (cinema ka ticket phaad),
hamein khabar rehni chahiye. **Kab nahi:** jab jawab turant chahiye (REST). **AWS pe:** broker, copy AWS sambhale.
**Asli naam:** durable log vs in-process thread, RabbitMQ delete-on-ack, sync REST, managed Kafka.

**Aur neeche (seedha call karne me dikkat):** Order Service khud SMS, Fraud, Analytics ko call kare aur sabka jawab aane tak ruke, to ek dheema to sab dheema, SMS ka Fraud se lena-dena nahi; isliye beech me line.
**Asli naam:** sync fan-out = coupling, beech me queue se alag karo.

**Ek aur misaal (Arpan, 2-Dec round):** Kafka ek tube hai, beech ki line. Amazon pe order kiya to SMS, email, confirmation ke liye hum app pe baithe nahi rehte, wo peeche se aata rehta hai; wahi Kafka hai. Khabar khoye nahi, do baar na aaye (koshish). India-Pakistan ka match hai, lakhon log ek gate pe: Kafka ne bola, line lagao.

*Asli company:* Slack me job seedha Redis (memory) queue me jaate the; DB dheemi hui to Redis bhar gaya, na naya job daal sake na nikaal sake. Fix: aage Kafka (disk pe jama karta), aur ek relay Kafka se Redis me rate limit se bharta, zaroorat pe rok bhi de (2017). Padh: https://slack.engineering/scaling-slacks-job-queue/

```mermaid
flowchart TB
    T["Ticket counter<br/>(Order Service)"]:::card
    B["Stadium ke bahar bheed<br/>(sab ek saath)"]:::bad
    subgraph GT["STADIUM GATE<br/>(partition)"]
        K(["Admin: line banao,<br/>ek-ek karke jao<br/>(Kafka)"]):::pill
    end
    subgraph AN["STADIUM KE ANDAR"]
        S["SMS counter<br/>(consumer group)"]:::good
        F["Fraud counter<br/>(consumer group)"]:::good
    end
    T --> B
    B --> K
    K -- "apni raftaar se" --> S
    K --> F
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style AN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Line me ek aadmi ruk gaya (seat booked hai)

Maan le stadium me line hai, ek aadmi ruk gaya, wahin se peeche sab disturb ho gaye. Wo line se nikla, bahar chala
gaya. Par uski seat booked hai, wahi baithega, uski seat pe koi aur nahi baith sakta. To line dobara shuru kari, koi
gum nahi hua, kuch dikkat nahi.

**Asli naam:** ruka hua aadmi = consumer (jaise SMS counter) gir gaya ya dheema hua, seat booked wahi baithega =
offset (har padhne wale ka bookmark), line dobara shuru, koi gum nahi = restart ke baad offset se wahin se padhna,
khabar padhne se mit-ti nahi, 7 din disk pe rehti hai (retention). Fraud dheema hua to bas wo peeche rahega, SMS nahi
rukega.

**Maan lo Fraud me bug tha, 2 din galat kaam kiya:** Khabar 7 din disk pe padi rehti, bug theek karo, Fraud ka bookmark 2 din peeche karo, wo dobara padh lega; baaki ka apna bookmark, nayi service shuru se padh legi.
**Asli naam:** retention ke andar offset reset (replay).

**Ek aur misaal (Arpan, 2-Dec round):** 42 andar chale gaye to bookmark 43 pe rehta hai (offset), aur har room ka apna bookmark.

**Maan lo bookmark wala register hi toot gaya (21-Dec scene-mock):** har kamre ka bookmark Kafka khud rakhta tha. Safai me brokers hate, peeche wali copy majboori me admin bani, bookmark wala register bhi toota; Inventory ko "mera bookmark kahan tha?" ka jawab hi nahi mila, ghanton naya order nahi dikha. Arpan: ye cheez Kafka pe chhodi, wahi galat; security guard ko chaabi di aur guard hi chor nikla. Chaabi apne paas bhi rakho: kamre ka MAIN REGISTER, last kitne gaye (60, phir 200, phir 500). Admin kisi ko bhi nikaale, ginti apne register me hai.
**Asli naam:** consumer apna offset apne DB me bhi rakhe (external offset store), Kafka ke `__consumer_offsets` pe akela bharosa nahi; restart pe apne DB se offset padh ke wahin se (seek).
**Asli company:** Honeycomb (Dec 2025): cleanup me brokers hate, partition bina leader, offset peeche gaye, consumer offsets wala topic bhi toota. https://www.honeycomb.io/blog/incident-report-exercises-cleanups-and-evacuations

*Asli company:* LinkedIn me ek bug ne mahine bhar purana bookmark utha diya, consumer ne purani khabar sab dobara chala di (2016). Padh: https://engineering.linkedin.com/blog/2016/05/kafkaesque-days-at-linkedin--part-1

```mermaid
flowchart TB
    subgraph LN["GATE KI LINE<br/>(partition)"]
        A["Aadmi ruk gaya,<br/>bahar chala gaya<br/>(consumer gira)"]:::bad
        P["Peeche wale"]:::card
    end
    subgraph SB["SEAT BOOKED HAI"]
        B[("Uski seat pe koi nahi baithega<br/>(offset = bookmark)")]:::pill
    end
    W["Wapas aaya, wahi baitha<br/>(restart, wahin se)"]:::good
    A --> B
    B --> W
    P -. "line dobara shuru, koi gum nahi" .-> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style SB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Ek admin se bheed nahi sambhal rahi (aur gate + hash)

Bheed bahut hai, akela admin nahi sambhal pa raha. To inke liye aur gate khade karo, har gate ke andar apni line. Yahi Kafka karta hai: broker,
partition, aur unke andar line. Kaun kis gate pe jaaye, wahan hash aa gaya.

**Asli naam:** aur gate = partition (alag broker pe), har gate ke andar apni line = order sirf ek partition
ke andar, kaun kis gate pe, hash = key ka hash se partition (`hash(order id) % gate ki ginti`), isliye key = order id (order sirf ek partition ke andar pakka hai, poore topic me nahi).

**Maan lo bahar ka ticket counter (Order Service) order #A7 ki do khabar bhejta hai, "paid" partition 2 me, "shipped" partition 5 me, 5 wala tez, shipped pehle chal gaya:** alag
mat bhejo, key se ek partition: A7 ki saari khabar ek line me, A8 ki ek me. Ek line ke andar order pakka, pehle paid phir
shipped.
**Asli naam:** partition key (message key = order id), order sirf ek partition ke andar.

**Isi pe ek aur misaal (exam hall):** bahar kaise bhi, andar roll number ki fix seat = partition ke andar order. **Maan lo ek key
garam:** key me number jodo, alag tukde; keemat: us user ka order sirf tukde ke andar. **Asli naam:** per-partition order, key salting.

**Ek aur misaal (Arpan, 2-Dec round):** ek line bahut lambi ho to 10 gate kholo, bheed baant do (partition). Bahar koi kisi bhi gate se aaye, wahan order nahi; par line me lagte hi order tay ho jaata hai. Jaise classroom: bachche kisi bhi darwaze se aayein, prayer me roll number se hi lagte hain; Kafka bhi partition ke andar order rakhta hai, bahar se use lena-dena nahi. Arpan ka pay ek gate pe gaya aur cancel doosre pe, aur pehle cancel chala phir pay, to dikkat: key laga do, Arpan ki saari khabar ek hi partition me jaayegi, Priya ki doosre me.

**Maan lo baad me gate 10 se 20 karne pade:** Ginti badalte hi hash badalta, A7 ki khabar doosre gate pe, thodi der order toot sakta; isliye shuru me hi zaroorat se zyada gate.
**Asli naam:** partition badle to keys doosri jagah, isliye pehle se zyada partition.

```mermaid
flowchart TB
    U["Bheed bahut, ek admin<br/>se nahi sambhal rahi"]:::bad
    H(["Kaun kis gate pe?<br/>(hash)"]):::pill
    subgraph GT["AUR GATE (har gate me apni line)"]
        G1["Gate 1<br/>(partition)"]:::card
        G2["Gate 2<br/>(partition)"]:::card
        GN["... Gate N<br/>(partition)"]:::card
    end
    U --> H
    H --> G1
    H --> G2
    H --> GN
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Har ticket 3 baar punch (ek kamra, alag kamra)

Gate ke andar 3 ticket checker, aur teeno har fan ka ticket punch kar rahe. Har ticket 3 baar punch, line teen guna
dheemi. To un teeno ko mila de, ek bana de, ek kamre me hi baitha de. Is kamre me 3 baithe hain, koi bhi fan aaye, bas
in 3 me se ek pe bhej. Jisne punch kar diya, baaki 2 usko dekhe hi nahi.

**Asli naam:** ek kamre me baitha de, ek bana de = consumer group (`group.id = sms`), checker = consumer, 3 me se ek
pe bhej = ek partition group me ek hi consumer ko, baaki 2 dekhe hi nahi = group me ek khabar ek hi checker ke paas (par commit se pehle gira to dobara aa sakti, [kadam 6](#6-checker-register-me-likhne-se-pehle-gira-pehle-aaya-dekh-lo)). 30 gate hain to 31va checker khaali baithega. Checker gira
to uske gate baaki checkers me bant jaate hain (rebalance).

**Maan lo har fan ki talaashi bhi honi hai, 2 security wale aaye:** unhe checker ke kamre me bitha diya to "sirf ek
ke paas" wala niyam unpe bhi lagega, talaashi chhoot jaayegi. To alag baitha do: pehle ticket checker ka room, phir
security ka room. Ek ko paar karo, phir doosre room me jao.
**Asli naam:** alag room = alag consumer group (`security`, upar wale Fraud group se alag). "Pehle checker, phir security" = checker jo paas kare use
nayi line me daale (naya topic `ticket_ok`), security group usi nayi line se padhe, kyunki talaashi ticket ke baad hi.
Talaashi ka ticket se lena-dena na hota, to dono group seedha ek hi topic se, apni-apni copy aur apne offset se padhte;
ek dheema to doosra nahi rukta.

**Maan lo checker ke room me scanner hang, 10 minute sab atke:** ticket check zaroori hai, bina ticket wale ki talaashi
kyun, wahin se nikaal do; order maintain karna hai, jaise pehle order phir pay. Scanner atka to ek mat rakho, copy rakho:
2-3 scanner ek hi room me, ek kharab to doosre se traffic chalta rahe.
**Asli naam:** 2-3 scanner / room = group me zyada consumer (ek gira to uske partition baaki me bat jaate, rebalance);
pehle ticket phir talaashi = do topic ki chain (`ticket_ok`).

```mermaid
flowchart TB
    G["Gate se fan andar"]:::card
    subgraph CK["PEHLE: TICKET CHECKER KA ROOM (ek group)"]
        C1["Checker 1<br/>(consumer)"]:::card
        C2["Checker 2<br/>(consumer)"]:::card
        C3["Checker 3<br/>(consumer)"]:::card
    end
    subgraph SK["PHIR: SECURITY KA ROOM (alag group)"]
        S1(["Talaashi"]):::pill
    end
    OK["Seat"]:::good
    T[("ticket_ok line<br/>(naya topic)")]:::card
    G -- "3 me se ek hi punch" --> C2
    C2 -- "paas hua to nayi line me" --> T
    T -- "security yahin se padhe" --> S1
    S1 --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style SK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Admin ne "likh di" bola, phir gira (vasiyat ki copy)

Admin ne ticket counter ko "likh di" bol diya, phir wo gira, aur uski jagah lene wale admin ke paas aakhri kuch
logon ki list hi nahi thi. Jaise baap ne vasiyat ek hi copy me likhi, ghar walon ko bol diya "likh di", phir wo copy
jal gayi. To "likh di" tab bolna jab pehle uski ek aur copy bane aur copy wala bhi likh de. Matlab
replica hai; jab replica bol de "likh liya", sab bol dein, tab.

**Asli naam:** copy bhi likh de, tab likh di = `acks=all`, replica ne bol diya likh liya = in-sync replica ki haan
(`min.insync.replicas = 2`). Vasiyat ki copy = replica (har partition ki 3 copy, alag broker pe), admin gira to in-sync
replica leader ban jaati. 2 pakki copy na hon to likhna band: khabar khone se behtar thodi der rukna.

```mermaid
flowchart TB
    T["Ticket counter<br/>(producer)"]:::card
    L["Gate ka admin"]:::card
    subgraph VC["VASIYAT KI COPY<br/>(replica, acks=all)"]
        R1(["Copy 1: likh liya<br/>(replica)"]):::pill
        R2(["Copy 2: likh liya<br/>(replica)"]):::pill
    end
    OK["Sab bole likh liya,<br/>tab likh di (acks=all)"]:::good
    T --> L
    L --> R1
    L --> R2
    R1 --> OK
    R2 --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style VC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Checker register me likhne se pehle gira (pehle aaya? dekh lo)

Checker ne fan ka ticket punch karke seat pe baitha diya, par register me "ye fan ho gaya" likhne se pehle gir gaya.
Naya checker register dekhta, wahan abhi purana hi likha hai, to wahi fan dobara bhejega. To idempotency check kar le
ki ye pehle aaya hai ya nahi. Aa chuka to chhod do. Bas, samajh ja.

**Asli naam:** register me likhna = offset commit, wahi fan dobara = pehle kaam phir commit, to khabar khoti nahi par
kabhi dobara aati (at-least-once). Check kar le ki pehle aaya hai = idempotency (`eventId` se dobara wali khabar pakad
ke chhodna, Redis / DB me dekh ke). Ye padhne wale ka kaam hai, Kafka ka nahi.

**Maan lo worker / consumer ne order #501 ka SMS bhej diya, par bookmark (commit) khiskaane se pehle gir gaya:** naya worker / consumer wahi
message dobara uthata hai, Arpan ko do SMS nahi jaane chahiye. Pehli soch: parchi pe likh lo "Ravi ko 10,000 dene
hain", de diye to parchi pe DONE, aur paise dena + DONE likhna ek hi kaam bana do, ya dono ho ya koi nahi. Pench:
paise dena (SMS company) aur parchi (hamara DB) do alag jagah hain, ek jhatke me nahi ho sakte. SMS chala gaya aur
DONE likhne se pehle gira, ye beech ka pal kabhi nahi hatega, isliye dobara aana maan ke chalo. Aakhri: har message ki
ek pakki id bana do; wahi id dobara aaye to discard kar do, chahe naya worker / consumer laaye ya doosri SMS company se jaaye.

**Asli naam:** at-least-once, idempotent consumer (idempotency key = eventId / order id), wahi id SMS company ko bhi
bhejo taaki wo bhi dobara na bheje.

**Maan lo exactly once:** Kafka sirf Kafka se Kafka tak deta, SMS bahar ki cheez, isliye pakki id se dohra phenko.
**Asli naam:** EOS sirf Kafka ke andar, bahar at-least-once + dedup.

**Aur neeche (pehle kaam ya pehle bookmark):** Pehle bookmark phir kaam aur beech me gira to khabar kho gayi (at most once); pehle kaam phir bookmark to dobara aayegi (at least once). Khona nahi, isliye pehle kaam, dobara aaye to pakki id se phenk do.
**Asli naam:** at-most vs at-least once + idempotent consumer.

*Asli company:* Segment ne mobile retry se aaye duplicate event pe har event ki messageId ko partition key banaya (same id, same worker); worker disk pe (RocksDB) id dekh ke purani skip karta, aur input offset tabhi commit jab id disk pe pakki likh gayi (2017). Padh: https://www.twilio.com/en-us/blog/insights/exactly-once-delivery

```mermaid
flowchart TB
    C["Checker ne punch kiya,<br/>register se pehle gira<br/>(consumer, idempotency)"]:::bad
    N["Naya checker,<br/>wahi fan dobara<br/>(consumer)"]:::card
    subgraph PA["PEHLE AAYA? DEKH LO"]
        I{"Order #501 ki<br/>pakki id<br/>(idempotency)"}:::pill
    end
    X["Haan: chhodo<br/>(dobara SMS nahi)"]:::good
    Y["Nahi: punch<br/>(SMS bhejo)"]:::good
    C --> N
    N --> I
    I -- "pehle aaya" --> X
    I -- "naya" --> Y
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Ticket counter khabar bhejne se pehle gira (baap ki vasiyat)

Ticket dene wala (Order Service) gate tak khabar bhejne se pehle hi gir gaya. To yahan pe outbox: wo pehle kahin likh de ki haan, main ye daal
dunga. Kabhi koi mar bhi jaaye, to wo cheez ek jagah mil jaaye. Jaise real life me hota hai: baap marne se pehle apni
sampatti likh ke chala jaata hai, aur baad me vasiyat mil jaati hai.

**Asli naam:** pehle kahin likh de = outbox (hamare DB ki table; khabar order ke saath usi DB transaction me, server gire to bhi row bachi, `sent = false`), baap ki vasiyat, baad me
mil jaaye = relay outbox se utha ke `acks=all` se Kafka ko bhejta, phir `sent = true`. Relay ne dobara bhej di
to `eventId` pakad leta hai.

*Asli company:* PagerDuty ka poora Kafka gira (galti se har request pe naya producer ban raha tha). Outbox tha, isliye khabar bach gayi aur baad me publish hui (2025). Padh: https://www.pagerduty.com/eng/august-28-kafka-outages-what-happened-and-how-were-improving/

**Maan lo DB hi gir jaaye (outbox usi DB ki ek table hai):** outbox koi alag dabba nahi, DB gira to DB ki replica, outbox bhi usi me. **Asli naam:** outbox = DB ki table, DB ki replica.

**Maan lo service ke paas apna DB hai hi nahi, uska kaam bas event leke Kafka me daalna hai. Kafka 10 minute band, par event aate ja rahe:**

**Arpan:** Kahin na kahin to rakhna padega. Ek file me likh lo, Kafka wapas aaye to wahan se bhej do.

**Asli naam:** "file me likh lo" = local outbox, apni machine ki disk pe. Ek file me ek waqt ek hi likh sakta, bheed ho to kai file, hash se chuno. Nuksaan: wo disk gayi to us pe padi khabar bhi gayi.

*Asli company:* Zapier ne yahi kiya, ek machine pe 50 file, sabse bheed me 15,000 event har second. Baad me hata ke Kafka na le to khabar S3 me daali (2026). Padh: https://zapier.com/blog/lessons-from-using-outbox-pattern-at-scale

```mermaid
flowchart TB
    T["Ticket dene wala<br/>(Order Service)"]:::card
    subgraph VS["BAAP KI VASIYAT"]
        D[("DB: order + vasiyat 'main ye daal dunga'<br/>(outbox table, ek transaction)")]:::pill
    end
    R(["Baad me vasiyat mil jaaye<br/>(relay, alag program)"]):::pill
    K["Stadium gate<br/>(Kafka)"]:::good
    T --> D
    D --> R
    R --> K
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style VS fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. Galat ticket wala baar-baar ghus raha (bouncer + line se hata)

Ek fan ka ticket hi galat hai. Wo baar-baar gate pe ghusne ki koshish karta, har baar mana, aur peeche poori line
atki. Use line se hata, usko ghusne hi mat de: tu bahar, tu aayega hi nahi. Matlab mere paas ek aisi cheez ho jo use
gate pe hi rok de, andar hi na aane de. Matlab bouncer.

**Asli naam:** line se hata = DLQ (alag line `sms-dlq`: do-teen try ke baad wahan daalo, commit karo, agli khabar pe badho; DLQ pe alert, insaan theek
karke dobara chalaye), bouncer gate pe hi rok de = galat khabar
ko pehle hi rokna (validation: Order Service bhejne se pehle number aur format jaanch le).

**Maan lo Arpan ki "pay" khabar DLQ me gayi, peeche ki "cancel" chal gayi, order toota:** Cinema hall ka ticket checker: 3 logon ka group aaya (order, pay, cancel). Ek gadbad nikla to use jaane nahi dunga. Ya to teeno mat jao, ya pehla (order) chala gaya to baaki do (pay, cancel) abhi mat jao; jab wo theek ho jaaye to pay aur cancel ek saath dobara jaayenge. Isse order nahi tootega. Jaise ticket pe likha A1, A2, A3: A1 andar chala gaya, A2 ruk gaya, to A3 ko A2 ki seat pe nahi bhejunga. A2 jaayega to A3 jaayega, A2 cancel to A3 bhi ruka. Stadium me do saathi aaye, ek ki jeb me hathiyar nikla: dono bahar, ek nahi. Pehle PAY, phir CANCEL; PAY nahi hua to dono hi nahi, dono baad me line me.
**Asli naam:** "3 logon ka group" = ek order ki khabar (key = order id, wahi 3b wali, ek partition), "gadbad wala atka to baaki do bhi ruko" = us key ki aage ki khabar bhi park karo (DLQ + same key ki parking), theek hone pe order se dobara; baaki users chalte rahein. Kafka order ek partition ke andar pakka deta hai; yahan order humare consumer ne toda, jab pay ko DLQ bhej ke cancel pe aage badh gaya.

**Isi pe ek aur misaal (bhandara):** Ek-do baar dobara dekh liya, teesri baar bhi wahi to bouncer ko de do "dobara line me na dikhe". Bhandare jaisa: mohalle ke ladke baar-baar prasad lene aate, do-teen baar notice karunga, phir apne bande ko bulaunga.
**Asli naam:** backoff ke saath retry, phir DLQ.

*Asli company:* Uber ne baar-baar fail hone wali khabar pe main line nahi roki: khabar alag retry topic me daali aur offset commit kiya, har retry topic ka apna delay, aakhir me DLQ; DLQ wali khabar pehle retry topic me wapas daal ke dobara chalate (2018). Padh: https://www.uber.com/blog/reliable-reprocessing/

**Ek aur jawab (Arpan, 2-Dec round):** Koi line rok ke khada hai, baar-baar fail ho raha hai: bouncer use nikaale, DLQ me daal ke investigate karo.

```mermaid
flowchart TB
    F["Galat ticket wala fan<br/>(baar-baar ghusta)"]:::bad
    subgraph BN["BOUNCER (gate pe hi roko)"]
        B(["validation"]):::pill
    end
    K["Stadium gate<br/>(Kafka)"]:::card
    C["Checker<br/>(consumer)"]:::card
    D["Line se hata, tu bahar<br/>(DLQ)"]:::bad
    OK["Baaki line chalti rahi"]:::good
    F --> B
    B -- "sahi ticket" --> K
    K --> C
    C -- "andar galat nikla" --> D
    C --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. SMS counter 10 minute band, sab DLQ me ja rahe (pehle check, phir traffic divert)

Andar ka SMS counter 10 minute ke liye band. Jo fan wahan pahunchta hai sab fail, sab alag line (DLQ) me ja rahe.
Nahi, maan lo 10 minute kuch dikkat hai, wo 11ve minute khul sakta hai, to sab DLQ me nahi bhejunga. Pehle dekhunga
ki kya hai, kya waqai wo band hai, main check karunga. Aur ek service nahi, bahut saari services hain. Agar wo waqai
band hai to uska traffic kahin aur bhej dunga. Jaise aam road pe: mujhe kahin jaana hai, wo road band hai, to traffic
divert kar do.

**Asli naam:** sab DLQ me nahi, pehle check = circuit breaker (padhna roko, khabar topic me padi, commit nahi hua), check karunga kya waqai band = heartbeat / health
check, traffic divert = fallback (doosri SMS company). DLQ sirf us khabar ke liye jo akeli fail ho.

*Asli company:* Canva ne neeche wali service fail hone pe sab DLQ me nahi bheja: worker har message ka fail rate ginta, had se upar gaya to kam message uthata, theek hote hi wapas full speed; 32.5 ghante ki dikkat me DLQ me sirf 22 gaye (2026). Padh: https://www.canva.dev/blog/engineering/worker-backpressure-part-1-how-we-taught-our-queue-workers-to-slow-down/

*Asli company:* Zalando har 4xx ko kharab khabar maan leta tha. Gateway ka raasta galat tha, sahi khabar pe bhi 404 aaya, 26 minute achhi khabar DLQ me gayi. Fix: DLQ se dobara chalayi, aur achanak bahut 404 aaye to use "thodi der ki dikkat" maano (2026). Padh: https://engineering.zalando.com/posts/2026/12/fabric-event-streams.html

```mermaid
flowchart TB
    C["Checker<br/>(consumer)"]:::card
    subgraph PC["PEHLE CHECK: KYA WAQAI BAND?"]
        CB{"circuit breaker<br/>+ health check"}:::pill
    end
    S1["SMS counter 1<br/>(road band)"]:::bad
    S2(["Traffic divert:<br/>SMS counter 2<br/>(fallback)"]):::good
    C --> CB
    CB -. "band" .-> S1
    CB -- "doosri road" --> S2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 10. Koi 7 din peeche reh gaya (aur checker + alert)

Koi line me 7 din se zyada peeche reh gaya, aur gate ki 7 din purani list ka panna phaad diya jaata hai, to uski
khabar hamesha ke liye gayi. Wahan bheed bahut zyada hai, aur checker daalo wahan. Use itna peeche rehne hi mat do na,
wahan aisa karo taaki wo bheed 7 din tak peeche na rahe.

**Asli naam:** 7 din ka panna = retention, kitna peeche = consumer lag (gate ki aakhri khabar minus uska offset), aur
aur checker daalo = pehle checker (consumer) badhao, jitne gate utne tak; gate
bhar gaye tab gate (partition) bhi badhao, isliye shuru se zyada gate rakhe the. Itna peeche rehne hi mat do =
retention khatam hone se pehle lag pakadna. Gate badhao to hash badal ke order bigad sakta. Retention badhana bas waqt
kharidna hai.

**Maan lo wo dheere-dheere peeche ja raha, aaj 1 din, kal 2 din, 7 din hone se pehle kaise pata chalega:** alert laga
do. Wo peeche ja raha, alert aa gaya. Wo aise bolta: "abe ye bahut peeche hai, checker jaldi-jaldi kaam karo, itna
peeche kyun ja raha hai."
**Asli naam:** consumer lag alert (lag 1 ghante se zyada to alert).

*Asli company:* Datadog ne consumer lag offset ki ginti me nahi, time me naapa: consumer har offset commit ke saath khabar aane ka time bhi likhta, to seedha dikhta kitne minute / ghante peeche hai (2025). Padh: https://www.datadoghq.com/blog/engineering/streaming-platform-kafka-custom-abstractions.md

*Asli company:* Cloudflare me consumer atka tha par health check theek bata raha tha, kyunki wo sirf Kafka se connection dekhta. Fix: bookmark aage badh raha ya nahi, ye dekho; nahi badha to restart (2023). Padh: https://blog.cloudflare.com/intelligent-automatic-restarts-for-unhealthy-kafka-consumers/

**Doosri baat:** bookmark aage mat khiskao; retention se pehle khabar kahin aur daal do, ya retention badhao.
**Asli naam:** offset skip nahi, archive / alag topic, retention.ms.

**Aur neeche (10 checker par gate ek):** Ek gate pe 10 checker bekaar, gate bhi baanto, 10 gate, har gate pe ek checker, bahar admin sabko apne gate bheje.
**Asli naam:** ek group me ek partition ek consumer; 1 partition + 10 consumer = 9 khaali.

```mermaid
flowchart TB
    G["Line 7 din peeche<br/>(panna phatne wala,<br/>retention 7 din)"]:::bad
    subgraph AA["AUR CHECKER + ALERT"]
        C(["Aur checker daalo<br/>(checker badhao, jitne gate utne tak)"]):::pill
        A(["Alert: abe bahut peeche hai,<br/>jaldi karo<br/>(consumer lag alert)"]):::pill
    end
    OK["7 din se pehle pakda"]:::good
    G --> C
    G -. "1 din, 2 din..." .-> A
    C --> OK
    A --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    O(["Order Service"]):::pill --> DB[("DB + outbox")]:::card
    DB --> K["Kafka: topic = line, partition = gate<br/>acks=all, order id se gate"]:::pill
    K --> S["SMS room<br/>(consumer group)"]:::card
    K --> F["Fraud room"]:::card
    K --> A["Analytics room"]:::card
    S --> X(["offset · dedup ·<br/>DLQ · circuit breaker"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [KAFKA_HAND_NOTES.md](KAFKA_HAND_NOTES.md) · [Kafka concepts](kafka_concepts.md)

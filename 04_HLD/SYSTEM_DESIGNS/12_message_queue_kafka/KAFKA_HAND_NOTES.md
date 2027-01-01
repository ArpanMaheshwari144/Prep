# Kafka: hand notes (stadium)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Match ka din, stadium ke bahar bahut bheed. Gate pe admin / chowkidar line sambhalta hai (Kafka), andar checker ka kamra aur counter (SMS, Fraud), bahar ticket counter (Order Service).

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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

████████████████████████████████████████████████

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

**▸ Kafka khud kahan rehta, uska data kahan? (2-Dec)**

**Arpan:** Apache Kafka ek third party middleware hai, Postgres jaisa software: alag machines pe install karo (ya AWS ka banaya MSK lo), wahi Kafka ke server. Log file unhi machines ki disk pe ek file hai, har naya message aakhir me judta. Koi alag DB nahi, Kafka khud hi apna DB hai; copy doosri machine ki disk pe. Service seedha Kafka ko bhejti, beech me LB nahi.

*Technical me:* Kafka machines = brokers · disk pe append-only log (har partition ki apni file) · copy = replica doosre broker pe · producer seedha partition ke leader broker ko bhejta (LB nahi).

**Arpan (Kafka hai kya, 2-Dec):** Kafka ek register hai jisme bas likhte jao, pel ke likhte jao; jise jo chahiye wo apni jagah (offset) se le le. Arpan ka order hua, email bhejna, SMS bhejna, sab likha jaata, offset aage badhta. Kahin gadbad hui to offset peeche karke dobara chala lo (replay). Kafka ke andar LB nahi hota.

*Technical me:* distributed append-only log · consumer group apne offset se padhta · padhne se mitta nahi, isliye replay.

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

&nbsp;


████████████████████████████████████████████████

**1. Stadium ke bahar bahut bheed, sab ek saath andar ghusna chahte hain.**

**▸ Arpan ka jawab**

Kafka mere liye ek aisa banda hai jo bheed ko kaabu karta hai. Stadium ke bahar bahut bheed, sab ghus rahe. Ek admin ne bola: line banao, ek-ek karke jao, seat mili to baith jao. Bas ye hai Kafka mere liye: bheed ko rokne wala. Spike aaya, usne rok diya.

*Technical me:* "bheed ko kaabu karne wala" = Kafka (beech ki queue), "line banao, ek-ek karke jao" = khabar line me, padhne wale apni raftaar se (async), "spike aaya, rok diya" = spike / load sambhalna.
**▸ Arpan ki ek aur misaal (tube)**

**Arpan:** Ise tunnel samajh, ek tube samajh: tube me main idhar se kuch daal raha, wo producer. Wo jagah jahan line lag rahi, wo Kafka. Jo main udhar se nikaal lun, wo consumer, worker / consumer jo bhi kehna chaho.

**▸ Neeche gaye: seedha call karne me dikkat**

**Arpan:** Order Service khud SMS, Fraud, Analytics ko call kare aur sabka jawab aane tak ruke, to ek dheema to sab dheema, SMS ka Fraud se lena-dena nahi; isliye beech me line.

*Technical me:* sync fan-out = coupling, beech me queue se alag karo.

**▸ Maan lo pooche app ke andar hi async thread kyun nahi**

**Arpan:** Kaam disk pe rehna chahiye. Thread hai aur kuch gir gaya to thread sab kho dega, wo hum afford nahi kar sakte; email kisko gaya, kya gaya, kuch pata nahi lagega. Kafka apni cheez disk pe rakhta hai, aur consumer kahan tak hai, uska offset hai.

**▸ Maan lo pooche RabbitMQ jaisi aam queue kyun nahi**

**Arpan:** Server ki memory me list rakhi to restart pe saari khabar gaayab. RabbitMQ jaisi aam queue me ek ne khabar padhi aur wo line se hat jaayegi, jaise pehle cinema me ticket le ke line me lagte, gate wala ticket phaad deta taaki us ticket pe koi doosra na ghuse. Hamein aisa chahiye jisme khabar hate na, isliye Kafka: khabar disk pe, mitegi nahi; har service apna bookmark rakhti.

**▸ Maan lo pooche Kafka kab nahi chahiye**

**Arpan:** Jab jawab tumhe turant chahiye, jaise REST API.
**AWS pe:**

**Arpan:** Kafka AWS me hai to broker, copy sab AWS manage karega, hum nahi.

*Technical me:* producer -> topic -> consumer (tube), in-process async thread = crash pe kaam gaya (durable nahi), RabbitMQ = padha to hata (ticket phaad), Kafka = log disk pe + offset, turant jawab chahiye = sync REST, managed Kafka.

**Ek aur misaal (Arpan, 2-Dec round):** Kafka ek tube hai, beech ki line. Amazon pe order kiya to SMS, email, confirmation ke liye hum app pe baithe nahi rehte, wo peeche se aata rehta hai; wahi Kafka hai. Khabar khoye nahi, do baar na aaye (koshish). India-Pakistan ka match hai, lakhon log ek gate pe: Kafka ne bola, line lagao.

*Asli company:* Slack me job seedha Redis (memory) queue me jaate the; DB dheemi hui to Redis bhar gaya, na naya job daal sake na nikaal sake. Fix: aage Kafka (disk pe jama karta), aur ek relay Kafka se Redis me rate limit se bharta, zaroorat pe rok bhi de (2017). Padh: https://slack.engineering/scaling-slacks-job-queue/


████████████████████████████████████████████████

**2. Line me ek aadmi ruk gaya, peeche sab atak gaye. Wo line se nikal ke bahar chala gaya.**

**▸ Arpan ka jawab**

Maan le stadium me line hai, ek aadmi ruk gaya, wahin se peeche sab disturb ho gaye. Wo line se nikla, bahar chala gaya. Uski seat booked hai, wahi baithega, uski seat pe koi aur nahi baith sakta. To line dobara shuru kari, koi gum nahi hua, kuch dikkat nahi.

*Technical me:* "seat booked, wahi baithega" = offset (bookmark), "line dobara shuru, koi gum nahi" = restart ke baad wahin se padhna, khabar padhne se mit-ti nahi.

**▸ Maan lo Fraud me bug tha, 2 din galat kaam kiya.**

**Arpan:** Khabar 7 din disk pe padi rehti, bug theek karo, Fraud ka bookmark 2 din peeche karo, wo dobara padh lega; baaki ka apna bookmark, nayi service shuru se padh legi.

*Technical me:* retention ke andar offset reset (replay).

**Ek aur misaal (Arpan, 2-Dec round):** 42 andar chale gaye to bookmark 43 pe rehta hai (offset), aur har room ka apna bookmark.

**▸ Maan lo har kamre ka bookmark Kafka khud apne alag register me rakhta hai. Ek din safai me admin ne kuch brokers hata diye, gate ke register ki saari copy gayi, peeche reh gayi copy ko majboori me naya admin bana diya, aur bookmark wala register bhi toota. Inventory poochhta "mera bookmark kahan tha?", jawab aata hi nahi ya aisi jagah ka jo register me hai hi nahi; ghanton naya order nahi dikha.**

**Arpan (21-Dec scene-mock):** Pehli baat, ye cheez Kafka pe chhod rakhi, wahi galat hai. Ye to wahi baat hui ki security guard ko chaabi de rakhi thi aur guard hi chor nikla. Chaabi guard ko deni hi kyun, apne paas rakho: Kafka ke paas bhi rahe aur apne paas bhi. Kamre me ek main aadmi, ek MAIN REGISTER: last kitne gaye? 60, likh do; phir 200, 60 kaat ke 200; phir 500. Ab admin kisi ko bhi nikaale, poore kamre ko nikaal de, gaye kitne ye apne main register me likha hai, koi dikkat nahi.

*Technical me:* "main register apne paas" = consumer apna offset apne DB me bhi rakhe (external offset store), Kafka ke `__consumer_offsets` pe akela bharosa nahi; restart pe apne register se padh ke wahin se shuru (seek).

*Asli company:* Honeycomb me DR drill ke baad cleanup me brokers hate, kai partition bina leader, peeche wali copy leader bani aur offset peeche gaye; padhne wala offset ko apni progress maanta tha to atka, consumer offsets wala topic bhi toota (Dec 2025). Padh: https://www.honeycomb.io/blog/incident-report-exercises-cleanups-and-evacuations

*Asli company:* LinkedIn me ek bug ne mahine bhar purana bookmark utha diya, consumer ne purani khabar sab dobara chala di (2016). Padh: https://engineering.linkedin.com/blog/2016/05/kafkaesque-days-at-linkedin--part-1


████████████████████████████████████████████████

**3. Bheed itni ki ek admin se nahi sambhal rahi.**

**▸ Arpan ka jawab**

Bheed bahut hai, wo akela admin nahi sambhal pa raha, to inke liye aur gate khade karo. Har ek ke andar apni line. Yahi Kafka karta hai: broker, partition, aur unke andar line. Kaun kis gate pe jaaye, wahan hash aa gaya.

*Technical me:* "aur gate" = partition, "har gate ke andar apni line" = order sirf ek partition ke andar, "kaun kis gate pe, hash" = key ka hash se partition.

**▸ Maan lo bahar ka ticket counter (Order Service) har order ki do khabar bhejta hai, pehle "paid" phir "shipped". Order #A7 ke dono wo koi bhi khaali partition me daal deta: paid partition 2 me, shipped partition 5 me. Partition 5 ka consumer tez, shipped pehle chal gaya.**

**Arpan:** Alag-alag nahi bhej sakte. Key ke zariye ek hi partition me laayenge: A7 ki saari cheez ek partition me, A8 ki ek me. Main Kafka hoon: paid is line me ghusa, shipped us line me, shipped aage nikal gaya, paid peeche reh gaya, dikkat. Isliye ek key, ek tukda: A7, phir A8, phir A9. Tukde ke andar Kafka line follow karta hi hai: pehle paid phir shipped.

*Technical me:* "key ke zariye ek partition" = partition key (message key = order id), "tukde ke andar line" = order sirf ek partition ke andar.
**▸ Arpan ki ek aur misaal (exam hall)**

**Arpan:** Class me bachche kaise bhi baithe hon, par exam hall me aaye to fix seat: tera roll number yahan, tera wahan. Cinema ke bahar bheed kaise bhi, andar ek ke baad ek. Kafka ka matlab hi line lagana; partition ke andar order wo follow karega hi.

**Ek aur misaal (Arpan, 2-Dec round):** ek line bahut lambi ho to 10 gate kholo, bheed baant do (partition). Bahar koi kisi bhi gate se aaye, wahan order nahi; par line me lagte hi order tay ho jaata hai. Jaise classroom: bachche kisi bhi darwaze se aayein, prayer me roll number se hi lagte hain; Kafka bhi partition ke andar order rakhta hai, bahar se use lena-dena nahi. Arpan ka pay ek gate pe gaya aur cancel doosre pe, aur pehle cancel chala phir pay, to dikkat: key laga do, Arpan ki saari khabar ek hi partition me jaayegi, Priya ki doosre me.

**▸ Maan lo baad me gate 10 se 20 karne pade.**

**Arpan:** Ginti badalte hi hash badalta, A7 ki khabar doosre gate pe, thodi der order toot sakta; isliye shuru me hi zaroorat se zyada gate.

*Technical me:* partition badle to keys doosri jagah, isliye pehle se zyada partition.

**▸ Maan lo ek key ki khabar bahut garam (jaise ek bada seller, uske dher order)**

**Arpan:** Key me number jod deta hoon, jaise user 9 ya 4, to wo alag tukde pe chala jaata. Keemat ye ki us user ka poora order nahi bachta, bas har tukde ke andar bachta.

*Technical me:* "fix seat" = partition ke andar order guaranteed, "key me number jodo" = key salting (hot key ko kai partition me baanto), keemat = us key ka global order toota.


████████████████████████████████████████████████

**4. Gate ke andar 3 ticket checker, teeno har fan ka ticket punch kar rahe. Har ticket 3 baar punch, line teen guna dheemi.**

**▸ Arpan ka jawab**

3 baar punch ho gaya hai. To aise kar de, un saalon ko mila de, ek bana de, ek kamre me hi baitha de. Is kamre me 3 baithe hain, koi bhi aaye, bas in 3 me se ek pe bhej. Jisne punch kar diya, baaki 2 usko dekhe hi nahi.

*Technical me:* "ek kamre me baitha de, ek bana de" = consumer group, "3 me se ek pe bhej" = ek partition group me ek hi consumer ko, "baaki 2 dekhe hi nahi" = group me ek khabar ek hi checker ke paas (par commit se pehle gira to dobara aa sakti, [kadam 6](12_message_queue_kafka.md#6-checker-register-me-likhne-se-pehle-gira-pehle-aaya-dekh-lo)).

**▸ Maan lo har fan ki talaashi bhi honi hai, 2 security wale aaye. Unhe bhi checker ke kamre me bitha diya to "sirf ek ke paas" wala niyam unpe bhi lagega, talaashi chhoot jaayegi.**

**Arpan:** To alag baitha do. Matlab pehle ticket checker ka room, phir security ka room. Ek ko paar karo, phir doosre room me jao.

*Technical me:* "alag room" = alag consumer group. "pehle ticket checker ka room, phir security ka room" = checker jo paas kare use nayi line me daale (naya topic: ticket_ok), security group usi nayi line se padhe, kyunki talaashi ticket ke baad hi. Agar talaashi ka ticket se lena-dena na hota, to dono group seedha ek hi line se, apni-apni copy aur apni raftaar se padhte, ek dheema to doosra nahi rukta.

**▸ Maan lo checker ke room me scanner hang, 10 minute sab atke.**

**Arpan:** Ticket check zaroori hai, bina ticket talaashi kyun lun, wahin se nikaal dunga. Order maintain karna hai, jaise pehle order phir pay. Scanner atka to ek mat rakho, copy bana ke rakho: 2-3 scanner ek hi room me. Ek kharab to doosre se traffic chalta rahega.

*Technical me:* "2-3 scanner / room" = group me zyada consumer (ek gira to uske partition baaki me bant jaate, rebalance); "pehle ticket phir talaashi" = do topic ki chain (ticket_ok).


████████████████████████████████████████████████

**5. Admin ne ticket counter ko "likh di" bol diya, phir wo gira, aur uski jagah lene wale ke paas aakhri kuch logon ki list hi nahi thi. Arpan ki vasiyat me: baap ne vasiyat ek hi copy me likhi, ghar walon ko bol diya "likh di", phir wo copy jal gayi. "Likh di" kab bolna tha?**

**▸ Arpan ka jawab**

Bhai "likh di" tab bolna jab uski ek aur copy bane aur wo bhi likh de. Matlab replica hai; jab replica bol de "likh liya", sab bol dein, tab. Ye raha connection.

*Technical me:* "copy bhi likh de, tab likh di" = acks=all, "replica ne bol diya likh liya" = in-sync replica ki haan (min.insync.replicas = 2). Dono copy gir jaayein aur sirf leader bache: min.insync.replicas = 2 ho to Kafka likhna mana kar deta (khabar khone se behtar rukna), 1 ho to leader akela likh leta.


████████████████████████████████████████████████

**6. Checker ne fan ko seat pe baitha diya (ticket punch), par register me likhne se pehle gir gaya. Naya checker wahi fan dobara bhejega.**

**▸ Arpan ka jawab**

Idempotency check kar le ki wo pehle aaya hai ya nahi. Bas, samajh ja.

*Technical me:* "check kar le ki pehle aaya hai" = idempotency (eventId se dobara wali khabar pakad ke chhodna).

**▸ Maan lo worker / consumer ne Arpan ke order #501 ka SMS bhej diya, par bookmark (commit) aage khiskaane se pehle gir gaya. Naya worker / consumer wahi message dobara uthata hai, Arpan ko do SMS nahi jaane chahiye.**

**Arpan (pehli soch):** Parchi pe likh lo "Ravi ko 10,000 dene hain", de diye to parchi pe DONE, aur paise dena + DONE likhna ek hi kaam bana do, ya dono ho ya koi nahi.
Pench: paise dena (SMS company) aur parchi (hamara DB) do alag jagah hain, ek jhatke me nahi ho sakte. SMS chala gaya aur DONE likhne se pehle gira, ye beech ka pal kabhi nahi hatega. Is pal ko rok nahi sakte, isliye dobara aana maan ke chalo.

**Arpan (aakhri):** Har message ki ek pakki id bana do. Is id se ek SMS chala gaya; wahi id dobara aaye to discard kar do, chahe naya worker / consumer laaye ya doosri SMS company se jaaye.

*Technical me:* parchi = DB me ye ho gaya ka record · "rok nahi sakte, dobara aayega hi" = Kafka at-least-once, "pakki id, dobara aaye to discard" = idempotent consumer (idempotency key, eventId / order id se), wahi id SMS company ko bhi bhejo taaki wo bhi dobara na bheje.

**▸ Neeche gaye: pehle kaam ya pehle bookmark**

**Arpan:** Pehle bookmark phir kaam aur beech me gira to khabar kho gayi (at most once); pehle kaam phir bookmark to dobara aayegi (at least once). Khona nahi, isliye pehle kaam, dobara aaye to pakki id se phenk do.

*Technical me:* at-most vs at-least once + idempotent consumer.

**▸ Maan lo pooche exactly once kyun nahi**

**Arpan:** Exactly once main scope ke bahar rakhta hoon; Kafka exactly once sirf Kafka se Kafka tak deta, SMS bahar ki cheez hai.

*Technical me:* Kafka EOS = sirf Kafka ke andar (read-process-write), bahar ka SMS = at-least-once + pakki id se dohra phenko.

*Asli company:* Segment ne mobile retry se aaye duplicate event pe har event ki messageId ko partition key banaya (same id, same worker); worker disk pe (RocksDB) id dekh ke purani skip karta, aur input offset tabhi commit jab id disk pe pakki likh gayi (2017). Padh: https://www.twilio.com/en-us/blog/insights/exactly-once-delivery


████████████████████████████████████████████████

**7. Ticket dene wala (Order Service) gate tak khabar bhejne se pehle hi gir gaya.**

**▸ Arpan ka jawab**

Yahan pe outbox. Matlab wo pehle kahin likh de ki haan, main ye daal dunga. Kabhi koi mar bhi jaaye, to wo cheez ek jagah mil jaaye. Jaise real life me hota hai: baap marne se pehle apni sampatti likh ke chala jaata hai.

*Technical me:* "pehle kahin likh de" = outbox (hamare DB ki table; khabar order ke saath usi DB transaction me, server gire to bhi row bachi), "baap ki vasiyat, baad me mil jaaye" = relay outbox se utha ke Kafka ko bhejta hai.

*Asli company:* PagerDuty ka poora Kafka gira (galti se har request pe naya producer ban raha tha). Outbox tha, isliye khabar bach gayi aur baad me publish hui (2025). Padh: https://www.pagerduty.com/eng/august-28-kafka-outages-what-happened-and-how-were-improving/

**▸ Maan lo DB hi gir jaaye (outbox usi DB ki ek table hai)**

**Arpan:** Kafka ko khabar bhejne ke beech me hum gir gaye, to koi dikkat nahi, khabar outbox me likhi padi hai. Outbox koi alag dabba nahi, DB ki ek table hai. DB hi gir jaaye to DB ki replica hai, wahan se chal jaayega. Yahi hai kahani.

*Technical me:* outbox = DB ki table, alag dabba nahi; DB gira to DB ki replica (outbox bhi usi me); relay gire to dobara uthata.

**▸ Maan lo service ke paas apna DB hai hi nahi, uska kaam bas event leke Kafka me daalna hai. Kafka 10 minute band, par event aate ja rahe.**

**Arpan:** Kahin na kahin to rakhna padega. Ek file me likh lo, Kafka wapas aaye to wahan se bhej do.

*Technical me:* "file me likh lo" = local outbox, apni machine ki disk pe. Ek file me ek waqt ek hi likh sakta, bheed ho to kai file, hash se chuno. Nuksaan: wo disk gayi to us pe padi khabar bhi gayi.

*Asli company:* Zapier ne yahi kiya, ek machine pe 50 file, sabse bheed me 15,000 event har second. Baad me hata ke Kafka na le to khabar S3 me daali (2026). Padh: https://zapier.com/blog/lessons-from-using-outbox-pattern-at-scale


████████████████████████████████████████████████

**8. Ek fan ka ticket hi galat hai. Wo baar-baar gate pe ghusne ki koshish karta, har baar mana, aur peeche poori line atki.**

**▸ Arpan ka jawab**

Use line se hata, usko ghusne hi mat de. Tu bahar, tu aayega hi nahi. Matlab mere paas ek aisi cheez ho jo uske gate pe hi rok de, andar hi na aane de. Matlab bouncer, hahaha.

*Technical me:* "line se hata" = DLQ (alag line, baaki line chale), "bouncer gate pe hi rok de" = galat khabar ko pehle hi rokna (validation).

**▸ Arpan ki ek aur misaal (bhandara)**

**Arpan:** Ek-do baar dobara dekh liya, teesri baar bhi wahi to bouncer ko de do "dobara line me na dikhe". Bhandare jaisa: mohalle ke ladke baar-baar prasad lene aate, do-teen baar notice karunga, phir apne bande ko bulaunga.

*Technical me:* backoff ke saath retry, phir DLQ.

*Asli company:* Uber ne baar-baar fail hone wali khabar pe main line nahi roki: khabar alag retry topic me daali aur offset commit kiya, har retry topic ka apna delay, aakhir me DLQ; DLQ wali khabar pehle retry topic me wapas daal ke dobara chalate (2018). Padh: https://www.uber.com/blog/reliable-reprocessing/

**Ek aur jawab (Arpan, 2-Dec round):** Koi line rok ke khada hai, baar-baar fail ho raha hai: bouncer use nikaale, DLQ me daal ke investigate karo.

**▸ Maan lo Arpan ki "pay" khabar DLQ me gayi, peeche ki "cancel" chal gayi, order toota.**

**Arpan:** Cinema hall ka ticket checker: 3 logon ka group aaya (order, pay, cancel). Ek gadbad nikla to use jaane nahi dunga.

Ya to teeno mat jao, ya pehla (order) chala gaya to baaki do (pay, cancel) abhi mat jao; jab wo theek ho jaaye to pay aur cancel ek saath dobara jaayenge. Isse order nahi tootega.

Jaise ticket pe likha A1, A2, A3: A1 andar chala gaya, A2 ruk gaya, to A3 ko A2 ki seat pe nahi bhejunga. A2 jaayega to A3 jaayega, A2 cancel to A3 bhi ruka.

Stadium me do saathi aaye, ek ki jeb me hathiyar nikla: dono bahar, ek nahi. Pehle PAY, phir CANCEL; PAY nahi hua to dono hi nahi, dono baad me line me.

*Technical me:* "3 logon ka group" = ek order ki khabar (key = order id, wahi 3b wali, ek partition), "gadbad wala atka to baaki do bhi ruko" = us key ki aage ki khabar bhi park karo (DLQ + same key ki parking), theek hone pe order se dobara; baaki users chalte rahein. Kafka order ek partition ke andar pakka deta hai; yahan order humare consumer ne toda, jab pay ko DLQ bhej ke cancel pe aage badh gaya.


████████████████████████████████████████████████

**9. Andar ka SMS counter 10 minute ke liye band. Jo fan wahan pahunchta hai sab fail, sab alag line (DLQ) me ja rahe.**

**▸ Arpan ka jawab**

Nahi, maan lo 10 minute kuch dikkat hai, wo 11ve minute khul sakta hai. Sab DLQ me nahi bhejunga. Pehle dekhunga ki kya hai, kya waqai wo band hai, main check karunga. Aur ek service nahi, bahut saari services hain. Agar wo waqai band hai to uska traffic kahin aur bhej dunga. Jaise aam road pe: mujhe kahin jaana hai, wo road band hai, to traffic divert kar do.

*Technical me:* "sab DLQ me nahi, pehle check" = circuit breaker, "check karunga kya waqai band" = heartbeat / health check, "traffic divert" = fallback (doosri SMS company).

*Asli company:* Canva ne neeche wali service fail hone pe sab DLQ me nahi bheja: worker har message ka fail rate ginta, had se upar gaya to kam message uthata, theek hote hi wapas full speed; 32.5 ghante ki dikkat me DLQ me sirf 22 gaye (2026). Padh: https://www.canva.dev/blog/engineering/worker-backpressure-part-1-how-we-taught-our-queue-workers-to-slow-down/

*Asli company:* Zalando har 4xx ko kharab khabar maan leta tha. Gateway ka raasta galat tha, sahi khabar pe bhi 404 aaya, 26 minute achhi khabar DLQ me gayi. Fix: DLQ se dobara chalayi, aur achanak bahut 404 aaye to use "thodi der ki dikkat" maano (2026). Padh: https://engineering.zalando.com/posts/2026/12/fabric-event-streams.html


████████████████████████████████████████████████

**10. Koi line me 7 din se zyada peeche reh gaya, aur gate ki 7 din purani list ka panna phaad diya jaata hai.**

**▸ Arpan ka jawab**

Wahan bheed bahut zyada hai, aur checker daalo wahan. Use itna peeche rehne hi mat do na, wahan aisa karo taaki wo bheed 7 din tak peeche na rahe.

*Technical me:* "aur checker daalo" = pehle checker (consumer) badhao, jitne gate utne tak; gate bhar gaye tab gate (partition) bhi badhao, isliye shuru se zyada gate rakhe the, "itna peeche rehne hi mat do" = retention khatam hone se pehle lag pakadna.

**▸ Neeche gaye: 10 checker par gate ek**

**Arpan:** Ek gate pe 10 checker bekaar, gate bhi baanto, 10 gate, har gate pe ek checker, bahar admin sabko apne gate bheje.

*Technical me:* ek group me ek partition ek consumer; 1 partition + 10 consumer = 9 khaali.

**▸ Maan lo wo dheere-dheere peeche ja raha: aaj 1 din, kal 2 din. 7 din hone se pehle kaise pata chalega?**

**Arpan:** Alert laga do. Wo peeche ja raha, alert aa gaya. Wo aise bolta: "abe ye bahut peeche hai, checker jaldi-jaldi kaam karo, itna peeche kyun ja raha hai."

*Technical me:* "alert laga do" = consumer lag alert.

*Asli company:* Datadog ne consumer lag offset ki ginti me nahi, time me naapa: consumer har offset commit ke saath khabar aane ka time bhi likhta, to seedha dikhta kitne minute / ghante peeche hai (2025). Padh: https://www.datadoghq.com/blog/engineering/streaming-platform-kafka-custom-abstractions.md

*Asli company:* Cloudflare me consumer atka tha par health check theek bata raha tha, kyunki wo sirf Kafka se connection dekhta. Fix: bookmark aage badh raha ya nahi, ye dekho; nahi badha to restart (2023). Padh: https://blog.cloudflare.com/intelligent-automatic-restarts-for-unhealthy-kafka-consumers/

**▸ Maan lo alert ke baad bhi peeche hi rahe**

**Arpan:** Fraud service 7 din peeche chal rahi, kal 8, parson 9. Hum aisa thodi karenge ki bookmark aage badha do, "ab tu na padh"; khabar to use padhwani hi hai, Kafka ka matlab wahi hai. To retention se pehle us khabar ko kahin aur daal do, wo wahan se padh legi apne hisaab se, baaki service pe asar nahi; ya retention 7 din se badha do.

*Technical me:* "bookmark aage mat khiskao" = offset skip nahi (data loss), "kahin aur daal do" = archive / alag topic (S3 sink), "retention badha do" = retention.ms.

&nbsp;

Poora design = [12_message_queue_kafka.md](12_message_queue_kafka.md)

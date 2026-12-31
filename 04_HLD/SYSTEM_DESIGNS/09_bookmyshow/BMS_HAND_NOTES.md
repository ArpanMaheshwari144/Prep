# BookMyShow: hand notes (do counter, ek seat)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan BookMyShow pe Avengers ke pehle show ki seat D5 book kar raha hai. Arpan ki misaal: cinema ke do counter ek hi seat bech rahe, aur ek-doosre ko pata nahi.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

```
   +-----------------+                                  +------+     +---------------------+     +-------------------+
   | User            | -------------------------------> |  LB  | --> | Kai counter         | --> | Redis + replica   |
   | seat book karna |                                  +------+     | (app server)        |     +-------------------+
   +-----------------+                                               +---------------------+
                                                                        |            |
                                                              seat map dekhna|            | seat chuni (WHERE FREE)
                                                                             v            v
                                                   +-------------------+   +-----------------------------+
                                                   | Read replica      |   | DB                          |
                                                   | (dekhne wale      |   | parchi = hold, 5 min        |
                                                   |  bahut)           |   | Pay dabaya: PAYMENT_PENDING |
                                                   +-------------------+   +-----------------------------+
                                                                                          |
                                                                                          v
                                                                     +------------------------------------+
                                                                     | PSP (Razorpay)                     |
                                                                     | ghadi ~1 min, chhotu poochhe +     |
                                                                     | webhook                            |
                                                                     +------------------------------------+
                                                                          |                         |
                                                                   SUCCESS|                         | der se kata / fail
                                                                          v                         v
                                                      +------------------------------+   +---------------------------+
                                                      | DB: SUCCESS + outbox         |   | REFUND_PENDING            |
                                                      | (ek saath) -> Ticket service |   | raat ki job -> REFUNDED   |
                                                      +------------------------------+   +---------------------------+
saath me:
  · read replica = dekhne wale bahut, likhne wale kam
  · seat chuni = dekhna + rokna ek query (WHERE FREE), parchi = hold, 5 min umar
  · Pay dabaya = parchi pe PAYMENT_PENDING, umar ruki
  · PSP ~1 min ghadi (30-55 sec + buffer), chhotu status poochhe + webhook
  · SUCCESS = DB me SUCCESS + "ticket banao" ek saath (outbox) --> ticket service
  · der se kata / fail = REFUND_PENDING --> raat ki job --> refund API --> pakke event pe REFUNDED

 1   do log ek saath D5                            ->  dekhna + rokna ek query (UPDATE WHERE FREE, hold)
 1b  DB kaunsa                                     ->  SQL (Postgres / MySQL): ek seat do ko nahi, C > A
 1c  family D5 D6 D7, beech me D7 gayi             ->  teeno ek transaction, ek booking id; ek na mile to rollback
 1d  seat map 1 ghanta khula, D5 bik gayi          ->  design nahi toota: "already booked" / refresh (sirf UI)
 2   parchi laga ke chai peene gaya                ->  parchi ki umar 5 min (hold_until), phir seat FREE
 2b  5 min hi kyun                                 ->  GPay se pay me itna lagta; BMS ka countdown
 2c  umar Redis TTL me kyun nahi                   ->  DB column (ek sach); Redis = ek aur system sambhalo, baad me
 3   parchi phaadne wala chhutti pe                ->  backup job / umar query me hi (FREE ya hold_until nikla)
 4   10 baje 10 lakh log, seat 50 hazaar           ->  server + read replica + line me lagao (virtual queue, token)
 4b  bheed ek saath aaye hi kyun                   ->  mahina pehle booking / pre-download khol do
 4c  bahut log sirf seat dekhte                    ->  seat map Redis se + sync job; faisla hamesha SQL query
 5   token 10 min, parchi bachi                    ->  do ghadi: token = gate, parchi = seat
 5b  9:59 pe seat chuni, 1 min hi mila             ->  4-5 min grace (hold ki apni umar, token se nahi kat-ti)
 6a  Pay 4:30, umar 5:00, PSP jawab 5:20           ->  seat Arpan ki: PAYMENT_PENDING pe umar nahi kat-ti
 6a2 network glitch, Pay do baar                   ->  client ki key (idempotency key), dobara aaye to purana jawab
 6b  PSP chup                                      ->  ~1 min ghadi (30-55 sec + buffer), phir FAILED; seat HELD
 6b2 1 min ho gaya, jawab nahi                     ->  popup: Haan = PSP-2 ka QR, Naa = seat turant khali (EXPIRED)
 6b3 fail ke baad seat kitni der                   ->  sirf popup ka time 1-2 min (Amazon cart), umar nahi badhate
 6b4 seedha doosre PSP pe kyun nahi                ->  paisa do baar kat sakta: pehla FAILED, der se kata to refund
 6c  back daba diya, baad me paisa kata            ->  poll + webhook; der se kata = REFUND_PENDING + refund API
 6c2 kitni der baad kat-ta, pata kaise             ->  "kitni der baad kata" likh lo (late debit, roz ka pattern)
 6c3 GPay ka apna gola, user ne app band kiya      ->  popup hamesha (backend app nahi dekhta); popup timer = seat umar
 6c4 paisa 1 ghante baad kata, user app me nahi    ->  DB me likho, Razorpay se refund; agli baar app khole tab batao
 6d  SUCCESS likha, ticket se pehle server gira    ->  SUCCESS + parchi ek saath (outbox, DB table) + relay
 6d2 payment, ticket do alag service               ->  beech me DB: ticket PENDING row, ticket service padh ke banaye
 6e  bank ne 12 min lagaye, seat Priya ko          ->  payment SUCCESS + booking FAILED: REFUND_PENDING, raat ki job
 6f  purana PENDING ne SUCCESS kaata               ->  likhne se pehle DB dekho (conditional update); DB se sync job
 6f2 PENDING aur SUCCESS ulte order me (15-Nov)     ->  har khabar pe number, 2 ruke jab tak 1 (sequence number)
 6f3 Razorpay PENDING bhejta hi nahi (1-Dec)       ->  PENDING hamara; PSP se sirf SUCCESS / FAILED (webhook / poll)
 6g  "refund shuru" ko "ho gaya" likha             ->  pakke jawab pe hi REFUNDED + stuck refund job (5 din)
 6g2 refund ke do event                            ->  "shuru" = REFUND_PENDING, "poora" = REFUNDED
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

BMS pe chala ke:
```
FR   seat dekho · khaali ho to book karo · pay karo
NFR  S  advance booking, 10 baje ~10 lakh log ek saath
     C  do log ek seat na le sakein · kata to seat, seat nahi to refund pakka
     CAP  C > A: ek seat do ko dene se behtar "thodi der baad try karo"
     L  paisa kata ho ya PSP chup ho, user ko saaf jawab jaldi (faltu ghoomta gola nahi)
     refund kab pahunche = PSP / bank ke haath, NFR nahi
```

Pehle sawaal: scope sirf seat dekho / roko / pay / ticket? (city-wise show, recommendation, review, concert baaki interviewer maange to) · seat kitni der HELD? (hamara 5 min; pay nahi to chhoot jaati, kadam 2, 3) · PSP (Razorpay jaisa) ka timeout kitna? (~1 min me na ho to FAILED + popup, kadam 6b; baad me kata to refund, 6e)

```
Numbers sirf jahan faisla badle: advance booking 10 baje ~10 lakh log ek saath, itna hi bahut
        -> line + padhne wali copy (kadam 4)
Shard   nahi: shard ki keemat badi hai, companiyan 10 baar sochti hain. Bada ho to pehle partition + index
```

**▸ Arpan ne round me aise bola**

NFR wo jo hum engineer ki tarah dekhte: Redis, replica, kai server, load balancer, kuch atke nahi; koi line me aaya aur bahut der khada raha, uski parchi khatam ho gayi aur bina pay kiye chala gaya, 8 minute khade rehne ka fayda hi nahi hua, aisa na ho.

Paisa lautana PSP ka kaam hai; hamara kaam bas refund maangna aur DB me hisaab rakhna (REFUND_PENDING, pakka jawab pe REFUNDED).

**Shard pe:** BookMyShow me shard nahi, partition kar do. Shard ki ek keemat hai, shard karna matlab apni aisi-taisi karwana. AWS jaise bahut bade platform, ya bank jo sab jagah faila hai, wahan shard keh sakte. BookMyShow India me bahut bada bhi ho to partition kar lo, thoda indexing laga do. Shard bahut alag duniya hai; hum aise hi bol dete "shard kar do", par companiyan 10 baar sochti hain.

*Technical me:* parchi = seat ka hold · "pehle partition" = ek hi DB ke andar table partitioning (jaise show date se), "indexing" = sahi index, "shard ki keemat" = cross-shard transaction, rebalancing, ops ka bojh; shard aakhri raasta.

**FR dobara, chain dekh ke:** FR wo jo BookMyShow asal me karta hai. Chain me har baar seat dekhna, rokna, pay karna, book karna hi ho raha. To FR ke liye dikkat dekhne ki zaroorat nahi: seat dekho, seat hai to book karo, book kiya to paise kaato, paise kate to seat do, bas.

```
API     (Arpan: "teen API bahut hai, aur kuch to hai nahi")
        GET  seat map   -> poori seat mapping lo (kaun khaali, kaun bhari)          (FR 1)
        POST seat book  -> kaunsi seat book ki (seat roko, parchi lagi)             (FR 2)
        POST payment    -> paisa kaato (PSP), kata to seat do                       (FR 3)
```

**▸ Arpan (API)**

API me kya hai bhai: seat book karenge, payment karenge, get karenge. Ek POST seat ki, ki haan bhai kaunsi seat book kari. GET poori seat mapping lene ke liye. Aur payment ka ek POST. Teen API bahut hai isme, aur kuch to hai nahi.

*Technical me:* GET seat map = read (padhne wali copy se), POST seat book = hold (dekhna + rokna ek query), POST payment = PSP ko bhejo, PAYMENT_PENDING.

&nbsp;


████████████████████████████████████████████████

**1. Arpan ne D5 chuni aur "book" dabaya. Usi second ek aur ladke ne bhi D5 pe book dabaya. Dono ke app ne seat khaali dekhi, aur dono ko "seat mil gayi" aa gaya.**

**▸ Arpan ka jawab**

Seat dekhna aur seat book karna, ise ek saath rakh, alag-alag mat rakh. Maan le do counter hain, main is counter pe, doosra us counter pe, aur andar ek hi seat bachi.

Dono counter ko nahi pata ki doosra bhi wahi seat bech raha. Maine kaha "ek seat chahiye, lo mere paise".

Mere counter wale ne jaake seat pe ek parchi rakh di: "ye Arpan ki seat hai, Arpan iska payment karega, ye Arpan ko milegi, kisi aur ko nahi." Doosra counter wala dekhega: "achha, yahan Arpan ki parchi lagi hai, ise main bech nahi sakta. Tu ja bhai, seat book ho gayi."

*Technical me:* counter = hamara server · "ek saath rakh, alag mat" = dekhna aur rokna ek hi query (UPDATE ... WHERE seat FREE), "seat pe parchi" = hold, "doosra parchi dekh ke mana" = doosre ko 0 row, "seat chali gayi".
**DB kaunsa:**

**Arpan:** Atomic update: check plus book ek hi update me, WHERE me "seat available hai" to hi book. Do log ek saath aaye to DB us row pe taala lagata, ek ki update hoti, doosre ko seat FREE milti hi nahi, to atomic apne aap. Isse baat uthi ki SQL database lenge, NoSQL nahi: yahan consistency chahiye over availability, consistency bahut zyada chahiye, kyunki ek seat do logon ko nahi ja sakti.

*Technical me:* atomic conditional UPDATE, consistency > availability = SQL (Postgres / MySQL).

**▸ Maan lo Arpan ko family ke saath D5, D6, D7 teeno chahiye; counter wale ne D5, D6 pe parchi lagayi, D7 tak pahuncha to usi second doosre counter wale ne D7 pe Priya ki parchi laga di.**

**Arpan:** Ye almost same hai. D5 D6 D7 ka kaam ek saath hi hoga, alag-alag nahi: dekhna aur rokna teeno ka ek hi baar, beech me koi nahi aa sakta. Agar teeno available hain tabhi book karo.

Maan lo mujhe D1 se D10 poora block chahiye, to main beech me khada hoke bolunga "sab sun lo, D1 se D10 meri", ek parchi pe likh dunga aur sab counter wale usi parchi se padhenge.

Jaise ek chhotu board leke khada ho gaya: "D1 se D10 book hai, ise koi book nahi karega".

*Technical me:* chhotu ka board = ek booking id saari seat pe, counter = server · "teeno ek saath, beech me koi nahi" = ek transaction (all-or-nothing, UPDATE ... WHERE seat IN (...) AND FREE; ek bhi na mili to rollback, kisi pe parchi nahi), "ek parchi poore block ki" = ek booking id ke neeche saari seat.

**▸ Maan lo Arpan seat map khol ke 1 ghanta baitha raha, aate waqt poora hall khaali tha, is beech peeche se koi aaya aur D5 book karke le gaya**

**Arpan:** Isme koi design nahi toot raha: na LB ka dabba, na Redis, kuch nahi. Ye sabko Redis me daal ke live dikhana, iska koi matlab nahi. Seat tab tak hold, jab tak pay nahi hua; pay karte jao, seat lete jao.

Main 1 ghante khol ke baitha to kya poora hall waisa hi rahega? Seat book hoti rahengi. App back karke dobara aaunga to pata lagega 10 seat book ho gayi.

Ya to "ye seat book ho chuki" dikha do, ya front end pe "seat map badal gaya, refresh karo" ka button. Ye user ki baat hai, hamari dikkat nahi; hamari dikkat tab jab pay na ho, ya 10 seat thi aur 5 hi dikh rahi.

*Technical me:* purana seat map = sirf UI ("already booked" / refresh), design nahi badalta; asli roka = kadam 1 ka "dekhna + rokna ek query".


████████████████████████████████████████████████

**2. Arpan ne D5 pe parchi laga di, phir pay kiye bina phone rakh ke chai peene chala gaya, kabhi wapas nahi aaya. D5 pe hamesha ke liye Arpan ki parchi, koi aur le hi nahi sakta.**

**▸ Arpan ka jawab**

Parchi ko thodi der ke liye wahin rehne de. Counter wala dekh raha: "ye payment kar raha, chal main 5 minute tak dekhta hoon. Aa gaya to theek, nahi to hata dunga yahan se." Usne 5 minute intezaar kiya, Arpan nahi aaya, to parchi phaad ke phenk di. Seat agle ke liye.

*Technical me:* counter wala = hamara server · "5 minute tak dekhta hoon" = hold expiry (hold_until), "parchi phaad ke phenk di, seat agle ke liye" = hold hata ke seat wapas FREE.

**▸ Neeche gaye: 5 minute hi kyun**

**Arpan:** 5 minute isliye kyunki GPay se pay karne me itna waqt lagta; aur BMS sach me aisa karta, ek baar maine timer me pay nahi kiya to seat chali gayi.

*Technical me:* hold ki umar = aam pay ka waqt; BMS countdown = hold_until.

**▸ Maan lo pooche parchi ki umar Redis TTL me kyun nahi**

**Arpan:** Main yahan DB column zyada prefer karta hoon. Redis abhi is waqt system me lagana thoda early stage hai, kyunki ye DB column se bhi manage ho sakta. Redis lagaya to ek aur system maintain karna padega; kisi din Redis gira to un keys ka kya hoga, stampede / avalanche wali dikkat, replica bhi chahiye. DB column se abhi itni dikkat nahi.

*Technical me:* hold_until DB column (ek hi sach, ek system), Redis = aur ek cheez sambhalni (failover, replica); zaroorat pe baad me.


████████████████████████████████████████████████

**3. Parchi phaadne wala counter wala har minute ghoom ke purani parchiyan dekhta hai. Aaj wo chhutti pe. Arpan ki parchi ko 20 minute ho gaye, abhi bhi D5 pe lagi, aur naya aadmi D5 lena chahta hai.**

**▸ Arpan ka jawab**

Sabse pehli baat, parchi uthane wala chhutti pe hai to uska ek chhota bhai rakh lo, wo kaam kar lega. Ya us din ke liye uska replacement laana padega. Ya phir hum us parchi pe hi umar laga dein ki wo apne aap wahan se gayab ho jaaye: parchi 5 minute tak yahan padi hai, 5 minute ke baad tu hat ja, parchi khatam.

*Technical me:* "chhota bhai / replacement" = backup safai job, "parchi pe hi umar" = shart query me hi (seat FREE ho YA hold_until nikal chuka), phaadne wale ka intezaar nahi.


████████████████████████████████████████████████

**4. Avengers ki advance booking subah 10 baje khuli. 10 lakh log ek saath app pe toot pade, seat sirf 50 hazaar. Servers dub gaye, jo asli me pay kar rahe the unke page bhi atke.**

**▸ Arpan ka jawab**

Counter badha de, server badha de. Jo sirf dekhne aa raha uske liye ek alag diary, aur jo kuch hilane aa raha uske liye alag diary, primary-replica wali cheez. Aur thode-thode log andar jaao, zyada nahi.

Sabse pehli baat, cinema ki capacity kitni hai, utne log andar. Maan lo mere hall me 1000 ki jagah aur saamne 5000 khade, to 1000 andar jaao, baaki 4000 ghar jaao.

Aur wo line me lago: "le bhai, ye teri parchi, tu jaayega, phir agla number tera."

*Technical me:* "counter / server badha de" = machine badhana, "dekhne wale ki alag diary" = read replica, "capacity jitne andar, baaki line me" = virtual queue (waiting room), "ye teri parchi, agla number tera" = token.

*Asli company:* Shopify pe ek badi sale (2016) ne poora DB shard gira diya, usi shard ki baaki dukaanein bhi band. Fix: load balancer pe hi checkout ki had, bache logon ko error nahi, line wala page (2017). Padh: https://shopify.engineering/surviving-flashes-of-high-write-traffic-using-scriptable-load-balancers-part-i

**▸ Arpan ka doosra jawab (ek saath aane hi mat do, booking pehle se khol do) (Arpan)** Hum bolte hain ek saath traffic aayega, par aajkal log smart ho gaye, ek saath traffic aane hi nahi dete.

Badi film aa rahi hai, mahina bhar baaki hai, par uske ticket pehle hi khul gaye, taaki saare user ek saath na aayein, dheere-dheere apni-apni seat book kar lein.

Bade game me bhi yahi: release se pehle pre-download khol diya, taaki release ke din server download na jhel paaye aisa na ho.

Interview me bol sakte: "Sir, aap ek saath bheed bol rahe ho, par hum mahina bhar pehle booking khol dete hain, to itna shor aata hi nahi."

*Technical me:* "pehle se khol do, dheere-dheere aayein" = load ko waqt pe phailana (advance booking / pre-load), peak ko chapta karna; "ek saath bheed" ka ilaaj sirf jhelna nahi, bheed ko aane se pehle baant dena.

**▸ Neeche gaye: seat sirf dekhne wale bahut**

**Arpan:** Bahut log sirf seat dekhte hain, book nahi karte; unke liye DB pe jaane ka matlab nahi, seat Redis se dikhao. Seat book hui to Redis se hata do, peeche job map saaf karti rahe. Job band ho to bhi dikkat nahi, shart query me hai (hold_until <= now), job bas map saaf karti. Redis sirf dekhne ke liye, faisla hamesha SQL ka: Ravi ko Redis me seat khaali dikh gayi tab bhi kadam 3 wali query chalegi aur SQL bolega seat book ho chuki.

*Technical me:* seat map Redis cache (book pe hatao + sync job), sach = SQL, faisla conditional UPDATE.


████████████████████████████████████████████████

**5. Line me Arpan ka number aaya, andar jaane ka token mila jo 10 minute chalega. Usne 8ve minute pe D5 chuni, to D5 pe 5 minute ki parchi lagi. 10ve minute pe token khatam, par parchi ke 3 minute baaki. Pay kar paayega? Kaunsi ghadi chalegi?**

**▸ Arpan ka jawab**

Humne use token diya, wo andar aa gaya. Iska matlab wo authenticate ho chuka, ab koi dikkat nahi. Andar aa gaya, to haan bhai, seat ruk gayi iske liye. Payment nahi karega to use hata do. Use utne time me payment karna hai jo uske liye allot hua. Kar diya to theek, nahi to agla.

*Technical me:* "token diya, andar aa gaya, authenticate ho chuka" = token sirf gate ka pass, "seat ruk gayi, allot hue time me payment" = pay ka faisla hold ki ghadi (hold_until) karti. Do alag ghadiyan: token = gate, hold = seat.

**▸ Arpan ka doosra jawab (der se seat chuni to 4-5 min ka grace)** Isme Arpan ki galti nahi. Koi har baar 9:59 pe seat chune to use 1 minute hi milega, ye galat baat hai. To andar aake seat chuni to thoda grace period de do, 4-5 minute, taaki pay kar le. 9ve minute pe chuni to 9 + 5 = 14 minute tak; usme pay ho gaya to theek, nahi to bahar.

*Technical me:* "seat chuni to grace" = hold ki apni umar (hold_until), token khatam hone se nahi kat-ti.


████████████████████████████████████████████████

**6. Arpan ne 4:30 pe Pay dabaya, PSP dheema. 5:00 pe parchi ki umar khatam, 5:10 pe Priya D5 maang rahi, PSP ka jawab 5:20 pe (Pay ke 50 second baad, 6b ki 30-55 sec ghadi ke andar) "paisa kat gaya".**

████████████████████████████████████████████████

**6a. Seat kiski?**

**▸ Arpan ka jawab**

Time ke andar Pay dabaya to seat Arpan ki, Priya ko nahi; humne vaada kar diya, warna consumer court ka case. PSP dheema hai to galti Arpan ki nahi, hamari taraf ki hai. To parchi pe status likh lo: pay chal raha hai, PSP ka jawab baaki. Jab tak ye likha hai, umar badha do, seat kisi aur ko dikhe hi nahi. Ya query me hi daal do.

*Technical me:* parchi = seat ka hold, ghadi = client timeout · "status likh lo" = HELD -> PAYMENT_PENDING (Pay dabate hi), "umar badha do" = is status pe hold expire nahi hota (query aur safai job isko nahi chhoote).

**▸ Maan lo network glitch, Pay do baar dabaya**

**Arpan:** Key client hi banayega, server nahi, kyunki request client ki taraf se aa rahi; jaise GPay ke server key banake saath bhejte, hum us key ke hisaab se aage process karte. Wahi key dobara aaye to "process ho rahi" ya "ho chuki" lauta do.

*Technical me:* client idempotency key (app banaye), server pe key dekh ke purana jawab.


████████████████████████████████████████████████

**6b. Maan lo chhotu (PSP) jawab hi nahi de raha, 1-2 baar jagaya phir bhi chup. User ko kab tak rokun?**

**▸ Arpan ka jawab**

PSP do hi haal me hota: haan bol diya to BOOKED, theek. Dheema hai to 1-2 baar ping karo "bhai kya chal raha". Phir bhi chup to booking FAILED dikha do, kyunki peeche line lagi hai, aur bhi log pay kar rahe. Jaise mere paas do ladke: ek ko baar-baar bol raha "ja pay kar", wo mana kar raha, to "chhod, doosra ladka tu ja". Ab jo bhi naya pay karne aaye, wo doosre PSP pe jaayega, ye wala dheema hai.

**Arpan:** Seat mat chhodo. User to pay kar raha, dikkat Razorpay / bank ki taraf se, seat chhodi to galti hamari.

Gola sirf 30-55 second (peeche picture ki line lagi, log 1 minute bhi nahi rukte, back daba dete), phir payment FAILED dikhao: "paisa kata hoga to wapas aa jaayega, dobara pay karo".

Seat parchi ki bachi umar tak Arpan ki HELD (zyada se zyada popup ka time, 1-2 minute; neeche 'seat kitni der'); dobara pay doosre PSP pe (Razorpay jaisi doosri service). Dobara pay karna hai ya nahi, wo popup se poochho, neeche "ghadi pakki".

Aur agar dheeme wale ne peeche se paisa kaat liya tha? User seedha PSP se baat nahi karta, beech me hum baithe hain, jaise bank me seedha manager ke paas nahi ja sakte. Har payment ki id hamare paas hai. User ko bol do "paisa kata ho to wapas aa jaayega, dobara pay kar le", aur baad me kata nikla to rollback, paisa wapas.

**Arpan (ghadi pakki):** Ghadi lagbhag 1 minute: 30-55 second + 5 second ka buffer, kyunki Razorpay ki taraf hum baithe nahi reh sakte, peeche aur log hain, aur user khud pareshan hota "seat hui ya nahi, paisa kata ya nahi".

Gole ke beech UI pe likho "tumhara payment process ho raha hai, bank se jawab aate hi batayenge"; peeche chhotu Razorpay se poochhta rahe. 1 minute ke andar paisa kat gaya to seat BOOKED, khatam kahani, refund nahi.

1 minute ho gaya aur jawab nahi to dikhao "booking fail hui, paisa kata hoga to aaram se wapas aa jaayega, seat abhi bhi tumhari hai".

Saath me UI pe popup: "pehla payment fail hua, kuch dikkat ho to refund kar denge ya hume reach out karo; isi seat ko book karna hai to dobara pay karo, Haan / Naa".

Haan dabaya to QR dobara khule, is baar doosre PSP ka (Razorpay jaisi doosri service), pay hua to seat BOOKED. Naa dabaya to seat turant khali, apni jagah wapas, khatam kahani.

Seat ki umar (TTL) ab nahi badhate, badhane ka matlab nahi (fail ke baad seat sirf popup ke time, 1-2 minute, phir khali; neeche); seedha user se poochh lo, 99% wo Haan dabayega kyunki galti hamari taraf ki. Har cheez backend se nahi, UI / frontend bhi kaam karta.

**Arpan (seat kitni der, 1-Dec):** Payment fail ke baad seat thodi der hi rukti, popup ka time (lagbhag 1-2 minute), 1-10 minute nahi; uske baad seat doosre ke liye khul jaati. Jaise Amazon cart: cart me daala matlab tumhara nahi, thodi der baad out of stock dikh sakta.

*Technical me:* payment FAILED wale update me hi hold_until = abhi + popup ka time (ek hi ghadi); Haan dabaya to usi ke andar dobara pay, Naa ya time khatam = seat khali (EXPIRED).

DB me likho: is payment ki booking fail, paisa kata ho to refund.

Razorpay ko bhej do "iska paisa kata ho to lautao, nahi to kuch nahi"; Razorpay jawab dega "process kar diya", tab hum REFUNDED likhte. 1 minute ke baad aaya "paisa kat gaya" = refund.

*Technical me:* parchi = seat ka hold, chhotu = status poll job · ghadi = client timeout ~60 sec (30-55 + buffer), "process ho raha" = PAYMENT_PENDING UI message + status poll, 1 minute ke andar SUCCESS = BOOKED (refund nahi), 1 minute ke baad = payment attempt FAILED + booking HELD + UI popup "dobara pay?" (Haan = PSP-2 ka QR, Naa = turant EXPIRED, hold_until = abhi + popup ka time), der se aaya SUCCESS = REFUND_PENDING + refund API, dobara pay = PSP-2.

Hum perfect system ke peeche nahi bhaag rahe. PSP hamare bas me nahi, wo dheema hai to na uski galti na hamari. Perfect consistency maango to ticket bechoge kaise; dikkat aayegi, bas user se saaf baat karo aur paisa wapas karo.

*Technical me:* "1-2 baar ping" = status check retry (timeout), "payment FAILED dikha do, seat mat chhodo" = payment attempt FAILED, booking wapas HELD (popup ka time, 1-2 minute; usi me dobara pay), umar khatam to EXPIRED (paisa kata nikla to refund), "doosra ladka / naye log doosre PSP pe" = circuit breaker -> PSP-2, "id hamare paas" = payment id, "baad me kata nikla to wapas" = reconciliation job + refund.

**▸ Neeche gaye: doosre PSP pe seedha kyun nahi**

**Arpan:** Doosre PSP pe bhejne me paisa do baar kat sakta, use pata nahi pehla pending hai; isliye pehla FAILED likho, baad me kata to refund.

*Technical me:* failover me double charge ka khatra -> FAILED + der se kata to refund.

**▸ Arpan (30-Dec): Razorpay apna bhai nahi, bas onboarding partner hai**

Razorpay ke andar kya chal raha, usse hamara lena-dena nahi. SUCCESS bola to hi seat book; sirf gola ghoom raha hai aur humne seat de di to nuksaan hum jhelenge. Uski books me 10 din tak chalta hoga, hamari seat to minute-second me bikti hai: hamare time ke andar aaya to theek, nahi to taala hatao, seat agle ko do. 1 minute 20 second pe paisa kata aur seat ja chuki, to seat doosre ki hi rahegi, iska paisa refund.

Ye baat shuru me requirement me hi pooch lo: "sir, time ke baad paisa kata to kya karein?" Jawab lagbhag yahi aayega: refund kar do, seat jise mili usi ki.

*Technical me:* "SUCCESS bola to hi" = PSP ke pakke jawab pe hi BOOKED, "taala hatao" = hold release (EXPIRED), "seat doosre ki, paisa refund" = late payment -> REFUND_PENDING, "shuru me pooch lo" = late payment policy ek functional requirement.


████████████████████████████████████████████████

**6c. 6b wala gola ghoom hi raha tha, popup aane se pehle hi Arpan ne thak ke back daba diya, app band. Thodi der baad Razorpay ne paisa kaat liya. Arpan ko lag raha: paisa gaya, seat bhi gayi. Ab?**

**▸ Arpan ka jawab**

Razorpay kitni der lega, wo hamare haath me nahi, uska design hai. User ko zyada der nahi rok sakte, itne me to Doomsday ka poora hall book ho jaayega.

To 30 se 55 second gola ghumao, uske baad saaf bol do: "payment abhi ho nahi pa raha, paisa kata hoga to apne aap wapas aa jaayega, doosre tareeke se pay kar lo".

Doosra pay doosre PSP pe (Razorpay jaisi doosri service), Razorpay pe nahi. Aur seat mat chhodo, wo parchi ki bachi umar tak Arpan ki HELD rahe (6b; 1-Dec: popup ka time, 1-2 minute).

Pehla payment DB me FAILED likh do (booking nahi, wo HELD rehti).

Peeche hum khud Razorpay se poochte rahenge, aur uska event bhi aayega: paisa katte hi chhota sa event, jaise S3 file aane pe bhejta, aur hum haath utha ke "mil gaya" bol dete.

Baad me pata chala paisa kata tha, to Razorpay ko bolo "is user ka paisa lautao". Kata tha to wo wapas karega, nahi kata to kuch nahi; pakka jawab aaye tab REFUNDED.

Paisa Razorpay ne kaata, to lautayega bhi wahi; hum apni taraf DB me likh ke rakhte hain.

Badi film pe 3-4 company (Razorpay jaisi doosri service) line me rakho.

*Technical me:* "30-55 sec gola" = hamara client timeout, "pehla DB me FAILED" = payment attempt FAILED, booking HELD rehti (payment ka sach event / poll se, BMS 6f), "doosra pay doosre PSP pe" = PSP failover (backup PSP), "hum khud poochte" = status poll, "chhota event" = webhook, "mil gaya" = ack (2xx), "baad me kata nikla to lautao" = REFUND_PENDING + raat ki refund job (BMS 6e) + refund API (Razorpay ko bolo lautao), REFUNDED sirf pakke jawab pe.

**Arpan:** 30-55 sec hamare liye hai: itni der peeche chhotu Razorpay se poochhta rahe, phir bhi jawab nahi to payment FAILED maano.

User ko zyada nahi latka sakte; Razorpay ne 5 minute baad event bheja to 5 minute khade thodi rahenge. Aise der se katna bahut kam hota hai, aam taur pe 1 minute ke andar jawab aa jaata hai.

Baad me paisa kata to Razorpay event bhejega; table me alag column "kitni der baad kata" (jaise Uber me).

Isse roz ka pattern dikhega (10 me se 5 user ke har baar 2 minute baad kate).

*Technical me:* "chhotu poochhe" = status polling, "Razorpay khud bataye" = webhook; "kitni der baad kata" = late debit likh lo (reconciliation).

**▸ Neeche gaye (UPI app ka apna gola, user back daba de to)**

**Arpan:** Maan lo main GPay se pay kar raha, server dheema chal raha. GPay apna gola ghumata rahega; wo hamare server pe nahi hai, to 1 minute ho ya 10 minute, ye sawaal hi paida nahi hota. User ne beech me back daba diya aur thodi der baad paise kate hi nahi, to koi dikkat nahi, user khush.

**Arpan (do haal):** Yahan do cheezein hain. Pehla: user app me ruka raha.

Maan lo maine subah seat book ki aur 10 second me jawab aa gaya ki booking fail ho gayi, to wahin popup dikha do: "tumhari seat hai, booking fail hui, paise kate to wapas aa jaayenge, dobara pay kar lo".

Dobara pay hoga to doosre PSP pe jaayega, ye PSP dheema hai. Doosra: user pareshan ho gaya, "abhi nahi ho raha, 1 minute baad karta hoon", back daba ke poora app band kar diya, aur peeche se payment kat gaya.

Hum 1 minute tak rokenge (6b wali ghadi), peeche chhotu dekhta rahega; kata to seat book. 1 minute ke baad khatam, kyunki peeche bheed lag rahi hai, ek user ke peeche pareshan nahi ho sakte, aur chhotu ka bhi time waste nahi kar sakte, chhotu 10 minute busy thodi rahega.

Bank ki dikkat hai, wo hamare haath me nahi. DB me payment FAILED likh do (booking HELD rehti, seat abhi tumhari).

**Arpan (popup ki umar):** Popup to hum dikhayenge hi, kyunki backend ko pata hi nahi ki user ne app band kiya ya nahi. 1 minute baad popup: "tumhari booking fail ho gayi, paise kate to wapas aa jaayenge, koi dikkat nahi; tumhari seat abhi bhi hamare paas hai, dobara pay kar lo".

Par us popup ki bhi ek umar hogi, aisa nahi ki wo hamesha screen pe rahe. Aajkal popup me upar chhota sa timer chalta hai, train booking me dekha hoga, 1-2 minute (andaza) ka. Utni der seat uski (TTL tak).

Us beech pay kar diya to wahi normal booking chalegi: Razorpay se jawab aaya ki paise kat gaye to seat book, nahi to nahi. Timer khatam aur pay nahi kiya (ya app band tha) to seat chhodo, doosre log le lenge.

**Arpan (der se kata):** Maan lo paise 2 minute pe kate, ya 5-10 minute baad, ya 1 ghante baad. Tab tak user app me hai hi nahi. DB me likh lo ki iske paise kate, Razorpay ko bolo "kata ho to refund kar dena, nahi kata to koi baat nahi". Aur jab user agli baar app khole, tab use dikha do: "booking fail ho gayi, tumhare koi paise kate to wapas aa jaayenge; nahi kate to badhiya".

*Technical me:* "GPay ka gola hamare server pe nahi" = UPI app (GPay) ka apna screen, hamara client timeout wahan nahi chalta; "app me ruka to wahin popup, dobara pay doosre PSP pe" = 6b wala popup + PSP failover; "1 minute rokenge, chhotu dekhta" = status poll / webhook ka time; "popup to dikhayenge hi, backend ko pata nahi app band hai" = server user ki screen nahi jaanta, isliye hamesha popup bhejo; "popup ka timer, utni der seat uski" = popup / hold ki umar (TTL, train booking jaisa countdown), timer khatam = hold release; "booking fail" = payment FAILED, booking HELD (seat abhi uski); "der se kata" = late debit -> REFUND_PENDING + refund API (Razorpay lautaye); "agli baar app khole tab batao" = booking status jab user wapas aaye.


████████████████████████████████████████████████

**6d. Razorpay ka event aaya "paisa kat gaya", parchi pe SUCCESS likh diya. Ticket banane wale ko bolne hi wale the ki server gir gaya. Restart ke baad parchi SUCCESS hai, to koi chhotu use nahi uthata (wo sirf PENDING dekhta). Paisa kata, ticket kabhi nahi bana.**

**▸ Arpan ka jawab**

SUCCESS likhna aur ticket book karna, ye do kaam alag-alag nahi, ek hi jagah hon.

Ya to dono ek saath karo, ya SUCCESS ke saath hi ek parchi pe likh do "Arpan ne paisa de diya, D5 book karna hai", kyunki SUCCESS likhne ke baad bhi server gir sakta hai.

Jaise mujhe D5 book karna tha aur beech me koi kaam yaad aa gaya, main bhool gaya; doosre ko D5 ka kuch pata hi nahi, wo apna agla kaam dekh lega.

Isliye parchi pe likh do: koi bhi aaye, kahin se bhi aaye, parchi dekh le aur D5 book kar de.

*Technical me:* "SUCCESS aur parchi ek saath" = transactional outbox (hamare DB ki table; payment SUCCESS + "ticket banao" ek hi DB transaction me), "koi bhi aaye parchi dekh ke book kare" = relay (wo chhotu jo outbox ki row padh ke ticket service ko bheje); server gire to restart pe parchi wahin padi.

**▸ Arpan ka doosra jawab (do service, beech ka dabba, ticket PENDING)** Payment aur ticket do alag service hain, to dono pe ek transaction nahi lag sakta. Beech me ek dabba (DB) rakh lo jo ek service likhe, doosri padhe.

DB me likh do "Arpan ka payment poora, ticket abhi PENDING, bani nahi". Server gira to koi baat nahi, jaankari kahin store hai. Ticket service aayi, dekha "Arpan ka ticket pending hai", bana diya, phir dabbe se nikaal ke phenk do.

Ticket service khud bhi beech me giri to dobara aake wahi dabba padhegi: "jiske pending hain sab aa jaao". Gire usse pehle store kar lo, kahin bhi.

*Technical me:* "do service, ek transaction nahi" = distributed, "beech ka dabba" = DB, "ticket PENDING wali entry" = outbox / pending table ki row, "ticket service pending padh ke banaye" = consumer poll + retry, "kaam ke baad dabbe se hatao" = outbox row processed.


████████████████████████████████████████████████

**6e. Arpan ne parchi ki umar ke andar Pay dabaya, bank ne paisa kaatne me 12 minute lagaye. 6a se Pay dabate hi parchi ki umar ruk gayi thi, par 6c wali 30-55 second ki ghadi nikal gayi, payment FAILED dikha, seat bachi umar tak Arpan ki HELD rahi; Arpan ne popup pe Naa dabaya, seat turant khuli, D5 Priya ko mili. 12ve minute pe event: "Arpan ka paisa kat gaya". Arpan ki booking kya dikhegi, paise ka kya?**

**▸ Arpan ka jawab**

Razorpay kya karta, kitni der leta, wo hamara design nahi.

Hamare haath me itna: Pay dabate hi ek chhotu rakh lo jo Razorpay se har kuch second poochhta rahe (3, 5, 10 second, ek-dum nahi), jawab aaye to bata de; main apne aur kaam me lag jaata hoon.

Window khatam to seat khul gayi, Priya ne doosre PSP se book kar li, ye theek hai. 12-13 minute pe chhotu aaya "paisa kat gaya", to DB me likh do: paisa kata, seat book nahi hui, refund dena hai.

Arpan ko UI pe dikha do "booking fail hui, paisa 2-3 din me wapas aa jaayega". Raat ko sync job chalegi, jiska refund baaki hai sabka karegi: hamare haath me ho to hum, warna Razorpay ko bolo "iska lautao".

Yahi jawab har jagah jahan PSP beech me hai.

*Technical me:* "window khatam" = 30-55 sec client timeout pe payment FAILED, phir popup pe Naa to seat turant khuli (EXPIRED), "chhotu poochta rahe" = status poll job, "paisa kata, seat nahi" = payment SUCCESS + booking FAILED (do alag haalat), "refund dena hai" = REFUND_PENDING, "raat ki sync job" = refund / reconciliation job, "Razorpay ko bolo lautao" = refund API.


████████████████████████████████████████████████

**6f. Razorpay ka event aaya SUCCESS, parchi pe SUCCESS likha. 2 second baad chhotu ka purana jawab (usne SUCCESS se pehle poochha tha, jawab "PENDING" raste me atka tha) pahuncha, aur chhotu ne parchi pe wapas PENDING likh diya. Ticket atak gaya.**

**▸ Arpan ka jawab**

Sach ek hi jagah ho, ek mote register me, DB me, jahan koi jawab badal na de. Razorpay ka event aaya to wo sach hai, DB me likh do "Arpan ka paisa kat gaya".

Chhotu kuch bhi likhne se pehle DB me dekhe: wahan SUCCESS hai to apna purana PENDING phenk de.

Aur agar parchi pe galat reh gaya, to har 5-10 minute ek sync job chale: DB me kya likha hai, wahi utha ke parchi pe likho; parchi utha ke DB me kabhi nahi.

API dheemi ho sakti hai, purana jawab der se aa sakta hai, isliye hamesha DB dekh ke likho.

*Technical me:* "ek mote register me sach" = source of truth (DB), "likhne se pehle DB dekho, SUCCESS ke upar PENDING nahi" = conditional update (sirf tab likho jab abhi PENDING ho) = state machine, haalat sirf aage jaati, "DB se parchi theek, ulta nahi" = reconciliation / sync job.

**▸ Arpan ka doosra jawab (PENDING aur SUCCESS order se, line by line)** (ye 15-Nov ke scene pe tha jisme Razorpay PENDING bhejta; asal me Razorpay PENDING bhejta hi nahi, neeche 1-Dec wala jawab) PENDING aur SUCCESS order se, line by line jaane chahiye, warna dikkat.

Maan le kisi ne 4 seat book ki, aur jo main banda hai jiske paas ticket hai wo aaya nahi, kya main baaki 3 ko jaane dunga? Nahi. Waise hi pehle PENDING rakhunga, phir SUCCESS.

Tu bol sakta hai server dheema ho jaayega; to ID me rakh lo, numbering kar do: har khabar pe number laga do, PENDING 1, SUCCESS 2.

PENDING pehle pahunch gaya to badhiya; SUCCESS pehle aa gaya to server dekhega "ye to 2 hai, isse pehle wala abhi aaya nahi", process nahi karega jab tak 1 na aaye, phir dono saath.

Saare ankal ji (server) ko bol do: sab number se aayega, 2 pehle aaya to 1 ka intezaar. Chat me hum phone pe sort kar dete, par yahan seat aur paisa hai, grahak ko dikkat ho jaayegi.
Maan lo PENDING (1) hum tak aaya hi nahi: ankal ji bolenge "SUCCESS ki parchi aa gayi, PENDING ki nahi". 1-2 second dekhenge, nahi aayi to ek chhotu ko Razorpay ke paas bhejo: "paisa kata ya nahi?" Kata hai to ankal ji iska sab kar do, raaste me koi server dheema hoga isliye wo aaya nahi.

*Technical me:* parchi = DB me status, mota register = DB (sach) · "khabar pe number, 2 ruke jab tak 1" = sequence number + ordering (out-of-order hold), "1 aaya hi nahi to chhotu Razorpay se pooche" = timeout ke baad status poll.

**▸ Arpan (1-Dec): Razorpay PENDING bhejta hi nahi**

PENDING hum khud likhte, jab Pay dabaya. Razorpay se bas itna poochhna: paisa kata ya nahi. Kata to SUCCESS, nahi kata to FAILED; jawab nahi aaya to hamare DB me PENDING hi. Jawab chhotu poll karke laaye, ya Razorpay khud webhook (event) bhej de. Razorpay se PENDING aana sunne me hi ajeeb, wo to hum pehle se jaante. Bas dhyaan: der se aaya koi purana jawab SUCCESS ke upar na likhe, isliye likhne se pehle DB dekho (upar wala pehla jawab).

*Technical me:* PENDING = hamara apna status (Pay pe), PSP se sirf final jawab (SUCCESS / FAILED) webhook ya status poll se; purana jawab SUCCESS ke upar nahi = conditional update (haalat sirf aage).


████████████████████████████████████████████████

**6g. Raat ki job ne Razorpay ko bola "Arpan ka 500 lautao", Razorpay bola "refund shuru". Job ne DB me likh diya "refund ho gaya". 5 din baad Arpan: "paisa nahi aaya". Razorpay se "refund poora" ka pakka jawab kabhi aaya hi nahi.**

**▸ Arpan ka jawab**

"Refund shuru" ka matlab "ho gaya" nahi. Jab tak Razorpay se pakka jawab na aaye ki refund ho gaya, DB me REFUND_PENDING hi likho.

Galat jawab zindagi me kabhi mat likho, paise ke maamle me inconsistency nahi; kal Arpan consumer court gaya aur hamare DB me "refund ho gaya" likha hai jabki bank me paisa nahi, to ungli hum pe.

Ek job lagao: 5 din se purane jinka refund abhi tak pending hai, unhe nikaalo aur Razorpay se poochho "inka kya hua", unke support se bhi. Dabaav nahi daal sakte, par poochhna hamara kaam hai. Pakka jawab aaye tabhi DB me REFUNDED.

*Technical me:* "pakka jawab tak REFUND_PENDING" = refund state (REFUND_PENDING -> REFUNDED / REFUND_FAILED, sirf PSP ke pakke jawab pe), "5 din se purane pending, Razorpay se poochho" = stuck refund job (reconciliation), "galat jawab mat likho" = source of truth.

**▸ Neeche gaye: refund ke do event: shuru, phir poora** Razorpay do (ya jitne uske niyam) event bhejega. Pehla "refund shuru" aaya to DB me REFUND_PENDING likho. Usi din ya 1-2 din baad "refund poora" aaye tabhi REFUNDED. Jaise main kisi ladke ko paise dekar bhejoon, wo aake bole "pahuncha diye", to kya main uske bolne se maan lunga? Saamne wale ko phone karke poochhunga "sach me mile?".

*Technical me:* "shuru" = REFUND_PENDING, "poora" = REFUNDED (sirf pakke jawab pe), "ladke ki baat nahi, saamne wale se poochho" = sirf pakke event pe final state.


&nbsp;

Poora design = [09_bookmyshow.md](09_bookmyshow.md)

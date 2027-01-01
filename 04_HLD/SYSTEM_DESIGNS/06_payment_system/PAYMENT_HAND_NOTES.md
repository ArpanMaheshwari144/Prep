# Payment: hand notes (dukaan pe pay)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan dukaan pe khade ho ke app se pay karta hai. Uska paisa HDFC me, dukaan wale ka ICICI me. Hamara app na HDFC ka, na ICICI ka.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

```
   +------------------+     +-----------------------------+     +-------------------------------+
   | User (Arpan)     | --> | App server (kai)            | --> | DB: SQL                       |
   | Pay dabaya       |     | idempotency key: request    |     | payment: INITIATED / PENDING /|
   +------------------+     | pehle aa chuki to dobara    |     |   SUCCESS / FAILED + time     |
                            | nahi                        |     | outbox: "PSP ko bhejna hai"   |
                            +-----------------------------+     |   (dono ek transaction me)    |
                                                                | ledger (audit)                |
                                                                +-------------------------------+
                                       |                                |
                                       v balance dekhna (reads bahut)   v chhotu outbox padh ke bhejta
                            +-----------------------------+     +---------------------------------------------+
                            | Redis: balance (beech me)   |     | PSP (Razorpay)                              |
                            | badla to pehle invalidate,  |     | webhook bheje, ya chhotu status poochhe     |
                            | phir DB se dobara bharo     |     | 3-4 baar chup = dead mark, agla PSP-2 pe    |
                            +-----------------------------+     +---------------------------------------------+
   do bank = saga (kuch fail to peeche-peeche sab ulta)
saath me:
  · parchi INITIATED pehle apne register me
  · PSP-1 (band / chup to PSP-2) --> HDFC
  · pakka jawab: PSP webhook + status job jo poochhta rahe
  · wallet DB (tukdon me, shard)
  · ledger me hold
  · saga se ulta karo, 2PC nahi
  · "pehle invalidate phir bharo" = cache-aside
  · Redis balance (banking jaisa, Arpan 28-Nov): bahut log sirf balance dekhte, har baar DB nahi; balance badla to pehle
    Redis invalidate, phir DB se dobara bharo. Paisa kaatna-jodna hamesha DB me.

 1   HDFC hamari sunta hi nahi             ->  beech ka bada, uski API (PSP: Razorpay / Juspay)
 1b  DB kaunsa                             ->  paisa = ACID, SQL (Postgres); scale: replica + index pehle, shard aakhir
 2   PSP 30 sec chup, FAILED ya SUCCESS?   ->  apne paas parchi INITIATED, pakka jawab pe hi SUCCESS / FAILED
 3   PSP ka jawab abhi tak nahi aaya       ->  PSP ka event (webhook) + beech me banda poochhta rahe (status job)
 3b  pakka jawab kitne raaste              ->  webhook + status poll + raat ko PSP ki file milao (reconciliation)
 4   INITIATED likha, bhejte server gira   ->  pehle register, phir bhejo; dobara to payment id (idempotency)
 4b  ek aur raasta: likhne se pehle gira   ->  INITIATED + "PSP ko bhejna hai" ek transaction (outbox + relay)
 4c  server kabhi bhi gir sakta            ->  har kadam pe likho: INITIATED -> PENDING -> SUCCESS / FAILED
 4d  net atka, Pay do baar dabaya          ->  phone ki key, server reject (client idempotency key)
 4e  ek key ki do request ek saath         ->  key pe unique constraint, ek hi jeete (atomic check then act)
 5   PSP-1 poora band                      ->  PSP-2 pe bhejo (fallback PSP); PSP-1 pe atke wahin PENDING
 5b  har "fail" pe dobara bheja, 4 message ->  balance kam: khatam; bank band: baad me; PSP band: tabhi PSP-2
 6   PSP-1 chup, mara ya dheema pata nahi  ->  "process ho raha"; down pakka pata ho tabhi PSP-2 (circuit OPEN)
 6b  PSP-2 pe bheja to do baar katega?     ->  30-55 sec phir FAILED + PSP-2; PSP-1 pe bhi kata to wo lautaye
 6c  ek aur raasta: PSP 3-4 baar chup      ->  dead mark (circuit breaker), "3-5 din me wapas"; sale pe 3-4 PSP
 7   wallet se kata, ICICI ne FAILED bola  ->  sab ulta, ledger me ulti line (saga); ek bank hota to ek transaction
 8   2 minute 500 na yahan na wahan        ->  ledger me likho, paise yahan hain (hold); FAILED pe wapas wallet
 9   "sab taiyaar ho?" poochh ke kaato     ->  slow dost se mera paper chhoota (2PC nahi, saga + hold)
 10  Diwali 3,000 / sec, ek register       ->  register ke tukde, har tukda apna likhe (shard)
 10b Diwali pe sab pe pel                  ->  LB + server badhao, padhai read replica pe
 11  wallet tukda 1 me, dukaan tukda 3 me  ->  ladka diary le ke jaaye (saga do shard ke beech)
 12  balance Redis me, Redis gira          ->  sach DB; bheed pe parchi me likho, baad me jodo (Kafka + batch)
```

**11 kadam asal me 3 baatein (bolte waqt yahi teen):**
```
1  user ka paisa PSP se aaye      kadam 1, 2, 3, 3b, 4-4e, 5, 6, 6b, 6c
   pehle DB me likho (INITIATED + outbox) -> PSP ko bhejo (payment id = key) -> webhook / chhotu poochhe
   -> PSP chup 3-4 baar to doosra PSP -> kata to DB me likh ke refund.
2  wallet se dukaan ke bank me     kadam 7, 8, 9
   beech me hold (paisa gayab na dikhe) -> fail to saga (sab ulta) -> 2PC nahi (dheema dost rokta).
3  bheed                           kadam 10, 11
   register ke tukde (shard) -> do tukdon ke beech bhi saga.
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

Payment pe chala ke:
```
FR   kisi ko bhi pay (dukaan, dost, wallet, bank) · wallet top-up · fail hua to paisa wapas
NFR  S  Diwali pe ~3,000 / sec, ek register nahi jhelega
     C  balance hamesha sahi, galat hisaab nahi · do baar na kate, poori koshish (idempotency); kat gaya to apne aap wapas
     CAP  C > A: galat hisaab se behtar thoda dheema ya kuch der band
     L  user gola zyada der na dekhe: PSP chup to fail dikhao, kata to wapas
     D  har paisa trace ho, kabhi gayab na dikhe
```

Pehle sawaal: dono khaate ek jagah ya alag? (ek = seedha transaction, alag = saga; hamara alag, kadam 7, 9, 11) · PSP (Razorpay jaisa) ka timeout kitna? · credit card scope se bahar

```
Numbers ~1 crore user (50 lakh DAU), aam din kuch sau payment / sec, Diwali pe ~3,000 / sec
        -> aam din bheed badi dikkat nahi, sahi hona badi dikkat · Diwali ka 3,000 / sec ek register nahi jhelega (kadam 10)
        likhai karodon me nahi
DB      SQL: consistency chahiye, likhai bahut nahi, rollback chahiye; do bank = saga
```

```
API     POST pay          -> kisko, kitna, idempotency key   -> INITIATED, phir SUCCESS / FAILED
        GET  balance      -> khaata                          -> abhi ka balance (Redis, na mile to DB)
```

**▸ Arpan ne aise bola**

PSP ka FR / NFR se kuch lena-dena nahi, PSP alag cheez hai (HDFC hamara PSP nahi). FR me ek cheez poochh sakte: sab ek bank me rakhein ya do bank me. Ek hi bank me sab ho to wahan transaction, do bank me ho to saga. Hamara design do bank wala, isliye saga likha.

**Do baar katna:** Do baar katta hai bhai. PSP / Razorpay ke chakkar me: wahan se jawab na aaye, doosre PSP pe bhej diya, paise kat gaye; ye hum rok nahi sakte. Kabhi user ka net, kabhi Razorpay ka, kabhi bank ka. Isliye "do baar nahi katega" bolna zyada ho jaayega.

*Technical me:* ek jagah = ek DB transaction (ACID), alag jagah = saga (har kadam ka ulta kadam), 2PC nahi (kadam 9). Double debit = idempotency se kam, par zero ka vaada nahi; reconciliation + auto refund.

**▸ Arpan ne round me aise bola** (FR se ant tak, Arpan ne khud bola)

**Scope:** Payment almost banking jaisa, bas yahan alag-alag bank ho sakte.

&nbsp;


████████████████████████████████████████████████

**1. Arpan ne "pay 500" dabaya, app ko HDFC khaate se 500 nikalne hain. Par app HDFC ka hissa nahi, HDFC hamari sunta hi nahi. Har bank se khud judne jaayein to alag manzoori, saalon lag jaayenge.**

**▸ Arpan ka jawab**

Ek aisa system bana do, aisi API jo ye kaam khud kare. Har cheez ke liye alag-alag nahi, sirf ek centralized tareeka ho, koi centralized authority jo ye kaam khud kare. Bas hum uski cheez use karein.

*Technical me:* "centralized authority jo ye kaam khud kare" = PSP (Razorpay, Juspay), "bas hum uski cheez use karein" = PSP ki API.

**DB kaunsa: SQL ya NoSQL?** Arpan: Mera jhukaav consistency pe bahut zyada hai, system consistent hona chahiye. SQL DB ACID properties follow karta hai (atomicity, consistency); yahan NoSQL ki maang nahi hai, data consistency maangta hai. Hum transaction, ACID, consistency wali cheezon pe zyada baat kar rahe hain, scale pe itni nahi. Scale pehle replicas aur index laga ke sambhalenge; sharding (partition) baad me, wo bahut badi baat hai. To MySQL ya Postgres.

*Technical me:* paisa = ACID chahiye = SQL (Postgres / MySQL); scale ka order: read replica + index pehle, shard aakhir me.

**Arpan (round):** DB SQL hoga: consistency chahiye, likhai bahut zyada nahi hai, aur rollback chahiye. Aisa nahi ki NoSQL rollback nahi kar sakta, par is data ki maang yahi hai.


████████████████████████████████████████████████

**2. App ne PSP ko bola "500 kaato", aur PSP 30 second se chup. FAILED dikhaya to Arpan dobara pay karega aur 1,000 kat sakte. SUCCESS dikhaya to ho sakta paisa kata hi na ho, aur dukaan wala bina paise saamaan de de.**

**▸ Arpan ka jawab**

Hum apne paas ek parchi rakh lein, jisse dekh sakein PSP pe kya ho raha. Pay dabaya, to maine apne paas parchi rakh di: INITIATED ho gaya. Parchi pe likha rahega kya-kya hua: PSP ne ye kara, ab ye kara. Fail ho gaya to FAIL mark kar do, pass ho gaya to PASS mark kar do.

*Technical me:* "apne paas ek parchi" = payment table me status, "INITIATED ho gaya" = INITIATED status, "fail hua to FAIL, pass hua to PASS mark" = pakka jawab aane pe hi SUCCESS / FAILED (PSP bahut der chup rahe to kya, wo kadam 6b).


████████████████████████████████████████████████

**3. Parchi pe jawab ka intezaar hai. PSP ka pakka jawab pata kaise chale? Aur jawab aaye hi na, to payment hamesha atka rahega?**

**▸ Arpan ka jawab**

Beech me ek aisa banda bitha do jo humein batata rahe: PSP hua ya nahi hua, bata do. Beech me ek aisa system bithao jo permanent dono se baat karta rahe: haan bhai, hua, nahi hua.

*Technical me:* "beech me banda jo batata rahe hua ya nahi" = poochne wala job (PENDING utha ke PSP se status poochhe), "permanent dono se baat karta rahe" = PSP aur hamare DB ka milaan.

**▸ Neeche gaye: pakka jawab ke teen raaste**

**Arpan:** Pakka jawab ke teen raaste: PSP ka event, beech ka banda atki parchi pe PSP se poochhe, aur raat ko PSP ki file aur apne register ki file milao. Atka ya ulta mila to dobara bhejo ya paisa wapas.

*Technical me:* webhook + status poll + raat ka milaan (PSP ka record vs payment table, nightly reconciliation).


████████████████████████████████████████████████

**4. Server parchi pe INITIATED likh chuka tha, aur PSP ko call bhejte waqt hi gir gaya. Restart pe yaad nahi ki call PSP tak pahunchi ya nahi.**

**▸ Arpan ka jawab**

Beech me ek register rakho, usme likh lo "initiate hua". Server gira to aake dekhega: haan yaar, ye cheez likhi hui hai, chalo PSP se dobara poochte hain, "bata PSP, iska kya hua". To pehle register me likho, phir bhejo. Aur agar dobara bhejna pade to idempotency key laga denge, us key se pata pad jaayega ki do baar hua. Key process ho chuki to do baar nahi hoga.

*Technical me:* "pehle register me likho, phir bhejo" = PSP call se pehle INITIATED commit, "aake dekhega, PSP se dobara poochte" = restart pe job INITIATED utha ke status poochhe, "idempotency key" = payment id hi PSP ki idempotency key.

*Asli company:* Airbnb (Orpheus) har payment call 3 hisse me karta: pehle DB me request likho, phir PSP call (DB ko chhue bina), phir jawab + "retry ho sakta ya nahi" likho; 5xx pe retry, galat input pe nahi. Key sirf master DB se padhte, replica peeche ho to retry dobara kaat deta (2019). Padh: https://medium.com/airbnb-engineering/avoiding-double-payments-in-a-distributed-payments-system-2981f6b070bb

**Ek aur raasta (round, server ne PSP ko bheja aur INITIATED likhne se pehle gira):**

**Arpan:** DB aur PSP alag system, ek transaction me nahi. Par parchi aur DB dono hamare system me hain. Outbox ek table: main table me INITIATED aur outbox me "PSP ko bhejna hai", dono ek hi transaction me likh do. Pehle DB me likho, wo safe option. Server gira to naya server aake parchi dekhega, "PSP ko bhejna tha", bhej dega. Dobara gaya to PSP ke paas idempotency key hai, do baar nahi kaatega.

*Technical me:* "parchi + main table ek transaction" = transactional outbox · "naya server parchi dekh ke bhejega" = outbox poller / relay · "PSP ke paas key" = payment id hi PSP ki idempotency key.

**▸ Neeche gaye: har kadam pe likho, round 29-Nov, Arpan** Server, DB aur PSP teen cheez hain. Server kabhi bhi gir sakta hai, isliye har kadam pe likh lo: bhejne se pehle likho "bhejna hai", bhejne ke baad likho "bhej diya". Order ye: pehle DB me INITIATED, phir PSP ko bheja to PENDING, phir PSP ka jawab (webhook) aaya to DB me SUCCESS / FAILED. Kahan likhna, wo hamari marzi: DB me, outbox table me (ek hi transaction), Redis me thodi der ki parchi, logs me. Server gira to likha hua padha hai; naya server aayega, parchi padhega, wahi se aage badhega.

```
Pay dabaya -> DB: INITIATED (+ outbox "PSP ko bhejna hai", ek transaction)
           -> PSP ko bheja        -> DB: PENDING
           -> PSP ka webhook aaya -> DB: SUCCESS / FAILED
server gira kisi bhi beech  -> naya server likha hua padh ke wahi se aage
```

*Technical me:* "har kadam pe likho" = har haalat (state) DB me commit karke aage · "naya server parchi padh ke aage" = outbox poller / restart pe job jo INITIATED / PENDING utha ke aage badhaye.

**▸ Maan lo net atka, Arpan ne "Pay" do baar daba diya.**

**Arpan:** Ye idempotency key hi hai. Phone Pay dabate hi key banaye, dono request me wahi key; wo key pehle se hai to server khud reject kar dega. Wahi Chat aur Banking wali key.

*Technical me:* key pehle se = server reject (duplicate) · "phone ki key" = client idempotency key (app -> server), payment id = server -> PSP ki key. Do teer, dono pe key.

*Asli company:* Stripe me client har charge ke saath Idempotency-Key bhejta, retry pe wahi key; server pehle kar chuka ho to wahi purana result lauta deta, paisa ek hi baar katta. Retry 2^n backoff + jitter ke saath, taaki gire server pe sab ek saath na toot padein (2017). Padh: https://stripe.com/blog/idempotency

*Asli company:* Shopify me key utni der tak unique jitni der retry ho sakta (aam taur pe 24 ghante). Random UUID ki jagah ULID: shuru me time hota, to nayi key index ke aakhir me judti; ek system me INSERT 50% tez (2022). Padh: https://shopify.engineering/building-resilient-payment-systems

**▸ Maan lo ek hi key ki do request bilkul ek saath pahunchi**

**Arpan:** Key client banayega, server nahi. Do request ek saath aayi to DB atomic constraint lenge: check then act, ek waqt me ek hi key process hogi. Wo key DB me pehle se hai to doosri process hi nahi hogi.

*Technical me:* "atomic check then act" = key pe unique constraint (INSERT ... ek hi jeetega), doosri ko "process ho rahi / ho chuki" lautao.

**▸ Maan lo ek wallet se do ALAG payment ek saath (600 me 500 + 500, alag key)**

**Arpan (banking kadam 3, wahi dikkat):** Ise ek hi order me kar lo, dekhna aur kaatna ek hi order me. Jisne pehle 600 dekha, wo pehle kaat de; ab 100 bache, doosre ko 600 dikhne nahi chahiye.

*Technical me:* alag key = unique constraint nahi rokega; ek query me check + kaato (`balance - 500 WHERE balance >= 500`) = row lock.


████████████████████████████████████████████████

**5. Aaj PSP-1 poora band, uski har call fail. Dukaan pe log pay kar rahe aur sabka payment ruk raha.**

**▸ Arpan ka jawab**

PSP-1 band ho gaya to unka payment alag PSP-2 pe bhej do. Hamare paas fallback tareeka hoga na koi, unhe intezaar kyun karwana. Aur maan lo PSP-1 band hai lekin kuch log apna status jaanna chah rahe, to unhe thodi der rok do: "bhai abhi thoda down hai, aate-jaate hum tumhe bata denge."

*Technical me:* "PSP-2 pe bhej do, fallback tareeka" = fallback PSP, "status wale ko thodi der rok do" = PSP-1 pe atke payment wahin PENDING, PSP-2 pe dobara nahi; "thodi der" kitni = kadam 6b dekho.

**▸ Maan lo PSP-1 theek hai aur saaf jawab de raha, par hamara code har "fail" pe dobara bhejta hai. Priya ke paas 200, bill 500: chaar baar bheja, chaar message "payment failed".**

**Arpan:** PSP-1 ne jawab de diya ki balance kam hai, to khatam, PSP-2 pe bhejna hi kyun. Bank ka server busy hai to bhi PSP-1, PSP-2 ka matlab nahi, dono usi bank pe jaayenge; bol do "bank busy hai, baad me try karna". PSP khud fail ho tab PSP-2 pe bhejo, wo jawab dega aur paisa kat jaayega. Har baar sirf "fail" nahi dikhana.

*Technical me:* balance kam / galat PIN = business decline (retry nahi) · bank band = technical decline (baad me) · PSP band = failover PSP-2 pe. PSP ka error code dekho, sirf "failed" nahi.

*Asli company:* Razorpay UPI fail ko inhi do hisson me baant-ta hai, aur bank ke error code ko saaf wajah me badal ke dukaan ko deta hai (2024). Padh: https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/


████████████████████████████████████████████████

**6. Ravi ka wallet top-up 500, PSP-1 30 second se chup. Pata nahi PSP-1 mara hai ya bas dheema, aur Ravi ke bank se paisa kata ya nahi. Doosra PSP khada hai.**

**▸ Arpan ka jawab**

Chhotu ko 500 de ke bheja, wo laut ke nahi aaya. Ho sakta hai bhaag gaya, ho sakta hai line me khada ho aur dukaan pe paise de bhi diye hon.

Agar pehle se pata hai ki PSP-1 down hai, to payment wahan jaane hi mat do, seedha PSP-2. Par agar pata nahi aur paise shayad kat chuke hain, to PSP-2 ko bheja to wo bhi kaat lega.

Isliye Ravi ko bolo "tumhara payment process ho raha hai", aur PSP-1 ko saaf bol do: chhotu, tere paas itna waqt hai, ya haan bol ya naa. Haan aaya to kaam ho gaya; naa aaya to payment FAILED (paisa kata hi nahi); kata tha aur haan der se aaya to Ravi ke paise wapas.

Koi perfect raasta nahi hai, par Ravi ko bekaar me ghanton atka ke nahi rakhna.

*Technical me:* chhotu = PSP ko gayi payment request · "pehle se pata down hai" = circuit breaker OPEN, tab hi fallback PSP-2, "pata nahi kata ya nahi" = unknown state, PENDING (PSP-2 pe nahi, warna do baar katega) -> par user ko ghanton nahi rokte: 30-55 sec ke baad neeche wala "Maan lo PSP-1 chup" jawab (chain me 6b) (FAILED dikhao + PSP-2, kata nikla to REFUND_PENDING), "itna waqt, haan ya naa" = timeout + status job PSP-1 se poochhe, "naa to paise wapas" = refund (naa aaya to FAILED; baad me kata nikla to refund).

**▸ Maan lo PSP-1 chup hai, Ravi ko ghanton nahi rok sakte, aur PSP-2 pe bhejne se darr hai ki do baar na kat jaaye.** (BookMyShow 6c wala hi jawab)

**Arpan:** PSP-1 kitni der lega, wo hamare haath me nahi. Zyada der Ravi ko nahi rok sakte.

To 30 se 55 second rukte hain, phir Ravi ko saaf bolo: "payment abhi ho nahi pa raha, paisa kata hoga to apne aap wapas aa jaayega, dobara karo". Dobara wala PSP-2 pe.

Pehla DB me FAILED, peeche PSP-1 se poochte raho aur uska event bhi aayega. Baad me pata chala PSP-1 pe bhi kata tha, to PSP-1 ko bolo "is user ka paisa lautao"; bank se poochhne ka haq PSP-1 ka hai, hamara nahi. Do baar kata bhi to ek wapas, Ravi ka nuksaan nahi.
Diwali jaisi badi sale ho to 3-4 company (Razorpay jaisi doosri service) line me rakho.

*Technical me:* "30-55 sec" = hamara client timeout, "pehla DB me FAILED" = us koshish ka attempt FAILED (payment ka sach event / poll se), "dobara PSP-2 pe" = PSP failover, "PSP-1 se poochte + event" = status poll + webhook, "kata nikla to lautao" = DB me REFUND_PENDING + raat ki refund job (BMS 6e) + refund API (Razorpay ko bolo lautao), REFUNDED sirf pakke jawab pe, "3-4 company" = backup PSP.

**Ek aur raasta (round, PSP-1 chup, Ravi ko 40 sec baad FAILED, PSP-2 se ho gaya, 10 min baad PSP-1 bola "kata tha"):**

**Arpan:** 3-4 baar poochha, PSP ne jawab nahi diya, to us PSP ko apne system me dead mark kar do, us pe koi request nahi jaayegi, agli PSP-2 pe. User ko gola zyada der nahi ghumate, koi app 1 minute bhi nahi ghumata: fail dikhao, "paise kate honge to 3-5 din me wapas". Baad me PSP-1 bola kata tha, to DB me likh lo "do baar kata", Razorpay ko bolo pehla wala lautao. Hamara DB saaf, PSP saaf.

*Technical me:* "3-4 baar chup to dead mark" = circuit breaker OPEN · "do baar kata likh lo, pehla lautao" = REFUND_PENDING + refund API · milaan = reconciliation.
**Peeche kab tak (Arpan 11-Dec, Razorpay docs se jaancha):** user ko 60 sec pe jawab de do. Peeche chhotu / webhook bhi hamesha nahi baithta: bank 10 minute tak chup rahe to Razorpay khud payment ko Failed (timeout) bol deta, to final jawab ~10 min me aata hi hai. Uske baad bhi "kata" aaya (late authorisation) to refund. Webhook ko 5 sec me 2xx, kaam peeche; maal sirf payment.captured / order.paid pe. Bank / NPCI ke andar kya hua = Razorpay ka kaam, hamein uska jawab chahiye.


████████████████████████████████████████████████

**7. Arpan ke 500 hamare wallet me dukaan ke khaate me aa gaye. Ab dukaan wala ye 500 apne ICICI bank me nikalna chahta hai. ICICI hamara DB nahi, to ek transaction me nahi. Wallet se kaat liye, aur ICICI me jodte waqt PSP bola "FAILED".**

**▸ Arpan ka jawab**

Ulta kar do, sab ulta kar do, sab wapas paise bhej do. Maan le main HDFC bank hoon, bagal wale bank ko bhejne gaya, usne mana kar diya: "nahi bhai, bank band ho gaya, kal aana, abhi server bekaar hai." Fail ho gaya, baatcheet khatam. To main apne register me sab kaat dunga: "maine yahan se paise liye the, ise wapas kar raha hoon", aur sab wapas paise bhej dunga.

Arpan (aur neeche: wallet se 2000 Ravi ke ICICI me, ICICI ne FAILED bola): Wallet (hamara DB) aur ICICI alag-alag hain, to ek transaction nahi ban sakta: saga, payment nahi hua to peeche jaate-jaate sab rollback kar do. Agar dono ek hi jagah hote (jaise dono HDFC me), tab ek transaction, fail hua to apne aap rollback.

*Technical me:* "ek hi bank = ek transaction me rollback" = ek DB ke andar ACID; "alag DB, ek transaction nahi" = isliye saga.

*Technical me:* register = hamara DB · "sab ulta kar do" = saga (fail pe ulta kadam), "register me sab kaat diya" = ledger me ulti line, "wapas paise bhej dunga" = 500 wapas dukaan ke wallet me.


████████████████████████████████████████████████

**8. Wallet se 500 kaate, PSP ka jawab aane me 2 minute lage. Us 2 minute me 500 na dukaan ke wallet me, na ICICI me. Hisaab wala kahega 500 gayab.**

**▸ Arpan ka jawab**

Hum likh lenge na bhai: "wallet se 500 kate", sabse pehle kahin likh lo. Apne ek log ya ledger me kahin bhi likh lo, to wo gayab nahi honge. Koi kuch kahe to bata denge: "haan bhai, tere paise abhi yahan hain."

*Technical me:* "ledger me likh lo" = ledger entry, "tere paise abhi yahan hain" = hold (beech ka khaata): SUCCESS pe hold se nikle, FAILED pe wapas wallet.


████████████████████████████████████████████████

**9. Kisi ne kaha: saga ka jhanjhat kyun? Sabse pehle wallet, PSP, ICICI sabse poochh lo "taiyaar ho?", sab haan bolein tab ek saath kaat do aur jod do.**

**▸ Arpan ka jawab**

Aisa kar sakte hain, lekin maan le ICICI ki service dheemi pad gayi. Mere paas paanch bande hain, main poochh raha "sab taiyaar ho?". Teesra banda thoda slow hai, chaar taiyaar hain, par ek ki wajah se sab khade. Ye wahi baat hai: main ek dost ko cheating karwa raha, par wo likhne me bahut slow hai, to uski wajah se mera bhi paper chhoot jaayega.

*Technical me:* "sab taiyaar ho?" = 2PC (prepare round), "ek slow ki wajah se sab khade, mera bhi paper chhoot jaayega" = 2PC me ek dheema to sab ruke, isliye 2PC nahi, saga + hold.


████████████████████████████████████████████████

**10. Diwali pe har second 3,000 payment, saare wallet ek hi register (DB) me. Register itni likhai nahi jhel pa raha.**

**▸ Arpan ka jawab**

Us register ko kaat do, chhote-chhote tukde kar do. "Le bhai, tu yahan likh, tu ye likh, tu ye likh." Kaam baant diya, dikkat khatam. Ab aaram se sab apna-apna likh rahe.

*Technical me:* "register ke chhote tukde" = shard, "tu ye likh, kaam baant diya" = har shard ka apna likhne wala, likhai bant gayi.

**▸ Maan lo Diwali sale pe sirf DB nahi, sab pe pel**

**Arpan:** Load balancer plus read replica, aur hum server badha denge, koi dikkat nahi. Alag-alag server hain to saga hi hamare paas hai.

*Technical me:* app server scale + LB, padhai read replica pe, likhai shard pe.


████████████████████████████████████████████████

**11. Arpan ka wallet tukda 1 me, dukaan ka tukda 3 me. Ek se kaatna, doosre me jodna. Do alag register, ek transaction me nahi hoga.**

**▸ Arpan ka jawab**

Apne office se ek ladka pakdunga: "ye 500 mera hai, us tukde me jaana hai, use de ke aa ja, aur jo hua mujhe aake bata." Saath me ek diary rakh, usme likh "ye 500 Arpan ne diye, is tukde me dene hain". Beech me koi dikkat aaye to diary me likhta jaaye kya-kya hua. Hisaab poora hua to theek, nahi to wapas aake mere paise de dega.

*Technical me:* "ladka 500 le ke us tukde me" = saga do shard ke beech, "diary" = saga ka har kadam likha (beech ka khaata, hold), "wapas aake paise de dega" = fail pe ulta kadam.


████████████████████████████████████████████████

**12. Wallet ka balance Redis me rakha, har payment wahin se kaato. Har 5 minute me ek chhotu DB me likhta hai. Ravi ke 1000 the, 600 kharch kiye, likhne se pehle Redis gir gaya. Balance DB se uthaya to phir 1000.**

**▸ Arpan ka jawab**

Redis to bas cache hai, source of truth DB hai. IPL ka score Redis me chal jaata hai, paisa nahi. Request aayi to Redis saaf karo, DB update karo, phir DB se laake Redis me rakho. Redis gira to DB se utha lega. Dekhne walon ke liye Redis bahut hai, upar se chhota TTL, 30 second.

*Technical me:* "Redis me kaato, DB me baad me" = write-behind, paise ke liye mana · "Redis saaf, DB, phir Redis" = cache invalidation (Cache kadam 5), sach = DB.

**▸ Diwali sale, 1 second me 50,000 payment. Har payment seedha DB pe, DB itna nahi likh paata.**

**Arpan:** Har baar DB me kyun likhna? Ek aadmi ne mere paas 1 lakh rakhe hain aur har ghante aake 1,000 maangta hai. Main har baar thodi jodunga, rough register me likh lunga. 5-6 ghante baad joda, 25,000 nikle, ek baar me 25,000 update. User ko gola kyun ghumana: parchi me likho, "paise kat gaye", aage badho. Tally raat me.

*Technical me:* "rough register" = append-only log, disk pe (Kafka): parchi likh gayi tabhi "ho gaya" bolo · "ek baar me 25,000" = batch update, DB peeche-peeche.

**▸ Balance raat ko jodoge to 10,000 wala 4,000 teen baar le jaayega.**

**Arpan:** Bagal me likhte jao kitne bache: 10,000 the, itne le gaya, itne bache. FASTag jaisa: toll har gaadi pe bank se nahi poochhta, bank ka server band ho to line lag jaayegi. Pehle se list sab toll ko baant do.

*Technical me:* "bagal me kitne bache" = chalta balance; ek customer ka hisaab ek hi banda rakhe (customer id = Kafka partition key), to do parchi ek saath nahi kat-ti; banda gira to naya banda parchi dobara padh ke balance bana le · FASTag = low balance / blacklist wale tag ki list har 10 minute me toll ke server pe (NPCI NETC). List thodi purani ho to chhota nuksaan chalega; bade paise pe nahi.

*Asli company:* Autumn (roz 43 crore request) ne balance Redis me rakha tha, DB me baad me. Redis ki dono copy giri, 40 GB balance gaya. Ab har customer ek Kafka partition, uska ek worker balance memory me rakhta, pehle Kafka me likhta, DB batch me; p99 108 ms se 22 ms. Keemat: ek customer ki bheed apne hi peeche line me (Nov 2026). Padh: https://useautumn.com/blog/moving-credit-deductions-off-redis-and-onto-kafka

&nbsp;

Poora design = [06_payment_system.md](06_payment_system.md)

# Chat / messaging: Arpan, Ravi aur college-gang ki kahani

Arpan apne dost Ravi ko "kahan hai?" bhejta hai, aur dono "college-gang" group me hain jisme 500 log hain. Kaam:
message turant pahunche, Ravi ka phone band ho to bhi baad me mile, order na bigde, do baar na dikhe, aur tick,
unread, video, online sab chale.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +-------------+      +----+      +------------------------+      +------------------------+
   |    User     | ---> | LB | ---> |  Chat server           | ---> |  DB: Cassandra         |
   | (phone me   |      +----+      |  (bahut saare, replica,|      |  (replica, shard, ring |
   | local cache)|                  |   local cache)         |      |   khud sambhalta)      |
   +-------------+                  +------------------------+      +------------------------+
                                        |              ^
                                        v              |
                              +------------------------------+          +--------------+
                              |  Redis pub/sub + map         |          | S3 + CDN     |
                              |  (Ravi kis server pe, TTL,   |          | (photo/video)|
                              |   replica)                   |          +--------------+
                              +------------------------------+

saath me:
  · Arpan --WebSocket--> chat server S1 --> DB (message store, pehle likho) --> outbox + chhotu --> Redis pub/sub -> Ravi ka server S7 --WebSocket--> Ravi
  · Ravi kis server pe? (session map, Redis)
  · number server lagaye (seq / Snowflake), phone us order me lagaye
  · photo / video S3 link
  · online = heartbeat

 1   phone har second "kuch aaya?"               ->  taar khula rakho, server khud bheje (WebSocket), polling band
 2   Ravi ka phone band, 2 ghante                ->  pehle DB me rakh lo, online hote hi bhejo (message store)
 2b  message baanto kis se                       ->  chat id se, user id se nahi (partition key)
 2c  DB kaunsa                                   ->  likhai roz TB: Cassandra (chat_id, 3 copy RF 3)
 3   100 server, Ravi kis pe                     ->  DSA wala map, O(1) (session map Redis: userId -> server)
 3b  karodon taar, ek server ki memory           ->  kai chat server + LB, kam thread bahut taar (event loop)
 3c  server gira, 1 lakh ek saath judne aaye     ->  thoda-thoda, har phone alag waqt (backoff + jitter)
 4   har server baaki 99 se taar jode?           ->  chhotu address le ke jaaye (Redis pub/sub); map me TTL
 5   group ke 500, ek message 500 kaam           ->  ek dabbe me ek baar (DB, chat_id), 500 copy nahi
 5b  DB me likha, pub/sub se pehle server gira   ->  pehle DB, sent = false (outbox) + relay; 1-2 chhotu extra
 5b.2 backup chhotu ko kaise pata                ->  deewar ki parchi: message + parchi ek saath (outbox row)
 5c  late chhotu + backup, #980 do baar          ->  parchi + register pe DONE ek saath; bhejna DB ke bahar (5d)
 5d  dono chhotu ek pal me, DONE nahi dikha      ->  bahar wala aadmi #980 dekh ke dobara phaade (fan-out pe dedup)
 5e  #982 atka, #983 pehle dikha                 ->  server ka number (sequence), phone usi order me lagaye
 6   lift me jawab kho gaya, "hi hi"             ->  har message ki key, same aaye to mana (clientMsgId)
 6b  Ravi ka "mil gaya" kho gaya, dobara aaya    ->  phone number dekh ke dobara wala chhode (idempotency)
 6c  user khud do baar "hi" bheje                ->  dono jaayein: key sirf server / app ke retry pe
 7   "kahan?" pehle dikha, ghadi aage-peeche     ->  number server lagaye, phone ki ghadi nahi (Snowflake / seq)
 7b  #980 atka, Ravi "#981 ke baad do"           ->  server register: jo nahi gaya do, phone sort (store-and-forward)
 8   "12 naye message"                           ->  har member ki ginti: kul - padhe, 980 - 968 (read count)
 9   kisne padha, 4.9 lakh entry                 ->  har member ka ek number, >= 975 to padha (watermark), 500 entry
10   200 MB video, taar jam                      ->  alag raasta S3, message me link (presigned URL) + thumbnail
11   phone band, 2 ghante se "online"            ->  har 5-10 sec heartbeat, chhoota to entry mite (TTL), last seen
11.2 Ravi chahta nahi sabko dikhe                ->  privacy setting, server bhejne se pehle dekhe
11b  Ravi online, khabar 500 contacts ko?        ->  jo chat khole usi ko (subscribe, presence pub/sub)
12   S1 dheema, "nahi, parso" pehle              ->  rok ke mat rakho, deliver turant, phone number se sort
12b  ek chat ek server ya alag-alag              ->  ek = order pakka par sab ruke (head-of-line); kai = phone sort
12c  number kaun lagaye, khatam hoga?            ->  time ko number (Snowflake), group ke server ki ghadi; daava nahi
12d  number ka ek aur raasta                     ->  har chat ka Redis counter (INCR); dikhne wala time server ka
12e  group ke 500 ka server dhoondho?            ->  har server ko ek baar, aage wo apne logon ko (per-server fan-out)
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

Chat pe chala ke:
```
FR   1-to-1 + group (500 tak) · Ravi offline ho to baad me mile · tick (pahuncha / padha) + unread · online / last seen
NFR  S  10 crore ek saath online, roz ~400 crore message
     C  ek chat me order na bigde · do baar na dikhe (server / app ka retry; user khud do baar bheje to dono jaayein)
     A  jaahir, koi alag faisla nahi
     L  message turant
     D  message kabhi na khoye
```

Pehle sawaal: photo / video scope me? (bhejna badi baat nahi: S3 + CDN, kadam 10) · history kab tak? (1 saal / hamesha; DB ka size isi se, kadam 2) · E2E encryption, call scope se bahar

```
Numbers 50 crore user, ~10 crore DAU (ek waqt ~10 crore online) = 10 crore khule taar -> ~100 chat server
        roz ~400 crore message = ~46,000 likhai / sec, ek message ~300 byte -> roz ~1.2 TB
DB      likhai bahut -> Cassandra (shard, replica, ring khud sambhalta)
```

**FR / NFR -> kadam:** 1-to-1 + group = 1, 3, 4, 5, 12c · offline ho to baad me
mile = 2, 7b · tick + unread = 8, 9 · photo / video = 10 · online / last seen = 11, 11b · NFR turant = 1, 3, 4 · kabhi na khoye =
2, 5b · order na bigde = 5e, 7, 7b, 12, 12b · do baar na dikhe = 5c, 5d, 6, 6b.

**Round me Arpan (FR / NFR, scope):** Sabse pehle scope: photo / video bhej sakte hain ya nahi, wo scope pe baat kar lenge. Waise bhejna koi badi baat nahi, AWS S3 hai, CDN hai. FR: 1-to-1 chat hogi, group chat hogi, ek taar se message jaayega aur doosre pe milega. NFR: koi message do baar na dikhe, aur message ka order sahi ho. Par ek baat NFR me hi saaf kar do: agar user khud do baar "hi" bheje (jaise main papa ko "hi" do baar bhej doon), to dono jaayenge; dohra sirf tab rokna hai jab server ya app khud dobara bheje.

**Round me Arpan (numbers + DB):** 50 crore user, 10 crore DAU maan lo (WhatsApp global app hai, 10 crore bhi kam bol raha). Likhai bahut hai, log dhadadhad message bhej rahe, main Ravi ko, Ravi mujhe; crore likhai, jiski koi had nahi, pelam-pel. Isliye Cassandra jaisa DB lunga: shard, replica, ring, ye sab wo khud karta hai, us se hume lena-dena nahi.

```
API     WebSocket           -> message bhejna / aana (taar khula hai, iske liye alag API nahi)
        GET  chat history   -> upar scroll karte jao, purane message load hote jaayein
        POST status / image -> status lagana, photo daalna (baaki kaam, WebSocket ke bahar)
```

**Arpan (API):** WebSocket hai to message ke aadan-pradan ki koi API nahi, wo taar pe hi. Purani chat padhni ho to upar-upar scroll karte jaunga, wo load karta jaayega. Baaki kaam, jaise WhatsApp pe status lagana ya image post karna, unke liye API.

---

## 1. Ravi ka phone har second poochh raha (beech ka dabba, khula taar)

Arpan ne Ravi ko "kahan hai?" bheja. Ravi ka phone har second server se poochhta "mere liye kuch aaya?". 10 crore log
aise poochh rahe, 99% baar jawab "kuch nahi", server poochne walon se hi dab gaya. To server ko poochne ka mauka hi na
do. Kisi ne kuch bheja to seedha bhej do, bas kaam khatam. Beech me aisa dabba rakh do jo jaise hi kuch aaya, turant
doosre bande ko bhej de. Phone band, net nahi, aise pench aage dekhte hain.

**Asli naam:** har second poochhna = polling (band), beech ka dabba = taar wala server (kadam 12 me isko WebSocket gateway kehte), khula taar = WebSocket (ek baar
khula, band nahi hota, server khud push karta). Server pe har khula taar memory khaata hai, isliye event loop:
kuch hi thread, sirf jis taar pe message aaya use sambhalo.

```mermaid
flowchart TB
    X["10 crore phone har second:<br/>mere liye kuch aaya? (99% kuch nahi)"]:::bad
    A["Arpan: kahan hai?"]:::card
    subgraph BD["BEECH KA DABBA<br/>(WebSocket)"]
        W(["Jaise hi aaya, turant doosre ko bhej de<br/>(khula taar, WebSocket)"]):::pill
    end
    R["Ravi ko seedha mila,<br/>poochne ka mauka hi nahi"]:::good
    X -.-> W
    A --> W
    W --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** 10 crore user hain, har koi poochhega "kuch aaya?" to dikkat. To ek taar khula rakh do. Purane time me hote the na, ek doosre ka taar hilaate the: haan bhai mil gaya, taar hila diya. Ek taar hai, usi se message chala jaayega; isi ko WebSocket kehte hain.

## 2. Ravi ka phone band, 2 ghante baad on (dabbe me sanjo lo)

Arpan ne "kahan hai?" bheja, par Ravi ka phone band, 2 ghante baad on hoga. Taar toota pada hai, server ke haath me
message hai, bhejne ki jagah nahi. To server se bol do, ise thodi der apne paas aisi jagah rakh le jahan baad me dekh
paaye. Ek dabba bana le, usme rakh lo: "Arpan ne Ravi ko ye bheja hai." Ravi online hoga to use bhej denge, sanjo lo.
Jaise papa ne mujhe paise de ke kahin bheja, aur uncle ji mile nahi, to main paise apne paas hi rakhunga, kharch ya
phenk thodi dunga.

**Asli naam:** dabba = message store (har message pehle DB me save, phir bhejo; pehle bhejte aur save se pehle gira
to message gaya), online hoga to bhej denge = offline delivery. DB = Cassandra, `chat_id` se baanta (andar ring = consistent hashing): likhai bahut
(46,000 / sec, roz 1.2 TB), padhai hamesha ek chat ki ("aakhri 50 do"), join nahi chahiye (message + parchi ek saath likhne ka kaam batch se, kadam 5). Ek chat ke saare
message ek machine pe, order me.

**Maan lo pooche baantoge kis cheez se:** chat id se, user id se nahi.

**Aur neeche (DB kaunsa, Cassandra kyun):** Chat me likhai bahut hai, roz TB ke hisaab se, to data todna padega. Isliye Cassandra: wo disk pe bas neeche likhta jaata, likhai me bahut tez, aur khud hi machine pe baant deta. Chat id se baantunga, to ek chat ke saare message ek machine pe saath rahenge, aur har cheez ki 3 copy.
**Asli naam:** Cassandra = likhai bhaari, partition key chat_id, 3 copy (RF 3).

*Asli company:* Discord bhi channel id se baanta, par ek purane channel ke saare message ek hi tukde me bahut bade ho jaate. Isliye key = channel id + 10 din ka hissa, har 10 din naya tukda (2017). Padh: https://discord.com/blog/how-discord-stores-billions-of-messages

```mermaid
flowchart TB
    A["Arpan: kahan hai?"]:::card
    X["Ravi ka phone band,<br/>2 ghante baad on"]:::bad
    subgraph SJ["DABBE ME SANJO LO<br/>(message store)"]
        D[("Arpan ne Ravi ko ye bheja hai<br/>(pehle DB me save)")]:::pill
    end
    R["Ravi online: tab bhej denge"]:::good
    A --> D
    A -.-> X
    D --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SJ fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Ravi offline hai to kya message nahi milega? Milega. WhatsApp har cheez DB me store karega, aisa nahi ki Ravi online nahi aaya to message le ke baitha rahe. Maan le papa ne mujhe ek dost ke paas kuch poochhne bheja, uska ghar band hai, to main message apne paas rakhunga; thodi der baad aaunga, ghar khula dikha to message de dunga. Ravi lift me hai, net nahi aa raha, to bhi message DB me hai, net aate hi chala jaayega.

## 3. 100 server, Ravi kis pe? (DSA wala map)

10 crore log, ek server sabke taar nahi pakad sakta, 100 server lage. Arpan ka taar server 3 pe, Ravi ka server 71
pe. Server 3 ko pata hi nahi Ravi kis server pe. To ek map rakh le apne paas, DSA wala map: ye is server pe hai, ye us
server pe. Dhoondhne ki zaroorat nahi, O(1) time me mil gaya. Key-value pe rakh lo.

**Asli naam:** DSA wala map = session map Redis me (`ravi -> server 71`, userId -> server), O(1) me mil gaya = seedha
lookup. Taar toota to server 71 map se Ravi ki entry mita deta.

**Maan lo server gira, 1 lakh log ek saath judne aaye:** backoff + jitter, thodi-thodi request, warna server phir gire.
**Asli naam:** reconnect storm, backoff + jitter.

**Aur neeche (karodon taar, ek server ki memory):** Subah sabne ek saath app khol li, karodon taar khule hain, ek server ki memory jawab de degi. To bahut saare chat server laga do aur aage LB khada kar do. Har server pe bhi har taar ke liye alag aadmi nahi bithana: event loop jaisa, kuch hi thread hain aur jis taar pe message aaya bas usi ko sambhalte hain.
**Asli naam:** event loop (kam thread, bahut connection) + LB ke peeche kai WebSocket server.

*Asli company:* WhatsApp ne ek hi server (24 core, Erlang) pe 22 lakh se zyada taar (TCP connection) ek saath khule rakhe, phir bhi CPU ~42% khaali aur 27 GB RAM bachi thi; matlab ek server bahut saare khule taar jhel leta hai, bas OS ki socket limit badhani padi (2012). Padh: https://blog.whatsapp.com/1-million-is-so-2011

```mermaid
flowchart TB
    S3["Server 3 (Arpan):<br/>Ravi kis server pe?"]:::card
    subgraph MP["DSA WALA MAP (key-value)"]
        M[("Ravi -> server 71,<br/>Arpan -> server 3 (Redis)")]:::pill
    end
    S71["Server 71: O(1) me mil gaya"]:::good
    S3 --> M
    M --> S71
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style MP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Server 71 tak message kaise? 100 x 99 taar (chhota ladka)

Server 3 ko pata chal gaya Ravi server 71 pe. Par message 71 tak pahunche kaise? Har server baaki 99 se seedha taar
jode to 100 x 99 taar, kal 500 server to aur zyada. Ravi online hai, hume pata hai wo kis server pe. To maan le
saamne 10 ladke khade, maine ek chhote ladke ko kaha: "jo address tere paas hai, use le ke chala ja, wahan koi aadmi
hoga, use ye pakda de." Wo dekhega "haan bhai, ye wo ladka hai", aur message pakda dega.

**Asli naam:** chhota ladka = Redis pub/sub: har server apne naam ka channel sunta (`server-71`), server 3 us channel
pe publish karta. Wahan wale ko pakda de = server 71 apne channel se le ke Ravi ke taar pe bhejta.

```mermaid
flowchart TB
    S3["Server 3: Ravi server 71 pe"]:::card
    X["Har server baaki 99 se taar:<br/>100 x 99"]:::bad
    subgraph CL["CHHOTA LADKA<br/>(Redis pub/sub)"]
        P(["Address le ke chala ja,<br/>wahan wale ko pakda de<br/>(Redis pub/sub)"]):::pill
    end
    S71["Server 71: haan, ye wo ladka,<br/>Ravi ke taar pe"]:::good
    S3 -.-> X
    S3 --> P
    P --> S71
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Main server 1 pe khada hoon, Ravi server 100 pe; ek server pe nahi hain, to baat kaise ho? Maan le mere saamne 10 log khade hain, main unme se Ravi ko jaanta hoon. Maine chhotu bulaya: "dekh, saamne blue shirt wala ladka hai, use ye message pahuncha de." "Aur kisi ko jaanna hai?" "Nahi, bas use pahuncha de, aage wo dekh lega." Matlab ek aisi cheez rakh lo jise pata ho Ravi kahan hai: map rakh lo, Redis rakh lo, kuch bhi. Redis me TTL rakh do, Ravi ping karta rahega ki online hai. Arpan server 1, Ravi server 100, map me likha hai, to "Ravi kis taar pe hai, ja wahan pahuncha".

Ye bilkul YouTube jaisa hai. Maine CarryMinati ko subscribe kar rakha hai, 500 logon ne kar rakha hai; video aayega to unhi ko jaayega. Maan le 100 log saamne khade, maine poochha "kise CarryMinati ki video chahiye?", 50 ne haath uthaya, bas unhi 50 ko video de do; peeche 1 crore khade hon, mujhe unse kya.

*Technical me:* "jise pata ho Ravi kahan" = session map (Redis, TTL), "jinhone haath uthaya unhe do" = Redis pub/sub (channel subscribe kiya, usi pe message).

## 5. 500 logon ka group, ek message ke 500 kaam (ek dabbe me ek baar)

Arpan ne 500 logon ke group me "kal party hai" bheja. 500 log 60 server pe bikhre. Har member ke liye alag message
likhein to ek message ke peeche 500 kaam, aur aise messages har second. To use ek dabbe me rakh lo, 500 log khud
aayenge sunne. Kahin rakh do, 500 log jab chahe apna aake sunte rahenge.

**Asli naam:** ek dabba = group message DB me sirf ek baar (`chat_id = college-gang`), 500 log khud aayenge sunne =
members wahi ek message padhte, 500 copy nahi. Group bhi bas ek chat hai jisme 2 ki jagah 500 log; members ki list se
online walon ko map + pub/sub se bhejo, baaki wapas aayein to dabbe se (500 ka behtar raasta: kadam 12, group ka channel).

**5b. Maan lo #980 DB me save ho gaya, par pub/sub tak pahunchne se pehle chat server gir gaya:** Ek server thodi hai,
1-2 chhotu extra rakh lo; ek bimar pada to doosra aayega. Par doosre ko pata kaise chale ki #980 bhejna baaki hai? Main
nikal raha hoon aur chhotu baad me aayega, to parchi pe likh ke deewar pe chipka jaunga: "chhotu bhai ye message yahan
jaana chahiye". Chhotu aayega, parchi padhega, message dene nikal jaayega.
**Asli naam:** extra chhotu = relay ki 1-2 copy (backup), deewar ki parchi = outbox (hamare DB ki table, message ke saath ek saath, dono ya koi nahi (batch),
"ye bhejna hai" wali row), parchi padhne wala chhotu = relay jo outbox padh ke pub/sub pe daale.

**5c. Maan lo pehla chhotu sirf der se tha, wo bhi aaya aur backup bhi, dono ne #980 bhej diya:** Status rakho. Bheja to
parchi pe DONE aur mote register me DONE, dono ek saath (dono ya koi nahi), beech me gire to kuch nahi likha, phir se. Koi aaye aur DONE dikhe
to kaam ho chuka.
**Asli naam:** outbox (hamare DB ki table) ki row ka status (bhejna baaki -> DONE). Par bhejna DB ke bahar hai, to bhejna aur DONE ek
transaction nahi: bhej ke DONE se pehle gira to dobara jaayega. Isliye agla.

**5d. Maan lo dono chhotu ne ek hi pal me parchi padhi, DONE kisi ne likha hi nahi tha, dono bhejne nikle:** Chhotu thode
time ke antar pe uthein. Aur 500 tak ek chhotu nahi pahuncha sakta, to bahar ek aadmi khada karo jo 500 ko jaanta. Chhotu
parchi le ke usko de, wo 500 ko bhej de. Doosra chhotu wahi message laaye to aadmi bole "ye to abhi chala gaya",
parchi phaad ke phenk de. 2, 3, 5 chhotu ek saath aayein, aadmi sambhal lega.
**Asli naam:** bahar wala aadmi = fan-out service, message number #980 = idempotency key, wahi number dobara aaye to
discard (dedup fan-out pe). Kadam 6 wali key ki doosri kahani: wahan phone pe, yahan bhejne wale pe.

**5e. Maan lo aage: #982 "kal Goa chalte hain" ki parchi wala aadmi chai peene gaya, doosre aadmi ne #983 "shaam 5 baje
taiyaar" pehle bhej diya:** Dekh lo kaunsa message pehle aaya tha, wahi pehle jaayega. Time specific hai: is time ye
pehle aaya, to wahi pehle, phir doosra.
**Asli naam:** server ka sequence number (kadam 7 / 12), phone usi order me lagaye; #983 pehle pahunche to bhi #982 ke
baad dikhe.

```mermaid
flowchart TB
    A["Arpan: kal party hai<br/>(500 logon ka group)"]:::card
    X["Har member ki alag copy:<br/>ek message, 500 kaam"]:::bad
    subgraph ED["EK DABBE ME EK BAAR<br/>(DB)"]
        D[("chat_id = college-gang<br/>(group message DB me)")]:::pill
    end
    M["500 log khud aayenge sunne"]:::good
    A --> D
    A -.-> X
    M --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style ED fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Group me message bheja to kya 500 members ko alag-alag jaayega? Nahi, pagal hai kya. Use ek dabbe me phenk do. 500 logon ki ek chat hai, us dabbe me message daal do; jo online aayega, use wo dikhta rahega.

**Isi pe ek aur jawab (round me):**

**Arpan:** Order dekho: message aaya to pehle DB me save karwana padega. Agar pehle college-gang ko bhej diya aur wo gaya hi nahi, to message kho jaayega. DB me save hai to safe hai, server gire ya kuch bhi gire. To DB me save karo aur saath likh do sent = false: abhi gaya nahi. WhatsApp ke paas sab ka track hona chahiye: ye gaya, ye nahi gaya, kab gaya.

Maan le papa ne koi kaam bola, maine "baad me kar dunga" bol ke parchi jeb me rakh li, idhar-udhar ho gaya, so gaya, bhool gaya. Phir tahalte hue jeb me haath daala, parchi mili: "achha, ye kaam karna tha", kaam karke parchi phaad ke phenk di. Waise hi status: server 2 ghante gire ya 10 ghante, pata hai ye message nahi gaya. Server wapas aayega, dekhega sent = false, bhej dega.

*Technical me:* sent = false wala status = outbox row, "wapas aa ke dekhe aur bheje" = relay.

## 6. Lift me "hi" dobara gaya, Ravi ko "hi hi" (ek key)

Arpan lift me, Ravi ko "hi" bheja. Message server pe save ho gaya, par "pahuncha" wala jawab lift me kho gaya. Phone
ko laga gaya hi nahi, "hi" dobara bheja, Ravi ko "hi hi". Message Ravi ke paas chala gaya, par hum lift me the to jawab
hamare paas nahi aaya. To jab network aaye tab bol do "haan bhai, chala gaya", double tick dikha do. Aur message ek
baar issue karwao, doosri baar discard kar do. Ek key rakh lo: "hi" aaya, iske paas ek key hai. Doosra aaya, same
person ko ja raha aur key same hai, to mana kar do: "ye message chahiye nahi, tera pehla ho gaya."

**Asli naam:** key = `clientMsgId` (idempotency key; phone Send dabate hi banata, jaise `m-501`, dobara bhejne pe
wahi; ye banking wali idempotency key hi hai). Key same = dupe copy chhodo, DB me dobara mat likho. Network aaye to
double tick = "pahuncha" ka jawab (ack) dobara bhejo.

**Maan lo ulta: Ravi ke phone ka "mil gaya" kho gaya, server ne message dobara bheja:** Wahi key, lene wale ke phone pe: Ravi ka phone message ka number (seq / clientMsgId) dekhe, pehle aa chuka to dobara mat dikhao.
**Asli naam:** idempotency key (wahi ID dobara aaye to chhodo).
Isi key ki doosri kahani = kadam 5 ka bahar wala aadmi: wo 500 ko jaanta, #980 dobara aaye to "ye to chala gaya" bol
ke phenk de (dedup fan-out pe).

**Key ka pench:** clientMsgId sirf retry ka dohra rokta; user khud do baar bheje to dono jaayein, theek.
**Asli naam:** idempotency sirf retry ke liye.

```mermaid
flowchart TB
    A["Arpan lift me: hi"]:::card
    S["Server: save ho gaya"]:::card
    X["Pahuncha wala jawab kho gaya:<br/>phone ne dobara hi bheja"]:::bad
    subgraph KY["EK KEY RAKH LO"]
        K{"Same person, same key?<br/>(clientMsgId)"}:::pill
    end
    D["Haan: discard, tera pehla ho gaya"]:::good
    T["Network aaya: double tick"]:::good
    A --> S
    S -.-> X
    X --> K
    K --> D
    S --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KY fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Server dheema tha, ya mujhe laga "hi" gaya nahi, ya server ne retry kar diya, kuch bhi ho sakta hai, aur do message aa gaye. Har message ke paas ek key hogi. Server dekhega "ye 'hi' to abhi aaya tha, ye dobara kyun aa raha?" Same key hai to discard. Par main khud papa ko "hi" do baar bhejun to dono jaayenge, wo theek hai; sirf retry wala dohra rukta hai.

## 7. Group me "kahan?" pehle dikha, "kal party" baad me (server lagayega number)

Group me Arpan ne "kal party" bheja, usi second Ravi ne "kahan?". Kuch members ko "kahan?" pehle dikha, aur dono phone
ki ghadiyan bhi 2 second aage-peeche. To numbering kar do: jisne pehle bheja uska pehla aayega, saaf seedhi baat. Par
number phone nahi lagayega, phone lagayega to clash ho jaayega. Phone ko thodi pata kaunsa message pehle aaya, phone
to bas message bhejne wala banda hai. Server ko pata hai kaunsa pehle aaya, kis time aaya. Server lagayega number.

**Asli naam:** numbering = sequence number, server ka, har chat ka apna (`#980`, `#981`; Redis `INCR seq:college-gang`,
ek saath aaye to bhi do alag number). Phone ko thodi pata = phone ki ghadi pe bharosa nahi. Wapas jude Ravi ko jo
nahi gaya wo sab server apne record se deta (neeche "Maan lo #980"), aur phone isi number se sort karta. Redis restart hua to ginti peeche se shuru na ho: us chat ka
aakhri number Cassandra se padh ke wahin se aage.

**Maan lo #980 ka DB save atka, #981 pehle pahunch gaya, Ravi ka phone "aakhri #981" yaad rakhe aur reconnect pe "#981 ke
baad do" bole:** #980 chhoot jaata. Par server chootiya nahi: har user ka record rakhta, ye gaya ye nahi gaya. Ravi wapas
aaya to server apne record se jo nahi gaya wo sab bhejta, phone ke aakhri number se nahi. Message milega hi; order thoda
hile to phone number dekh ke sort kar de. Order kitna strict chahiye, FR me pehle tay (WhatsApp me ek aage-peeche chalega).
Jaise class me teacher: roll number 6 late hai to baaki 100 ki attendance lo, register me likho "6 abhi nahi aaya"; 6 aaye
to 5 ke baad wali jagah bithao. Register server ke paas, kuch khota nahi.
**Asli naam:** har user ka delivery record (store-and-forward; group me har member ka bas ek number "yahan tak pahuncha", kadam 9), reconnect pe pending sab, sequence number se
client-side ordering, ordering = requirement ka faisla.

Isi Maan lo me aur neeche (Priya metro me, #981 aaya #980 atka): chat server bahut hain aur har cheez ki copy hai, to
message khoyega nahi. Server dekhega 2 aa gaya par 1 nahi, to poochhega "1 kahan rah gaya". Atka hai to kuch second, 10
ghante nahi (WhatsApp ka server hi down ho wo alag baat). To 2 bhej do, 1 aate hi turant 1 bhej do; phone number se sort
karke sahi jagah laga dega.
**Asli naam:** gap detection (sequence me chhed), deliver turant + client-side reorder.

```mermaid
flowchart TB
    A["Arpan: kal party"]:::card
    R["Ravi: kahan? (usi second)"]:::card
    X["Phone ki ghadi 2 second aage-peeche:<br/>phone number lagaye to clash"]:::bad
    subgraph SN["SERVER LAGAYEGA NUMBER"]
        N(["Jisne pehle bheja, pehla:<br/>#980, #981 (sequence)"]):::pill
    end
    P[("Har user ka record: ye gaya,<br/>ye nahi; jo nahi gaya wo sab do")]:::good
    A --> N
    R --> N
    X -.-> N
    N --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Number kai cheezon ka jod hai, jaise Snowflake ID: usme timestamp hota hai aur aur bhi cheezein; Snowflake andar apna kaam karti hai. Phone ki ghadi pe chhoda to dikkat: maan le Ravi New Zealand me hai, wahan ki ghadi India se aage hai, to maine 1:02 pe bheja aur Ravi ne 1:03 pe, phir bhi Ravi ke phone ka time aage hone se order ulta-pulta ho jaayega. Isliye server tay karega, jaise PUBG me server tay karta hai. Server ki apni ghadi hai, ek jaisa time (UTC jaisa). Arpan ka pehle aaya to Arpan pehla, Ravi doosra.

Aur "server dheema ho gaya to number peeche" WhatsApp jaise app ke liye bolna ajeeb hai: ek dheema hua to doosra turant kaam le lega.

*Technical me:* phone ki ghadi pe bharosa nahi (clock skew) -> server ka number (Snowflake / sequence).

## 8. "12 naye message" (ek ginti)

Ravi ko unread ginti dikhani hai, "12 naye message", group me 980 message, 500 member. To ek ginti rakh lo, Redis me ya
map me ya DB me: Ravi ne itne message padh liye. 50 padh liye, ab neeche 12 aur hain, to 12 ke 12
turant uske phone me daal do.

**Asli naam:** ginti = read count (har member ka har chat me ek ginti), 12 aur hain = unread = chat ke kul message
minus Ravi ke padhe (980 - 968 = 12).

```mermaid
flowchart TB
    G["Group: aakhri #980"]:::card
    subgraph EG["EK GINTI RAKH LO"]
        L[("Ravi ne 968 padhe<br/>(read count)")]:::pill
    end
    U["980 - 968 = 12 naye,<br/>12 ke 12 phone me"]:::good
    G --> U
    L --> U
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EG fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. #975 kisne padha? 4.9 lakh line (number ghata lo)

Arpan ne #975 "kal party" bheja, Info me dekhna kis-kis ne padha. Har message x har member ki line = 980 x 500 = 4.9
lakh entry. Group me double tick aata hai, Info me jaake dekhte hain kisne padha. Sita ka number 978, iska matlab Sita
ne 975 padha, tabhi uski ginti 978 hui. Ravi ka 968, matlab wo bahut der se offline hai, ya pahuncha to bhi usne ye message
read nahi kiya. Number ghata lo, isse pata pad jaayega kisne padha, kisne nahi.

**Asli naam:** ginti 978 matlab 975 padha = read watermark (number >= 975 to padha), number ghata lo = har member ka
bas ek number, 4.9 lakh ki jagah 500 number. Neeli tick tab jab sabka number >= 975.

```mermaid
flowchart TB
    X["Har message x har member:<br/>980 x 500 = 4.9 lakh line"]:::bad
    M["Arpan ka #975: kisne padha?"]:::card
    subgraph NG["NUMBER GHATA LO (har member ka ek number)"]
        S[("Sita: 978")]:::good
        R[("Ravi: 968")]:::bad
    end
    OK["978 >= 975: Sita ne padha<br/>968 < 975: Ravi ne nahi"]:::pill
    X -.-> M
    M --> S
    M --> R
    S --> OK
    R --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style NG fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 10. 200 MB ka video, chat ke taar jam (alag raasta, chhota URL)

Arpan ne group me party ka 200 MB ka video bheja. Ye chat server ke raaste DB me save hota aur 500 ko isi raaste
jaata. Taar chhote text ke liye bane the, video ne sab jam kar diya. Aaj 200 MB, kal koi 500 MB ya 1 GB bhi bhej
sakta. To ise yahan se hatao, alag raaste pe bhej do. Ek alag machine rakh lo: "tu video hai, tu idhar ja", hamari
chat block na kare. Video wahin pada rahe, uska ek chhota URL bana ke sabme bhej do, wo wahin se dekh lenge. Ek insaan
bitha do: "video aayi, mere paas aa ja, main chhota URL bana ke bhej deta hoon", chat server pe koi dikkat nahi.

**Asli naam:** alag machine = S3 (chat server ke bahar), "video aayi, mere paas aa ja" wala insaan = Media Service
(app ko S3 ka presigned upload URL deta, app video seedha S3 me daalti, phir chhota link banta), chhota URL = message
me sirf link, wahin se dekh lenge = video S3 / CDN se. 500 log dekhein to bhi video ki copy ek hi.

**Link ki umar:** presigned URL server ki secret key se, thode time baad expire; thumbnail alag.
**Asli naam:** short-lived presigned URL.
**Ek aur jawab (Arpan, 11-Dec scene-mock):** Ravi 2 ghante baad aaya, link expired. Video S3 me hi hai; expire hona security hai, kitni jaldi wo interviewer se poochho. Ravi app pe aaya to pehle authorize, phir naya link.
**Asli naam:** sign at read time (naya presigned URL jab koi maange), access check pehle.

```mermaid
flowchart TB
    A["Arpan: 200 MB party video"]:::card
    X["Chat ke taar text ke liye:<br/>video ne sab jam kar diya"]:::bad
    subgraph AR["ALAG RAASTA, ALAG MACHINE"]
        S3[("Video wahin pada rahe<br/>(S3 / CDN)")]:::pill
    end
    C["Chat me sirf chhota URL,<br/>sab wahin se dekh lenge"]:::good
    A -.-> X
    A --> S3
    S3 --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. Phone band par "online" dikh raha (register + hilao)

Ravi ke naam ke neeche "online". Ravi ka phone lift me band, taar tootne ka signal server tak pahuncha hi nahi, 2
ghante se Ravi "online" dikh raha, phone band pada. To ek register me likh liya "Ravi online hai". Ab har 3-5 second
baad Ravi ko hilaunga, haath maarunga: "Ravi, tu online hai?" "Haan bhai, online hoon, pareshaan mat kar." Phir haath
maara, jawab nahi diya. Phir maara, phir nahi. 2-3 baar hilaya aur jawab nahi diya, to register se Ravi ka naam kaat
diya, ab wo offline.

**Asli naam:** register = presence entry (Redis), har 3-5 second hilana = heartbeat, 2-3 baar jawab nahi to naam
kaato = entry ki umar (TTL), heartbeat chhoote to apne aap mite. Aakhri heartbeat ka time = "last seen".

**Maan lo Ravi chahta hi nahi dikhe:** privacy setting se last seen band. **Asli naam:** privacy setting check.

```mermaid
flowchart TB
    X["Ravi ka phone lift me band,<br/>2 ghante se online dikh raha"]:::bad
    subgraph RG["REGISTER: RAVI ONLINE HAI (Redis)"]
        H{"Har 3-5 second hilao:<br/>tu online hai? (heartbeat)"}:::pill
    end
    OK["Haan bhai: online"]:::good
    OFF["2-3 baar jawab nahi:<br/>naam kaat diya, offline (TTL)"]:::card
    X --> H
    H -- "jawab aaya" --> OK
    H -. "jawab nahi" .-> OFF
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style RG fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Jaise hospital me koi admit hota hai to heart beat chalti rehti hai, usse pata lagta hai patient zinda hai. Waise hi har 5-10 second phone ping karta rahe ki online hai, Redis me daalte raho. Ping band to Redis se entry hat jaayegi, matlab online nahi.

## 11b. Ravi online aaya, khabar 500 contacts ko? (sirf dukaan me aaye ko)

Ravi ne app khola, wo online ho gaya. Uske phone me 500 contacts. Seedha socho to server 500 ko bata de, par lakhon log
har minute online / offline hote, har baar 500-500 khabar ka toofan, aur 500 me se zyada tar ne Ravi ka naam us waqt
screen pe dekha hi nahi. WhatsApp mujhe notification bhej ke thodi batayega ki dost online hai. Jisne Ravi ki chat
khol rakhi hai, bas use dikhao: 500 me se 10 ne chat kholi, to 10 ko. Jaise gaon me 500 log aur ek electronics ki
dukaan. Nayi LED aayi, to dukaan wala 500 ke ghar nahi jaata, na bahar board laga ke raah chalte ko dikhata. Jo dukaan
ke andar aaya, "aaiye sir, ye nayi LED aayi hai", usi ko dikhata hai. Aur main server se baar-baar poochhta nahi ki Ravi
online hai. Taar to pehle se khula hai (kadam 1). Maine chat kholi to bas server ko pata lag gaya, ab wo usi khule
taar pe mujhe khud bata dega. Dono taraf se taar khula hai.

**Asli naam:** dukaan ke andar aaya = chat kholte hi phone server ko bolta "Ravi ka status batate rehna" = subscribe,
chat band = unsubscribe. Ravi online hua (kadam 11 ka register badla) to server sirf subscribers ko bataye = presence
pub/sub. Isliye kisi ka online dekhna ho to uski chat kholni padti hai.

```mermaid
flowchart TB
    N["Ravi online aaya<br/>(500 contacts)"]:::card
    subgraph DK["DUKAAN: JINHONE RAVI KI CHAT KHOLI (subscribe)"]
        S{"Sirf in 10 ko batao:<br/>Ravi online (pub/sub)"}:::pill
    end
    Y["10 log jinki chat khuli:<br/>online dikha"]:::good
    X["Baaki 490: kuch nahi bheja<br/>(chat kholenge tab dikhega)"]:::bad
    N --> S
    S -- "chat khuli" --> Y
    S -. "chat band" .-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 12. "Nahi, parso" pehle, "kal milte hain" baad me (phone number se order lagaye)

Ravi ne Arpan ko "kal milte hain" phir "nahi, parso" bheja. Pehla server S1 se gaya, doosra S2 se, S1 dheema tha.
Arpan ke phone pe pehle "nahi, parso" aaya, phir "kal milte hain", Arpan galat samjha. To pehle to koshish karo ki ek
chat ke dono message ek hi server se jaayein. Phir bhi alag server se gaye, to bhi hume pata hai server pe pehle kaun
aaya tha: "kal milte hain" pehla, "nahi, parso" doosra. Pehle aaya wo pehle dikhe, aisa mat rakho. Jab dono phone pe
pahunch jaayein, phone unhe sahi order me laga ke dikhaye. Aur S1 bahut dheema ho to S2 wale ko rok ke nahi rakhenge,
message to jaana hi hai. Thodi der ulta dikh sakta hai, phir apne aap theek ho jaata, WhatsApp me bhi aisa dekha hai.
Perfect jawab nahi hai.

**Asli naam:** server pe pata kaun pehle aaya = har chat ka sequence number (kadam 7), phone sahi order me lagaye =
client number se sort kare, aane ke order se nahi. Dheeme ke liye doosra mat roko = deliver turant, baad me reorder.

**Maan lo interviewer kheeche: number kaun lagayega, aur ye kabhi khatam to nahi hoga:** message server pe jis time
aaya, usi time ko number bana do; time hamesha badhta hai, to number bhi, aur phone usi se order lagata hai. Ghadi kaunsi? Har group ka apna ek
server hota hai: 500 logon ka group hamesha server 7 pe jaata hai, to number server 7 ki ghadi se lagega; ek group ke do
message alag-alag server pe nahi jaate. 10 din baad group server 20 pe gaya, to ab server 20 ki ghadi. Par "kabhi
khatam nahi hoga" jaisa daava mat karo: interviewer "maan lo 50 saal me bhar gaya to?" kheench sakta hai aur point
wapas lena padta hai. Seedha dhaancha bolo: har message ko ek order number, phone usi se lagata hai.

**Asli naam:** time se
number = Snowflake ID (time + machine + chhota counter, FOUNDATIONS 13), ya har chat ka sequence number; ek chat hamesha ek hi server pe (chat id se server tay), server
badle to wahan number pichhle aakhri number ke aage se shuru.

*Asli company:* Twitter ne Snowflake banaya: ID = time + machine number + us machine ka counter (64 bit), machine aapas me poochhe bina number deti; number time ke hisaab se LAGBHAG sorted hai (1 second ke andar aage-peeche ho sakta), isliye group ka ek server hi number lagaye to order pakka (2010). Padh: https://blog.x.com/en/engineering/announcing-snowflake

**Maan lo number Snowflake hai, Ravi ke unread kaise ginoge (Arpan, 12-Dec scene):** ek number machine Office aur Family dono group ko number de rahi (701 Office, 702-703 Family, 704 Office ...), to `aakhri - padha` saare groups gin leta. Arpan: "is number se lena-dena nahi. Server ko pata hai Ravi kahan tak gaya; Ravi offline hai to uske liye parchi rakhte jao, 1, 2, 3 ... 15. Jitni parchi rakhi, utne unread; online aaya to saari ek saath bhej do." = unread ki ginti har user + har chat ki alag (counter), Snowflake sirf message ka order / id.

**Maan lo group me 500 log, har message pe 500 logon ka server dhoondhna padega:** 500 baar kyun bhejna. Ek taar-server
se 10 log jude hon ya 500, chat server us server pe message ek hi baar bhejta hai, aage wo server apne jude logon ko de
deta hai. Do alag dabbe: taar wala server = WebSocket gateway (jahan phone juda), group wala server = chat server (jo
number lagata).

**Asli naam:** per-server fan-out, Redis pub/sub (har gateway group ka channel sunta, chat server ek baar daalta).

**Aur neeche (ek server ya alag-alag, trade-off):** Isme trade-off hai. Ek chat ke saare message ek hi server se bhejo to order pakka, par wo server dheema hua to saare message ruk jaayenge. Alag-alag server se bhejo to koi nahi rukta, par kuch message pehle pahunch sakte, unhe phone pe sort kar do. Jaise 3 ladke 3 message le ke aaye, main har ek se poochhunga "tere paas kab aaya", jo pehle aaya wo pehle.
**Asli naam:** ek chat ek server = order aasaan par ek dheema to sab ruke (head-of-line blocking); kai server = koi nahi rukta, phone number se sort kare.

**Isi pe ek aur raasta (number Redis se):** Number Redis se le lo, har chat ka ek counter, 44 ke baad 45. Redis ek baar me ek hi number deta, to do message ko same number kabhi nahi milega. Message pe jo time dikhta hai wo server ki ghadi ka, par order usi number se lagega.
**Asli naam:** har chat ka seq = Redis INCR; dikhne wala time = server ki ghadi (NTP), order = seq.

```mermaid
flowchart TB
    R["Ravi: kal milte hain, phir nahi parso"]:::card
    S1["S1 (dheema): kal milte hain"]:::bad
    S2["S2: nahi, parso"]:::card
    subgraph PK["PHONE SAHI ORDER ME LAGAYE"]
        N(["Server ka number: kal = pehla,<br/>parso = doosra"]):::pill
    end
    A["Arpan: thodi der ulta,<br/>phir apne aap theek"]:::good
    R --> S1
    R --> S2
    S1 --> N
    S2 --> N
    N --> A
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Isi pe ek aur jawab (round me):**

**Arpan:** Group me maine bheja "hi bhai logo kaise ho", phir "shaam ko ghoomne chalte hain". Dono alag server pe ja sakte hain, maan lo server 1 aur server 3. Server 3 tez tha, usne apna pehle nikaal diya; server 1 thoda dheema. To neeche wala upar dikhega. To peeche ek banda khada kar do: sab pe number likha hai, pehla ye tha, doosra ye; pehla aate hi number se sort karke dikha do. Thodi der upar-neeche dikh sakta, par kuch second ki baat hai, aakhir me sort ho jaayega. 1 minute, 10 minute peeche chal raha ho, aisa nahi; aisa ho to us server ko hatao, doosra laao.

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    A(["Arpan"]):::pill -- "WebSocket" --> S1["Chat server S1"]:::card
    S1 --> DB[("DB: message store + outbox table,<br/>pehle likho")]:::pill
    DB --> OB["Chhotu (relay):<br/>outbox padh ke bheje"]:::card
    S1 --> SM[("Session map (Redis)<br/>Ravi kis server pe")]:::card
    OB --> PS["Redis pub/sub"]:::card --> S7["Ravi ka server S7"]:::card
    S7 -- "WebSocket" --> R(["Ravi"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [CHAT_HAND_NOTES.md](CHAT_HAND_NOTES.md)

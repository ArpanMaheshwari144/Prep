# Rate limiter: Arpan aur Ravi ke "OTP bhejo" button ki kahani

Arpan ki app me "OTP bhejo" ka button hai, aur har OTP pe SMS company ka bill. Ravi ne mazaak me script chala di jo
har second 1000 baar button dabati hai. Kaam: ek bande ki ek had, paar ho to mana, asli log na atkein, aur limiter
khud site ko dheema na kare.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
+--------+     +-----------+     +------------------------------+     +-----------------+     +------+
|  User  | --> |  CDN      | --> |  Gateway: RATE LIMITER       | --> |  Servers (5)    | --> |  DB  |
+--------+     +-----------+     |  (sabse aage, bodyguard,     |     |  (app)          |     +------+
                                 |   server se pehle)           |     +-----------------+
                                 |  token hai -> andar jaane do |
                                 |  khatam -> gate pe ruko      |
                                 +------------------------------+
                                        |                |
                                        v                v
                        +-----------------------+   +--------------------------------+
                        |  Redis: token bucket  |   |  Rate limiter ka DB            |
                        |  har request = DECR   |   |  Postgres: niyam (kis user ko  |
                        |  khatam to ruko,      |   |  kitne token); chalti ginti    |
                        |  phir bharega         |   |  Redis me. JSON jaisa ho to    |
                        |                       |   |  DynamoDB                      |
                        +-----------------------+   +--------------------------------+

LB is box me nahi: hum rate limiter bana rahe, LB aage-peeche kahin bhi ho sakta.
Niyam ka DB (Arpan, 11-Dec): kis user ko kitne token, ye user ki jaankari Postgres me (kam badalti); token bucket me sirf chalti ginti. Har cheez bucket me nahi rakh sakte (1 crore user). Limiter har request pe DB nahi jaata: niyam limiter ki memory / Redis me, badle to refresh; chalti ginti sirf Redis me.
SMS company bhi nahi: wo alag cheez, sirf deep dive me.

saath me: check + token nikaalna EK saath (Lua script) · had paar -> 429 + "itne second baad aana"
          baar-baar todne wala -> ban list / WAF, gate pe hi wapas
          Redis gira -> dono khule, gateway apni kachchi ginti se 5-5 karke (local fallback)
          login se pehle dheeli had (IP / number), login ke baad userId pe kadi
          3 region -> ginti ghar region ke Redis me (+91 = India)
          SMS company giri -> line (queue), worker uski raftaar se bheje (kadam 9)

 1   script har sec 1000 OTP, bill chadha  ->  ek bande ki had (rate limit per user, paar to 429)
 2   10 server, har ek ki alag ginti       ->  ginti ek jagah, diary me har request -1 (central counter, Redis DECR)
 2b  ginti DB me kyun nahi                 ->  limiter har request ke aage, DB disk dheema; Redis = RAM
 3   khaata badla, 3 second me 10 OTP      ->  dabbe se token, apni raftaar (token bucket: max 5, har 2 min 1, burst)
 3b  aur tareeke kaunse                    ->  fixed / sliding window, leaky bucket; token bucket simple + burst
 3c  10 crore dabbe, token bharta kaun     ->  koi job nahi, request pe hisaab: beeta time x rate (lazy refill)
 4   20 request ek saath, "tokens = 1"     ->  check + nikaalna ek baari me (Lua script, atomic)
 4b  Lua hi dheemi / atki                  ->  script chhoti, loop nahi; zyada bheed to Redis cluster (shard)
 4c  +1 hua, umar lagane se pehle gira     ->  +1 aur umar ek saath ya kuch nahi (INCR + EXPIRE ek Lua me)
 5   bouncer kamre me, 1000 ghus gaye      ->  bouncer gate pe, server se pehle (API gateway)
 6   bouncer ki diary (Redis) giri         ->  replica; sab gira to dono khule, bouncer 5-5 (fail-open + local had / N)
 6b  OTP band = bank transfer atka         ->  sirf shaq wale ka band (2-3 sec me 5); kaun suspicious = alag hissa
 7   script 429 khaati, phir bhi maarti    ->  baar-baar tode to ban list / WAF, gate pe bina gine wapas
 7b  pattern pakadna kaise                 ->  Kafka se pattern (kitni baar, kaunse endpoint); IP ban kuch der ka (TTL)
 8   naya number har baar, office ek WiFi  ->  login se pehle dheeli had, baad me userId pe kadi; hazaar baar = WAF
 8b  bot cloud machine se aata             ->  AWS / Azure ki IP login page pe WAF me band (datacenter IP list)
 8c  login ki had aur baaki ek hi?         ->  login ki alag kadi had, baaki ki alag (per-endpoint, 429 + Retry-After)
 8d  had asli user pe bhaari               ->  perfect nahi; passkey / Authenticator (MFA), bot koshish hi nahi kar paaye
 9   result ka din, SMS company giri       ->  server badhao + line lagwao, ek-ek karke (queue, Kafka, worker raftaar)
 9b  OTP line me atka, der se nikla        ->  har OTP pe umar, nikalte waqt khatam to phenko (message TTL)
 9c  ek aur raasta: server hi bhar gaya    ->  global cap, upar 503; kam zaroori pehle hatao (load shedding)
 10  VPN se 3 region, 15 OTP               ->  ek ghar region, ginti wahin ke Redis me (home region)
 10b login se pehle sirf phone number      ->  +91 dekh ke ghar India; IP badle, number nahi (country code)
 11  cache usi Redis, Ravi ka dabba gaya   ->  alag Redis; ek me ho to LRU hatao (noeviction) + cache pe TTL
 11b noeviction, phir bhi memory bhari     ->  dekha hua page TTL kam, miss pe DB; aakhir Redis tod do
 12  PDF 10 sec, had me phir bhi bhar gaya ->  bank ka guard: andar kitne, jitne nikle utne andar (concurrent limiter)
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

Rate limiter pe chala ke:
```
FR   request had me hai to jaane do · had paar to 429 + "itne second baad aana"
NFR  S  50 lakh request / sec pe bhi limiter khud rukawat na bane
     C  ginti ek jagah sahi: kisi bhi server pe jaaye, VPN se region badle, had ek hi
     A  limiter / Redis gira to site na gire (khula chhodo)
     L  har request pe check, isliye bahut tez (request dheemi na ho)
     ginti kho gayi to bucket phir bhar jaati = D ki zaroorat nahi
```

```
Numbers nahi: rate limiter lagta hi tab jab traffic bahut (10-50 lakh request / sec); numbers se design nahi badalta.
        Ek Redis kam pade to tukde + copy (sharding + replica), wo AWS sambhalta.
        Chhoti site (hazaar request) bina rate limiter ke bhi chal jaati hai: koi script maarta
        dikhe to IP ban karo, phir rate limiter laga do. Par 50 lakh / sec pe kisi ne 50,000 maar
        di, to logs me 4-5 din baad pata chalega; isliye wahan lagana hi lagana hai.
```

```
API     POST  check          -> jaane do ya 429 (+ kitne second baad aana)
        GET   limit          -> kitni had bachi
```

**API (Arpan):** Pehle laga user wali API (GET / POST to koi bhi maarega), phir dimaag me aaya: rate limiter to hum andar bana rahe, to API bhi andar wali. Gateway / server poochhe: is user ki ginti kitni, jaane doon ya nahi. Token bucket hi to had hai; token khatam ho to bucket apne aap waqt ke saath bharti (kadam 3), isliye reset ki zaroorat nahi. GET laaye kitni bachi, POST se check.

**Asli naam:** rate limiter = andar ki service, uski API gateway / server bulata (internal API), user seedha nahi.

---

## 1. Ravi ki script, dhadadhad SMS (ek bande ki had)

Mera ek app hai, ek service hai jiska main roz bill de raha. Ravi ne aake script chala di, ab dhadadhad SMS ja rahe,
bematlab, server dab gaya aur SMS company ka bill chadh raha. To limit lagao. Aisa nahi ki 1000 hai, 10,000 hai, 20,000
chala le; ek bande ke liye ek threshold hona chahiye. Rate limit ka kaam yahi hai, limit lagana.

**Asli naam:** ek bande ka threshold = rate limit per user, had paar to mana = 429 (saath me Retry-After: kitni der
baad aao).

```mermaid
flowchart TB
    R["Ravi ki script: dhadadhad SMS,<br/>bematlab, bill chadh raha"]:::bad
    subgraph LM["LIMIT LAGAO"]
        T(["Ek bande ke liye threshold<br/>(rate limit per user)"]):::pill
    end
    X["Had paar: mana (429)"]:::bad
    OK["Had me: OTP gaya"]:::good
    R --> T
    T -. "paar" .-> X
    T --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LM fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. 10 server, har ek ke paas ginti alag (hisaab main rakhunga)

Ginti server apni memory me rakh raha tha. App 10 server pe, load balancer Ravi ki requests baant deta. Har server ke
paas Ravi ki ginti kam, har server sochta "had me hai", aur Ravi 5 ki jagah 50 OTP le gaya. Maan le mere paas 5 aadmi
khade, har ek bol raha "abhi had me hai, ek aur bhej sakta". Ye to galat bata rahe. To main inko kahunga: tu chhod, tu
mujhe bata, phir main bataunga kitni request hain. Ek ne bataya 1, doosre ne 2, main count karta rahunga 1 + 2 + 3 +
4. Hisaab-kitaab main apne paas rakhunga.

**Asli naam:** hisaab main rakhunga = central counter (Redis), har request pe ek hi jagah ginti +1. Redis isliye ki
RAM me hai: limiter har request ke aage khada hai, turant haan ya na chahiye, aur DB disk pe hai (dheema).

**Isi pe ek aur misaal (mall ka bodyguard, diary):** Aakhri had server tay nahi karta, peeche ek aadmi ki diary karti hai: har request pe ek ghatao, 0 hua to bas.
**Asli naam:** sab server ek hi jagah shared atomic DECR.

```mermaid
flowchart TB
    subgraph FA["5 AADMI (10 server), har ek ki apni ginti"]
        A1["Server 1:<br/>abhi had me hai"]:::bad
        A2["Server 2:<br/>abhi had me hai"]:::bad
    end
    subgraph HM["HISAAB MAIN RAKHUNGA"]
        R[("Tu chhod, mujhe bata:<br/>1 + 2 + 3 + 4<br/>(central counter, Redis)")]:::pill
    end
    A1 -- "ek aaya" --> R
    A2 -- "ek aaya" --> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style FA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style HM fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Khaata badla, 3 second me 10 OTP (token ka dabba)

Ginti ka khaata ghadi se tha: 10:00-10:10 ek khaata, 10:10-10:20 agla, har khaate me 5. Ravi ne 10:09:58 pe 5 liye,
khaata badla, 10:10:01 pe phir 5, 3 second me 10. To had ek dabbe me rakh lo, har bande ka apna dabba: is dabbe se
token nikaalo aur aage badho. Dabbe ki ek raftaar hoti hai, itne second me ek token. Dabba apni raftaar se bharta,
user apni raftaar se aata. User der tak nahi aaya to uska dabba poora bhara
(had tak, 5 token), to ek saath 5 le sakta, koi dikkat nahi.

**Asli naam:** ghadi ka khaata = fixed window (edge pe dugni), token ka dabba = token bucket, apni raftaar se bhare =
refill rate (OTP: max 5, har 2 minute me 1, aam raftaar 10 min me 5, request aane pe hi hisaab = lazy refill), der baad aaya to bahut token =
burst allow. Sirf 2 number rakhne padte (kitne bache, aakhri baar kab).

**Maan lo aur tareeke:** fixed window, sliding window, leaky bucket bhi hain; token bucket popular, burst allow, simple.
**Asli naam:** fixed / sliding window, leaky bucket, token bucket. Sliding window me har request ka time likhna zaroori nahi, do ginti kaafi: pichhla minute 42, ye minute 18, 15 second beete to 42 x 0.75 + 18 = 49.5. *Asli company:* Cloudflare yahi karta hai, 40 crore request me sirf 0.003% galat (2017). Padh: https://blog.cloudflare.com/counting-things-a-lot-of-different-things/

**Aur neeche (token bharta kaun):** Token bharne ki koi background job nahi, 10 crore dabbe kaun bharega. Request aayi tab hisaab: pichhli baar se kitna time beeta, utne token jodo (had tak), phir ek nikaalo.
**Asli naam:** lazy refill, tokens = min(max, tokens + (abhi - pichhla) x rate).

```mermaid
flowchart TB
    K["Khaata badla: 10:09:58 pe 5,<br/>10:10:01 pe phir 5"]:::bad
    subgraph DB["HAR BANDE KA DABBA (token bucket)"]
        D[("Dabbe se token nikaalo,<br/>aage badho (max 5)")]:::pill
        F["Apni raftaar se badhe<br/>(2 min me 1)"]:::card
    end
    OK["Token mila: OTP gaya"]:::good
    X["Dabba khaali: 429<br/>(token bucket)"]:::bad
    K --> D
    F --> D
    D --> OK
    D -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Ek token, 20 request ek saath (ek hi baari me, Lua)

Ravi ke dabbe me 1 token. Script ne ek pal me 20 request maari, 10 server pe. Har server ne Redis se padha "tokens =
1", har ek ne ek nikaala, 20 andar ghus gayi. Pehle socha Ravi ko 10 alag server pe jaane hi mat do, uska ek home
server ho. Par asli baat ye: Redis single thread hai, ek waqt me ek hi kaam chalata. To padhna, jaanchna aur nikaalna
teeno ek hi baari me kar do, beech me koi ghus hi na paaye. Jaise banking me check aur update ek hi me karte hain.

**Asli naam:** Redis ek command ek waqt (single thread), par alag-alag GET aur DECR ke beech doosra server ghus sakta,
isliye single thread akela kaafi nahi. Sab ek hi baari me, andar koi ghus na paaye = Lua script (check + nikaalna
atomic; Lua kai command ko ek command bana deta, Redis use ek baar me chalata; sirf DECR ho to wo khud ek command, Lua nahi chahiye), banking wala check aur update ek me = wahi atomic check-and-update. 20 line me lagti hain: 1 ko token mila,
baaki 19 ko 429.

**Maan lo counter wala tareeka:** har request pe +1, pehli pe 60 sec ki umar. Ravi ki pehli request pe +1 ho gaya aur umar lagane se pehle server
gira. Counter bina umar ke pada rahega, Ravi hamesha ke liye atka. Isliye +1 aur umar ek hi kaam: ya dono likhe jaayein ya kuch nahi, phir dobara try.
**Asli naam:** INCR + EXPIRE ek Lua script me (atomic); bina umar ki key kabhi expire nahi hoti.

**Maan lo Lua hi atki:** Lua chalte waqt poora Redis atakta, isliye script chhoti, loop nahi; ek machine lakh command /
sec, zyada to shard.
**Asli naam:** Lua atomic par blocking, Redis cluster.

**Isi pe ek aur misaal (10 chhotu, ek token):** Ravi ka ek hi token mere paas hai. 10 chhotu ek saath aaye to ek-ek karke jawab: pehle ko token, baaki ko "khatam, ghar jao".
**Asli naam:** atomic check + DECR.

**Maan lo bheed badhi, primary garam; engineer bola "dabba DEKHNA replica se, token NIKAALNA primary pe" (18-Dec):**
ye soch hi galat. Dekhna aur ghataana ek hi kaam (upar wala Lua), do jagah nahi baant sakte. Replica peeche: primary pe 1
token, replica 3 dikha rahi, Ravi ko 1 ki jagah 3 entry. Chalana hai to dono hamesha sync, aur sync toota to sabko jaane
dena padega, galti hamari; ek aur sir-dard, ghaate ka sauda. Team lead hota to approach soch leta par lagne nahi deta:
check + ghataana ek saath, primary pe hi.
**Asli naam:** replication lag; check-and-decrement atomic primary pe, read replica se nahi; "hamesha sync" = synchronous
replication (har write pe intezaar, dheema) = trade-off.

*Asli company:* GitHub ke rate limiter me yahi hua: check replica se padha (purana window zinda), increment primary pe gaya; request reject hui par header me "Remaining 5000". Fix: window kab khatam ye app khud rakhti, replica ka purana data nahi maanti (2021). Padh: https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/

```mermaid
flowchart TB
    S1["Ek pal me 20 request, 10 server:<br/>sabne padha tokens = 1"]:::bad
    subgraph EB["EK HI BAARI ME (Redis ek waqt ek kaam)"]
        L(["Check + nikaalo ek saath,<br/>andar koi ghus na paaye<br/>(Lua script)"]):::pill
    end
    B["Jaise banking me<br/>check + update ek me"]:::card
    OK["1 ko token"]:::good
    X["Baaki 19 ko 429"]:::bad
    S1 --> L
    B -.-> L
    L --> OK
    L -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style EB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Bouncer andar kamre me baitha (bouncer ko gate pe bithao)

Limiter OTP Service ke andar tha. Script ki 1000 request LB se, beech ke server se hote hue OTP Service tak pahunchti, wahan mana.
SMS nahi gaya, par raaste ke saare server bojh utha rahe. Mere ghar me ek security guard hai jo kehta 10,000 log andar
nahi aa sakte, par wo main gate pe nahi, andar kamre me baitha hai. Ghar ke andar to 1000 log ghus gaye. To use bahar
gate pe bitha do, ghar me koi ghuse hi nahi, gate pe hi hata do.

**Asli naam:** guard andar kamre me = limiter service ke andar, guard gate pe = limiter API Gateway pe (mana wali request
app tak pahunchti hi nahi, aur har service ko apna limiter nahi likhna).

```mermaid
flowchart TB
    U["Script ki 1000 request"]:::bad
    subgraph GT["MAIN GATE"]
        G(["Bouncer yahan bitha do<br/>(API Gateway + limiter)"]):::pill
    end
    subgraph GH["GHAR KE ANDAR"]
        O["Kamre (OTP Service):<br/>koi ghus hi na paaye"]:::good
    end
    U --> G
    G -- "sirf had wale" --> O
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style GH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Bouncer ki diary (Redis) giri (dono khule, bouncer 5-5 karke bheje)

Gate ka bouncer har request ginta hai aur ginti apni diary (Redis) me likhta hai. Wo diary hi gir gayi. Pehle to Redis ki copy (replica) hai, wo sambhal legi. Worst case
sab gira. Ab ya sabko jaane do ya sabko roko? Redis gira hai, API gateway (bouncer) thodi gira. OTP band nahi kar sakte:
kisi ka zaroori bank transfer ho raha, OTP nahi aaya to wo kya karega, rate limiter ka kaam ye nahi. Feed band karna bhi
galat, koi zaroori reel upload kar raha ho. To dono khule rakho, aur bahar khade bouncer ko bol do "ek saath 1000 andar mat
bhejna, 5-5 karke bhejna". OTP band karna ho to sabka nahi, sirf shaq wale ka: jisne 2-3 second me 5 OTP
maang liye, sirf uske liye gate band; apni range me maangne wale ke liye khula.
Chor wo jo mask pehen ke aaya (1 second me 5-6 OTP); bhala aadmi "papa ka dost" bole to papa se verify karao, phir andar.
Aur suspicious kaun, ye dekhna rate limiter ka kaam nahi: limiter ne apna kaam kar diya (OTP bhi chalu, feed bhi), suspicious
kaun ye system ka alag hissa dekhe.

**Asli naam:** dono khule = fail-open; bouncer 5-5 karke bheje = har gateway apni memory me kachchi ginti se had lagaye
(local fallback limiter: Redis jitni sahi nahi, thodi dheeli, par darwaza poora khula nahi). Redis ki replica pehle bachav. Shaq wala (2-3 sec me 5 OTP) = sirf us user pe block, sab pe nahi. Local fallback me har gateway ko had / N (100 / 5 gateway = 20), warna user 5 gateway ghoom ke 500 le jaata.

**Isi pe ek aur misaal (club ka bodyguard):** Redis gira to bodyguard ko bolo: VIP ne reservation karwa rakha hai, unhe mat roko; aira-gaira nathu-khaira ko roko.
**Asli naam:** had ke andar wala jaata, sirf shaq wala rukta.

```mermaid
flowchart TB
    R[("Bouncer ki diary (Redis) giri<br/>(pehle replica sambhale)")]:::bad
    G["Gate ka bouncer (API gateway):<br/>khud nahi gira"]:::card
    subgraph KA["DONO KHULE, PAR HAD KE SAATH"]
        F(["Feed: chalu"]):::good
        C(["OTP: chalu<br/>(bank transfer na atke)"]):::good
        L(["Gateway apni memory me<br/>kachchi ginti: 5-5 karke andar<br/>(local fallback limiter)"]):::pill
    end
    G -. "ginti nahi mil rahi" .-> R
    G --> L
    L --> F
    L --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Script ruki nahi, din-raat maarti (alag dabba, permanent band)

Script gate pe rukti, 429 khaati, par ruki nahi. Din-raat har second maarti, gate ko roz karodon "mana", aur Ravi ko
koi farak nahi. Ek baar mana kiya, do baar mana kiya, teesri baar bhi aaya. To "Ravi bhai, tum yahan aao, mere is
dabbe se jaake baat karo, wo kuch samjhaayega, chhoti si toffee dega." Us dabbe me Ravi ka gala pakad ke wahin bitha
denge: tu ab kahin nahi ja sakta, yahan se hil hi nahi sakta, is site ke liye tu permanent band.

**Asli naam:** ek baar, do baar, teesri baar = baar-baar had todne ka pattern, alag dabba, yahan se hil nahi sakta =
ban list, permanent band = ban wala gate pe bina gine lautta.

**Aur neeche (bouncer bhi roz 1000 se uljha, to pattern dekho):** pehle 1-2 baar chot khaayi to bouncer API gateway pe khada kiya. Ab bouncer bhi roz
1000 logon se uljhta hai. To pattern dekho: ye banda roz-roz aa ke yahi kar raha? Haan to ban karo, WAF me daal do,
block, kahani khatam.
**Asli naam:** roz ka pattern = abuse pattern, WAF me daal do = WAF block list (gateway tak bhi nahi pahunchta).

**Maan lo pattern kaise pakdein:** peeche Kafka se dekho kitni baar aaya, kaunse endpoint jhaanke, us pattern se WAF me.
Ban kuch der ka, kyunki IP badalte rehte; pakka pakda gaya user / account permanent band.
**Asli naam:** request events -> Kafka -> abuse detection consumer -> WAF block list; IP ban = TTL, account ban = permanent.

```mermaid
flowchart TB
    R["Ravi: ek baar mana, do baar mana,<br/>teesri baar bhi aaya"]:::bad
    subgraph AD["ALAG DABBA<br/>(ban list)"]
        B(["Yahan se hil hi nahi sakta<br/>(ban list)"]):::pill
    end
    X["Is site ke liye permanent band:<br/>gate pe bina gine lautta"]:::bad
    R --> B
    B --> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style AD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. Har baar naya number, aur office atka (login ke baad kadi, login se pehle dheeli had)

OTP login se pehle hai, to had phone number pe lagai, par Ravi ki script har baar naya number daalti, har number ki
ginti 1. Had IP pe lagai to subah 9 baje office ke 500 log ek hi WiFi (IP) se aaye, aur 5 OTP ke baad poora office
atka. User login ho gaya to uski saari information aa jaati, userId hamare paas, wahan koi dikkat nahi, kuch kare to
ban kar do. Dikkat login se pehle ki hai, to login pe thodi dheeli had chhod do, par itni dheeli nahi ki koi script
hazaar baar chala de. Google pe password kitni baar guess karega, 2, 3, 5 baar. Hazaar baar koi haath se type nahi
karta, karega to intention theek nahi. Ek banda roz hazaar baar password reset kar raha, kal dekha phir hazaar, ye
insaan ke liye possible nahi, to us IP ko WAF me daal do. Office me hazaar log hain par hazaar log ek saath password
nahi bhoolte, bhoole bhi to ek-do din, isliye pattern notice karte hain. Ek second me login button pe 10,000 request
ek office WiFi bhi nahi kar sakta. Aur 1 lakh me 50,000 bhool gaye to aisa to main har design tod dun, perfect design
koi nahi.

**Asli naam:** login ke baad userId hamare paas = userId pe kadi had, login pe dheeli had = login se pehle IP pe
dheeli had, insaan hazaar baar nahi, pattern notice = script pattern pakadna, IP ko WAF me daal do = WAF block.

**Maan lo login aur baaki ki had:** login ki apni had, baaki ki alag; paar hui to 429. **Maan lo had asli user pe bhaari
(JP Morgan me 5 galat password pe khud atka):** permanent hal nahi; sabse achha passkeys / Authenticator, bot ke paas code hi nahi.
**Asli naam:** per-endpoint limit, false positive lockout, MFA / passkeys.

**Aur neeche (bot cloud machine se aata):** Bot cloud machine ki IP leke aata hai. AWS / Azure ki IP ka pattern ghar ya office ke WiFi se alag hota hai, aur unki list bhi public hai. Login / password page pe cloud ki IP WAF me band. Login pe IP ki kadi had kaam ki nahi: office me 100 log ek IP se, TCS jaise me lakhon.
**Asli naam:** datacenter IP ranges WAF block list; IP had kamzor nishaan, asli deewar MFA / passkey.

```mermaid
flowchart TB
    U["Ravi naye number / office ke 500 log<br/>ek WiFi se"]:::card
    subgraph HD["DO HAD"]
        K(["Login ke baad: userId pe kadi had,<br/>kuch kare to ban"]):::pill
        I(["Login se pehle: IP pe dheeli had<br/>(itni dheeli nahi ki script chale)"]):::pill
    end
    W["Roz hazaar baar password reset:<br/>insaan nahi, IP ko WAF me daal do"]:::bad
    U --> K
    U --> I
    I -. "pattern notice" .-> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style HD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Result ka din, sab had me, phir bhi SMS company giri (line lagwao)

Result ka din, subah 10 baje 1 crore bachche OTP maangte. Har bachcha apni had me, phir bhi OTP Service aur SMS company
dono gire. Mere paas 2-3 log hain jo 10,000 logon ka kaam kar rahe, koi na koi girega hi. To apne log badha do, server
badha do. Aur SMS company ko utni bheed mat jaane do, wo apne hisaab se kaam kar rahi. Line lagwa, aaram-aaram se:
"jaao beta, ek-ek karke; tu nikal, ab tu nikal." Hamare aur SMS company ke beech ek cheez fit kar do jo spike rok le,
aur SMS ab ek ja, ek ja, dheela-dheela, aaram se.

**Asli naam:** log badha do, server badha do = apne server scale, line lagwa, ek-ek karke = queue (Kafka, OTP Service
turant "OTP aa raha" bol deta), beech me cheez jo spike rok le = worker / consumer SMS company ki raftaar se bhejte, saare worker / consumer
ek saanjhi had se (global had, Redis ka ek token bucket).

**Maan lo OTP line me atka, der se nikla, tab tak bekaar:** Line me har OTP pe uski umar likh do. Line se nikalte waqt dekho, umar khatam to phenk do, bhejo mat; bachcha naya OTP maang lega.
**Asli naam:** umar = message TTL / expiry (line se nikalte waqt jaancho), purana OTP SMS company tak jaata hi nahi.

**Isi pe ek aur raasta (upar ek had: global cap, 503):** sab apni had me, phir bhi server bhar gaya: apne server ki global cap, upar 503 ("thodi der baad aana"),
kam zaroori kaam pehle hatao, login / paisa chalta rahe.
**Asli naam:** global limit + 503, load shedding (priority).

*Asli company:* Honeybadger ne maana ki per-customer rate limit batata hai customer kitna bhej sakta, server kitna jhel sakta nahi; isliye CPU 85% paar hote hi load shedding (65% pe sab wapas), aur pehle wo bahar jiska traffic pichhle minute se sabse zyada badha (2026). Padh: https://www.honeybadger.io/blog/load-shedding/

```mermaid
flowchart TB
    U["Result ka din: 1 crore bachche"]:::card
    O["OTP Service: log badha do,<br/>server badha do"]:::card
    subgraph LN["LINE LAGWA, EK-EK KARKE"]
        K[("Line (Kafka)")]:::pill
        W(["Beech ki cheez jo spike rok le:<br/>tu nikal, ab tu nikal<br/>(workers / consumers, global had)"]):::pill
    end
    S["SMS company: aaram se,<br/>apne hisaab se"]:::good
    U --> O
    O --> K
    K --> W
    W -- "dheela-dheela" --> S
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 10. VPN se 3 region, 15 OTP (ghar ka region)

App 3 region me: Mumbai, US, Europe, har region ka apna Redis. Ravi VPN badal-badal ke teeno se OTP maangta, har Redis
sochta "5 hi hue", aur wo 15 OTP le gaya. VPN se aa raha ho to uska ek particular region decide kar lo. Suppose uska
region Mumbai, India ke servers. 3 se maara ya 10 se, uska main region India hai to count India ke Redis pe hoga, US
aur Europe pe nahi. Wahi se count karo, wahi se dekho, uske hisaab se aage badhenge.

**Asli naam:** ek particular region decide = home region, count India ke Redis pe = ginti ghar region ke Redis me. Bahar se aaye to gateway ghar ke
Redis se poochhta, thoda dheema, par asli user zyadatar apne hi region se aata, uske liye 1 ms hi rehta.

**Maan lo OTP login se pehle hai, sirf phone number aata, aur Ravi VPN se US gateway pe, US ko kaise pata is number ka
ghar Mumbai:** phone number har desh ka alag hota hai, hamara +91 se shuru. VPN IP badal sakta hai, number nahi; VPN
chala ke call karun to bhi +91 hi jaata. To +91 dekh ke ghar India, ginti India ke Redis me. Ravi sach me US shift hua
aur wahan ka number liya, to uska ghar US hi hai.
**Asli naam:** +91 se pata = phone number ke country code se home region (koi alag register nahi chahiye), IP badle,
number nahi = VPN se bachav.

```mermaid
flowchart TB
    R["Ravi VPN badal-badal ke:<br/>Mumbai, US, Europe"]:::bad
    US["US gateway"]:::card
    subgraph GR["GHAR KA REGION"]
        IN[("+91 dekh ke ghar India:<br/>count India ke Redis pe")]:::pill
    end
    X["US / Europe pe ginti nahi"]:::card
    R --> US
    US -- "+91" --> IN
    US -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 11. Feed ka cache usi Redis me, Ravi ka dabba phenka gaya (alag Redis, ya LRU hatao)

Ye app sirf OTP login nahi, ek dukaan bhi hai: home page (feed, kadam 6 wala) aur product page. Ravi ka dabba Redis me, abhi
khaali. Kharcha bachane ko company ne usi Redis me home page / product page ka cache bhi daal
diya. Diwali ki raat cache badhta gaya, memory bhar gayi, Redis jagah banane ko purani keys phenkne laga (LRU) aur Ravi ka
dabba bhi chala gaya. Bouncer ko dabba mila nahi, naya Ravi samajh ke bhara dabba bana diya, script 5 OTP aur le gayi.
Pehli baat: feed / product page alag Redis me, Ravi ka dabba alag Redis me, to ye dikkat aati hi nahi. Ek me hi rakhna hai
(kharcha) to LRU nahi laga sakte, kyunki Ravi ke token evict karne ke nahi, wo use honge: LRU hatao, kuch mat phenko. Product
page Diwali ke baad thanda hoga, tab TTL se nikal jaayega.

**Maan lo ek hi Redis, LRU hata diya, aur Diwali ki raat TTL khatam hone se pehle hi memory bhar gayi:** raaste kam ho gaye,
kyunki Redis ko bol diya kuch mat phenk. Ravi ka dabba nahi phenk sakte, to product page me kuch karo. Team pehle se soche:
jo product page dekh liya uska TTL kam kar do, wo jaldi nikal jaayega, Redis balance rahega; jo nahi dekha wo apne TTL pe.
Product page DB se bhi aa sakta, thodi loading zyada, par Redis theek chalega. Phir bhi zyada dikkat hui to sabse baad me
Redis tod do: product page ka alag, OTP ka alag.

**Asli naam:** feed alag Redis, Ravi ka alag = sach (limiter ka dabba) aur cache alag Redis · LRU hatao = `maxmemory-policy
noeviction` (Redis kuch nahi phenkta; bhar gaya to naya likhna error deta, isliye bharne hi mat do) · dekh liya to TTL kam
= cache pe chhota TTL · DB se thodi loading = cache miss pe DB, thoda dheema (graceful degradation).

*Asli company:* GitHub ka rate limiter pehle Memcached me tha jo app ke cache ke saath share tha; cache bhara to limiter ki key evict hui aur client ko waqt se pehle naya window mil gaya. Isliye limiter alag Redis pe gaya (key se shard, Lua se atomic) (2021). Padh: https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/

```mermaid
flowchart TB
    R["Ravi ki request"]:::card
    F["Diwali: lakhon product page"]:::card
    subgraph S1["REDIS 1: SACH (noeviction)"]
        D[("Ravi ka dabba<br/>kabhi phenka nahi jaata<br/>(limiter ka Redis, noeviction)")]:::pill
    end
    subgraph S2["REDIS 2: CACHE (TTL, bheed me chhota TTL)"]
        C[("product page / feed")]:::card
    end
    DB[("DB: cache miss pe<br/>thoda dheema")]:::good
    R --> D
    F --> C
    C -. "nahi mila" .-> DB
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style S1 fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style S2 fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 12. PDF 10 second ki, had me phir bhi server bhara (bank ka guard: andar kitne)

Gate ka bouncer ka niyam: ek banda 1 second me 5 se zyada nahi. Isi dukaan me "order history PDF" ka button. Ek PDF banne
me 10 second lagte, tab tak server ka ek thread pakda rehta. Ravi ka script har second theek 5 bhejta; bouncer ginta "5, had
ke andar, jaane do". 10 second baad andar server pe 50 PDF ek saath chal rahi, saari Ravi ki, thread khatam, baaki logon ka
login bhi atak gaya. Bouncer chup, kyunki wo sirf ginta kitni AAYI; andar kitni CHAL rahi, ye uska kaam hi nahi. Bank ka guard: 5-5 bhejta rahun aur andar bheed lag gayi to fayda kya? Guard dekhe andar abhi kitne hain. Andar 10
ho gaye to sab ruko; 2-3 kaam karke nikle to agle 2-3 andar, 3-4 nikle to agle 3-4. Jitne nikle, utne andar.

**Asli naam:** andar kitne, jitne nikle utne andar = concurrent limiter (ek bande ki ek waqt pe chalti request ki had;
request khatam hui tabhi jagah khaali) · gate ka bouncer ginta kitni AAYI (ghadi se), bank ka guard dekhta abhi andar kitni
CHAL rahi; dono saath khade hote · had bhari to 429.

*Asli company:* Stripe me bhi dono saath hain: "second me kitni" aur "ek waqt pe kitni chal rahi" (concurrent limiter), kyunki bhaari endpoint pe user baar-baar retry karke aur dabata; upar se poore server ke load shedder (2017). Padh: https://stripe.com/blog/rate-limiters

```mermaid
flowchart TB
    R["Ravi ka script:<br/>har second 5 PDF (had me)"]:::bad
    G{"Bank ka guard: Ravi ki<br/>kitni abhi andar chal rahi?"}:::pill
    subgraph IN["SERVER: Ravi ki max 10 ek saath"]
        P[("PDF ban rahi,<br/>har ek 10 second")]:::card
    end
    X(["10 bhari: 429, ruk ke aana"]):::bad
    L["Baaki logon ka login<br/>aaram se chal raha"]:::good
    R --> G
    G -- "jagah hai" --> P
    G -. "10 bhari" .-> X
    P -- "nikli" --> G
    IN ~~~ L
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    linkStyle 4 stroke-width:0px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style IN fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["User"]):::pill --> CDN["CDN"]:::card --> G["Gateway: RATE LIMITER<br/>sabse aage, ban list yahin"]:::pill
    G --> R[("Redis: token bucket<br/>Lua: check + nikaalo ek saath")]:::card
    R -. "had paar" .-> X(["429 + itne sec baad"]):::bad
    R -- "token hai" --> S["Servers (app)"]:::card --> DB[("DB")]:::card
    G --> RDB[("Rate limiter ka DB<br/>Postgres: niyam, kis user ko kitne token")]:::card
    G -. "Redis gira: dono khule, local fallback 5-5" .-> S
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [RATE_LIMITER_HAND_NOTES.md](RATE_LIMITER_HAND_NOTES.md)

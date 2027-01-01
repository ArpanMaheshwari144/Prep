# Rate limiter: hand notes (Arpan aur Ravi, "OTP bhejo" button)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan ki app me "OTP bhejo" ka button hai, har OTP pe SMS company ka bill. Ravi ne mazaak me script chala di jo har second 1000 baar button dabati hai.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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

*Technical me:* "had paar to 429, baad me try" = 429 Too Many Requests + Retry-After, "alag server pe gayi to bhi ek ginti" = central counter (Redis), "consistent" = atomic ginti (Lua), "wahi gira to poora down nahi" = availability (fail-open + local fallback), "office ke IP se 500" = per-user had (IP nahi), "VPN se region badle to ghar region" = home region.

```
API     POST  check          -> jaane do ya 429 (+ kitne second baad aana)
        GET   limit          -> kitni had bachi
```

**API (Arpan):** Pehle laga user wali API (GET / POST to koi bhi maarega), phir dimaag me aaya: rate limiter to hum andar bana rahe, to API bhi andar wali. Gateway / server poochhe: is user ki ginti kitni, jaane doon ya nahi. Token bucket hi to had hai; token khatam ho to bucket apne aap waqt ke saath bharti (kadam 3), isliye reset ki zaroorat nahi. GET laaye kitni bachi, POST se check.

*Technical me:* rate limiter = andar ki service, uski API gateway / server bulata (internal API), user seedha nahi.

&nbsp;


████████████████████████████████████████████████

**1. Server dab gaya, har request pe SMS ja raha, SMS company ka bill chadh raha.**

**▸ Arpan ka jawab**

Mera ek app hai, ek service hai jiska main per din bill de raha. Kisi bande ne aake kuch chala diya, ab dhadadhad SMS ja rahe, bematlab. To limit lagao. Aisa nahi ki 1000 hai, 10,000 hai, 20,000 chala le. Ek bande ke liye kuch threshold hona chahiye. Rate limit ka kaam yahi hai, limit lagana.

*Technical me:* "ek bande ke liye threshold" = rate limit per user, "limit lagao" = had paar to mana (429).


████████████████████████████████████████████████

**2. Ginti server apni memory me rakh raha. App 10 server pe, load balancer Ravi ki requests baant deta. Har server ke paas Ravi ki ginti kam, har server sochta "had me hai", Ravi 5 ki jagah 50 OTP le gaya.**

**▸ Arpan ka jawab**

Maan le mere paas 5 aadmi khade, har ek bol raha "abhi had me hai, ek aur bhej sakta". Ye sab to galat bata rahe. Main inko kahunga: tu chhod, tu mujhe bata, phir main bataunga kitni request hain. Ek server ne bataya 1, doosre ne 2, main count karta rahunga 1 + 2 + 3 + 4. Hisaab-kitaab main apne aap rakhunga.

*Technical me:* "tu chhod, mujhe bata, hisaab main rakhunga" = central counter (Redis), "1 + 2 + 3 + 4" = har request pe ek hi jagah ginti +1.

**▸ Neeche gaye: ginti Redis me hi kyun**

**Arpan:** Ginti DB me nahi rakhenge, DB disk pe hai. Limiter har request ke aage khada hai, turant haan ya na chahiye, isliye Redis (RAM).

*Technical me:* in-memory counter.

**▸ Arpan ki ek aur misaal (mall ka bodyguard, diary)**

**Arpan:** Aakhri had server tay nahi karta, peeche ek aadmi ki diary karti hai: har request pe ek ghatao, 0 hua to bas.

*Technical me:* sab server ek hi jagah shared atomic DECR.


████████████████████████████████████████████████

**3. Ginti ka khaata ghadi se: 10:00-10:10 ek khaata, 10:10-10:20 agla, har khaate me 5. Ravi 10:09:58 pe 5 leta, khaata badla, 10:10:01 pe phir 5. 3 second me 10.**

**▸ Arpan ka jawab**

Had ek dabbe me rakh lete hain, har bande ke liye: is dabbe se token nikaalo aur aage badh jaao. Dabbe pe ek had hoti hai, 5 second me ek token ya 3 second me ek token. Wo apni raftaar se badhega, user apni raftaar se aayega. User aaye nahi to uske paas bahut saare token, to burst allow hai, koi dikkat nahi. Ye token bucket naam ka algorithm hai.

*Technical me:* "dabbe se token nikaalo, aage badho" = token bucket, "apni raftaar se badhega" = refill rate (OTP pe: max 5, har 2 minute me 1, aam raftaar 10 min me 5, khaali baitha user ek saath 5 le sakta), "user aaye nahi to bahut token" = burst allow.

**▸ Maan lo pooche aur tareeke kaunse**

**Arpan:** Token bucket, sliding window, fixed window, leaky bucket; par token bucket bahut popular hai.

*Technical me:* fixed window (edge pe dugni, upar wali dikkat), sliding window (ghadi khisakti), leaky bucket (ek raftaar se nikalta, burst nahi), token bucket (burst allow, simple), isliye token bucket chuna. Sliding window me har request ka time likhna zaroori nahi, do ginti kaafi: pichhla minute 42, ye minute 18, 15 second beete to 42 x 0.75 + 18 = 49.5. *Asli company:* Cloudflare yahi karta hai, 40 crore request me sirf 0.003% galat (2017). Padh: https://blog.cloudflare.com/counting-things-a-lot-of-different-things/

**▸ Neeche gaye: token bharta kaun**

**Arpan:** Token bharne ki koi background job nahi, 10 crore dabbe kaun bharega. Request aayi tab hisaab: pichhli baar se kitna time beeta, utne token jodo (had tak), phir ek nikaalo.

*Technical me:* lazy refill, tokens = min(max, tokens + (abhi - pichhla) x rate).


████████████████████████████████████████████████

**4. Ravi ke dabbe me 1 token. Script ne ek pal me 20 request maari, 10 server pe. Har server ne Redis se padha "tokens = 1", ek nikaala, 20 andar ghus gayi.**

**▸ Arpan ka jawab**

Pehle bola: Ravi ko 10 alag server pe jaane hi mat do, uska ek home server, wahi se jaaye. Phir: Redis single thread application hai, wo ek waqt me ek hi command chalata. Lua script: ye sab cheez ek hi baari me kar de, andar koi ghus hi na paaye. Jaise banking me update aur check ek hi me karte hain, wahi Lua script kar degi.

*Technical me:* "Redis single thread" = Redis ek command ek waqt (par alag-alag GET aur DECR ke beech doosra server ghus sakta, isliye single thread akela kaafi nahi), "sab ek hi baari me, andar koi ghus na paaye" = Lua script (check + nikaalna atomic; Lua kai command ko ek command bana deta, Redis use ek baar me chalata; sirf DECR ho to wo khud ek command, Lua nahi chahiye), "banking me update aur check ek me" = wahi atomic check-and-update.

**▸ Arpan ki ek aur misaal (10 chhotu, ek token)**

**Arpan:** Ravi ka ek hi token mere paas hai. 10 chhotu ek saath aaye to ek-ek karke jawab: pehle ko token, baaki ko "khatam, ghar jao".

*Technical me:* atomic check + DECR.

**▸ Maan lo Lua script hi dheemi ho gayi ya atak gayi**

**Arpan:** Lua dheema ho ya atak jaaye to poora Redis atakta hai, isliye script chhota rakho, loop me nahi. Redis ek line me chalta, RAM hai, ek machine lakh command per second; zyada hoga to shard kar do, cluster hai to koi dikkat nahi.

*Technical me:* Lua chalte waqt Redis aur kuch nahi karta (single thread), isliye script chhoti, loop nahi; ek node ~lakh ops / sec, zyada to Redis cluster (shard).

**▸ Maan lo counter wala tareeka (har request pe +1, pehli pe 60 sec ki umar). Ravi ki pehli request pe +1 ho gaya, umar lagane se pehle server gira.**

**Arpan:** Counter bina umar ke pada rahega, kabhi khatam nahi hoga, Ravi ka hisaab hamesha ke liye bigad gaya. To +1 aur umar do alag kaam nahi, ek hi kaam: ya dono likhe jaayein ya kuch nahi. Ladke ko bula ke bolo "+1 aur 60 dono ek saath likhna, beech me gira to kuch mat likhna, sab pehle jaisa". Kuch nahi hua to dobara try kar lo.

*Technical me:* ladka = Redis (usse ek hi baar me dono kaam karwao) · "dono ek saath ya kuch nahi" = INCR + EXPIRE ek Lua script me (atomic, ya SET key 0 EX 60 NX, phir INCR); bina umar ka counter = key kabhi expire nahi, user hamesha block.

**▸ Maan lo bheed bahut badhi, primary Redis garam. Ek engineer bola: "dabba DEKHNA replica se kar lo, sirf token NIKAALNA primary pe." Ravi ke dabbe me asal me 0 token, par replica peeche hai aur "1 token" dikha rahi. (18-Dec)**

**Arpan:** Engineer ki soch hi galat hai. Dekhna aur ghataana ek hi kaam hai, ise replica pe nahi kar sakte. Primary pe 1 token hai par replica peeche chal rahi aur 3 dikha rahi, to Ravi ko 1 ki jagah 3 baar entry mil gayi, galat ho gaya. Ye chalana hai to dono ko hamesha sync rakhna padega; aur sync beech me toota (gira koi nahi) to sabko jaane dena padega, kyunki galti hamari hai. Ye trade-off hai: ek aur sir-dard paalna, sync toota to ghaate ka sauda. Main engineer / team lead hota to ye approach soch leta, par lagne nahi deta, mana karta: dekhna aur ghataana ek saath.

*Technical me:* "replica peeche" = replication lag · "dekhna aur ghataana ek kaam" = check-and-decrement atomic (Lua) PRIMARY pe hi, read replica se nahi · "dono hamesha sync" = synchronous replication (har write pe replica ka intezaar, dheema) = trade-off.

*Asli company:* GitHub ke rate limiter me yahi hua: check replica se padha (purana window zinda), increment primary pe gaya; request reject hui par header me "Remaining 5000". Fix: window kab khatam ye app khud rakhti, replica ka purana data nahi maanti (2021). Padh: https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/


████████████████████████████████████████████████

**5. Limiter OTP Service ke andar. Script ki 1000 request LB se, beech ke server se hote hue OTP Service tak pahunchti, wahan mana. SMS nahi gaya, par raaste ke saare server bojh utha rahe.**

**▸ Arpan ka jawab**

Mere ghar me ek security guard hai, wo kehta 10,000 log andar nahi aa sakte. Par wo main gate pe nahi, andar kamre me baitha hai. Ghar ke andar to 1000 log ghus gaye, galat ho gaya. Use bahar gate pe bitha de, ghar ke andar koi ghus hi na paaye, gate pe hi hata do.

*Technical me:* "guard andar kamre me" = limiter service ke andar, "guard bahar gate pe" = limiter API gateway pe.


████████████████████████████████████████████████

**6. Gate ka bouncer har request ginta hai aur ginti apni diary (Redis) me likhta hai. Wo diary hi gir gayi. Ya sabko jaane de ya sabko rok de. OTP button ke liye kya, home page (feed) ke liye kya?**

**▸ Arpan ka jawab**

Redis gira hai, API gateway (bouncer) thodi gira. Redis ki to ek copy (replica) bhi hai; worst case sab gira.

OTP band nahi kar sakte: kisi ka zaroori bank transfer ho raha, OTP nahi aaya to wo kya karega, rate limiter ka kaam ye nahi. Feed band karna bhi galat, koi zaroori reel upload kar raha ho. To dono khule rakho.

Bouncer bahar khada hai, use bol do "ek saath 1000 andar mat bhejna, 5-5 karke bhejna".

**Arpan (aage):** OTP band karne ka matlab sabke liye band nahi. Shaq wala kaun, ye dekho: kisi ne 2-3 second me 5 OTP maang liye to wo suspicious, sirf uske liye gate band. Jo apni time range me baith ke OTP maang raha, use mana nahi kar sakte, warna dikkat. Interviewer poochhe "OTP kaise band kar doge, mera bank transaction atka", to bolo: sir sabka nahi, sirf usi ka jisne ek second me 3-4 maang liye.

**Arpan (aage, chor kaun):** Chor wo jo sach me chor hai, mooh pe mask pehen ke aaya: 1 second me 5-6 OTP dhadadhad maang liye, wo suspicious, uske liye gate band, warna faltu pareshan karta rahega.

Bhala-changa aadmi bole "papa ka dost hoon" to pehle papa se verify karao: "naam bata", "Ravi"; "papa, Ravi ko jaante ho?" "haan" to andar bulao. Jo 2 minute me 1 OTP maang raha, wo suspicious nahi.

Aur suspicious kaun, ye dekhna rate limiter ka kaam hi nahi; rate limiter ne apna kaam kar diya (OTP bhi chalu, feed bhi), kaun suspicious ye system ka alag hissa dekhe.

*Technical me:* "dono khule, bouncer 5-5 karke bheje" = Redis gira to fail-open, par har gateway apni memory me kachchi ginti se had lagaye (local fallback limiter, thoda dheela par pura khula nahi); "2-3 second me 5 OTP = shaq, sirf uska band" = OTP pe band sirf us user ka jo pattern tode (per-user block), baaki sabke liye khula; "suspicious kaun, limiter ka kaam nahi" = abuse / fraud detection alag hissa, limiter sirf had lagaye; Redis ki replica pehle. · local fallback me har gateway ko had / N (100 / 5 gateway = 20), warna user 5 gateway ghoom ke 500 le jaata.

**▸ Arpan ki ek aur misaal (club ka bodyguard)**

**Arpan:** Redis gira to bodyguard ko bolo: VIP ne reservation karwa rakha hai, unhe mat roko; aira-gaira nathu-khaira ko roko.

*Technical me:* had ke andar wala jaata, sirf shaq wala rukta.

**▸ Ek aur jawab (Arpan, 19-Dec): ye FAISLA hai, company ka**

**Arpan:** Redis poora gira = extreme case. Rate limiter akela nahi hota: AWS / gateway ki apni had, server khud bhi ginti rakhta, aur bhi bahut cheezein. Isliye aam taur pe khula hi rakhna padega (fail-open), jaane do sabko. Par ye faisle ki baat hai, company ke taur pe hum kya sochte: jis cheez ka misuse ho sakta (OTP, payment), jis pe had zaroori thi, aur hamara limiter kaam nahi kar raha, use rokna hi padega, uska nuksaan hum afford nahi kar sakte. Jo cheez vulnerable nahi (feed kholna, app me kuch bhi dekhna), use jaane do, usse lena-dena nahi.

*Technical me:* fail-open vs fail-closed = per-endpoint faisla: vulnerable endpoint (OTP, payment) = fail-closed jab koi had bachi hi na ho; baaki = fail-open. Upar wala "dono khule + bouncer 5-5" tab, jab gateway ki local ginti chal rahi ho.


████████████████████████████████████████████████

**7. Script gate pe rukti, 429 khaati, par ruki nahi. Din-raat har second maarti, gate ko roz karodon "mana", Ravi ko farak nahi.**

**▸ Arpan ka jawab**

Ek baar mana kiya, do baar mana kiya, teesri baar bhi aaya. "Ravi bhai, tum yahan aao, mere is dabbe se jaake baat karo, wo kuch samjhaayega, chhoti si toffee dega." Us dabbe me Ravi ka gala pakad ke wahin bitha denge: tu ab kahin nahi ja sakta, yahan se hil hi nahi sakta, is site ke liye tu permanent band.

Arpan (aur neeche: bouncer bhi roz 1000 se uljha, to pattern dekho): Pehle 1-2 baar chot khaayi to bouncer API gateway pe khada kiya. Ab bouncer bhi roz 1000 logon se uljhta hai. To pattern dekho: ye banda roz-roz aa ke yahi kar raha? Haan to ban karo, WAF me daal do, block, kahani khatam.

*Technical me:* "ek baar, do baar, teesri baar" = baar-baar had todne ka pattern, "alag dabba, yahan se hil nahi sakta" = ban list, "permanent band" = ban wala gate pe bina gine lautta.

**▸ Maan lo pattern pakadna kaise**

**Arpan:** Kafka peeche chhod do, Kafka se pattern nikalo ki ye kitni baar aaya, kya kiya, kaunse endpoint jhaankne ki koshish kari; ye sab dekho, us pattern ke hisaab se WAF me daal do. Aur ban kuch der ka hota hai, aisa nahi ki wo permanent rahega, kyunki IP badalte rehte hain.

*Technical me:* "Kafka se pattern" = request log events -> Kafka -> consumer (abuse detection), "kaunse endpoint jhaanke" = endpoint scanning pakadna, phir WAF block list. "Ban kuch der ka" = IP ban pe umar (TTL), kyunki IP badalta aur ek IP ke peeche asli log bhi; upar wala "permanent band" = pakka pakda gaya user / account. Dono saath chalte.


████████████████████████████████████████████████

**8. OTP login se pehle, had phone number pe. Ravi ki script har baar naya number daalti, har number ki ginti 1. Had IP pe lagai to subah 9 baje office ke 500 log ek hi WiFi (IP) se, 5 OTP ke baad poora office atka.**

**▸ Arpan ka jawab**

User login ho gaya to uski saari information aa jaati, userId hamare paas, wahan koi dikkat nahi; kuch kare to ban kar do. Login se pehle ki dikkat hai, to login pe thodi dheeli had chhod do.

Par itni dheeli nahi ki koi script hazaar baar chala de. Google pe password kitni baar guess karega, 2, 3, 5 baar. Hazaar baar koi haath se type nahi karta, karega to intention theek nahi.

Ek banda roz hazaar baar password reset kar raha, kal dekha phir hazaar, ye insaan ke liye possible nahi, us IP ko WAF me daal do.

Office me hazaar log hain par hazaar log ek saath password nahi bhoolte, bhoole bhi to ek-do din, isliye pattern notice karte hain. Ek second me login button pe 10,000 request, ek office WiFi bhi ye nahi kar sakta.

1 lakh me 50,000 bhool gaye to aisa to main har design tod dun, perfect design koi nahi.

*Technical me:* "login ke baad userId hamare paas" = userId pe kadi had, "login pe dheeli had" = login se pehle IP pe dheeli had, "insaan hazaar baar nahi, pattern notice" = script pattern pakadna, "IP ko WAF me daal do" = WAF.

**▸ Neeche gaye: bot cloud machine se aata**

**Arpan:** Bot cloud machine ki IP leke aata hai. AWS / Azure ki IP ka pattern ghar ya office ke WiFi se alag hota hai, aur unki list bhi public hai. Login / password page pe cloud ki IP WAF me band. Login pe IP ki kadi had kaam ki nahi: office me 100 log ek IP se, TCS jaise me lakhon.

*Technical me:* datacenter IP ranges WAF block list; IP had kamzor nishaan, asli deewar MFA / passkey.

**▸ Maan lo login ki had aur baaki ki had ek hi?**

**Arpan:** Har user ki had: login pe uski apni had ki kitni baar login kar sakta, aur baaki pe baaki doosri had. Had paar hui to 429, thodi der baad aana.

*Technical me:* per-endpoint limit (login ki alag kadi had, baaki API ki alag), had paar = 429 + Retry-After.

**▸ Maan lo had asli user pe hi bhaari padi**

**Arpan:** Main JP Morgan me kaam kar raha, wahan 5 baar galat password pe had; maine 5 baar galat daal diya to main ruk gaya, zaroori kaam tha, login nahi kar pa raha. Ek user bhi hamari wajah se pareshan hua.

Iska koi permanent solution nahi: IP pe lagao to wahan dikkat, na lagao to bahut dikkat.

Jahan tak mujhe lagta hai perfect solution passkeys aur Google / Microsoft Authenticator hai: code uske paas hai hi nahi, to bot chhathi baar koshish hi nahi kar sakta.

*Technical me:* "had asli user pe bhaari" = false positive (lockout), "passkeys / Authenticator" = MFA / passwordless (password guess ka raasta hi band), had + MFA saath.


████████████████████████████████████████████████

**9. Result ka din, subah 10 baje 1 crore bachche OTP maangte. Har bachcha apni had me, phir bhi OTP Service aur SMS company dono gire.**

**▸ Arpan ka jawab**

Mere paas 2-3 log hain jo 10,000 logon ka kaam kar rahe, koi na koi girega hi. To log badha do, server badha do. Aur SMS company ko utni bheed mat jaane do, wo apne hisaab se kaam kar rahi. Line lagwa, aaram-aaram se: "jaao beta, ek-ek karke; tu nikal, ab tu nikal." Hamare aur SMS company ke beech ek cheez fit kar denge jo spike rok le. SMS ab ek ja, ek ja, dheela-dheela, aaram se.

*Technical me:* "log badha do, server badha do" = apne server scale, "line lagwa, ek-ek karke" = queue (Kafka), "beech me cheez jo spike rok le" = SMS company ki raftaar se worker / consumer, global had.

**▸ Maan lo OTP line me atka, der se nikla, tab tak bekaar.**

**Arpan:** Line me har OTP pe uski umar likh do. Line se nikalte waqt dekho, umar khatam to phenk do, bhejo hi mat. Agar OTP ki umar khatam ho gayi to use bhej hi kyun rahe ho, rok do; wo 60 second baad dobara maang lega. Tumne kabhi dekha hai, OTP maangte hain to neeche second chalte hain, 60, 59, 58, ki 60 second me OTP aa jaayega; nahi aaya to "Resend OTP" ka button aata hai. Bahut se bank me aisa hi hota hai. Wahi cheez yahan jodni hai.

*Technical me:* umar = message TTL / expiry (line se nikalte waqt jaancho), purana OTP SMS company tak jaata hi nahi.

**▸ Arpan ka doosra jawab (log badhane ki jagah upar ek had: global cap, 503)**

**Arpan:** Sale me 1 crore log aa gaye, har koi apni had me tha, phir bhi server gira, matlab hamara server bhar gaya. To apne server ke liye ek global cap rakh denge; uske upar jitni request aayein unhe 503 de denge: hum bhare hue hain, thodi der baad aana. Aur wahan jo kam zaroori kaam hai wo hatega; jo zyada zaroori hai, login, paise wala, wo chalta rahega.

*Technical me:* "global cap, upar 503" = global / server-wide limit (503 Service Unavailable), "kam zaroori pehle hatao" = load shedding (priority: login / payment pehle, recommendation / analytics baad).

*Asli company:* Honeybadger ne maana ki per-customer rate limit batata hai customer kitna bhej sakta, server kitna jhel sakta nahi; isliye CPU 85% paar hote hi load shedding (65% pe sab wapas), aur pehle wo bahar jiska traffic pichhle minute se sabse zyada badha (2026). Padh: https://www.honeybadger.io/blog/load-shedding/


████████████████████████████████████████████████

**10. App 3 region me: Mumbai, US, Europe, har region ka apna Redis. Ravi VPN badal-badal ke teeno se OTP maangta, har Redis sochta "5 hi hue", 15 OTP le gaya.**

**▸ Arpan ka jawab**

VPN se aa raha ho to uska ek particular region decide kar lete hain. Suppose uska region Mumbai, India ke servers. 3 se maara ya 10 se, uska main region India hai to count India ke Redis pe hoga, US aur Europe pe nahi. Wahi se count karo, wahi se dekho, uske hisaab se aage badhenge.

*Technical me:* "ek particular region decide" = home region, "count India ke Redis pe" = ginti ghar region ke Redis me.

**▸ Maan lo OTP login se pehle, sirf phone number aata. Ravi VPN se US gateway pe. US ko kaise pata is number ka ghar Mumbai?**

**Arpan:** Phone number har desh ka alag hota hai, hamara +91 se shuru. VPN IP badal sakta hai, number nahi; VPN chala ke call karun to bhi +91 hi jaata. To +91 dekh ke ghar India, ginti India ke Redis me. Ravi sach me US shift hua aur wahan ka number liya, to uska ghar US hi hai.

*Technical me:* "+91 se pata" = phone number ka country code se home region (koi alag register nahi chahiye), "IP badle, number nahi" = VPN se bachav.


████████████████████████████████████████████████

**11. Ravi ka dabba Redis me, abhi khaali (saare token use kar chuka). Ye app sirf OTP login nahi, ek dukaan bhi hai: home page (feed, kadam 6 wala) aur product page. Kharcha bachane ko company ne usi Redis me home page / product page ka cache bhi daal diya. Diwali sale ki raat sab page khol rahe, cache badhta gaya, Redis ki memory bhar gayi. Jagah banane ko Redis purani keys phenkne laga (LRU), Ravi ka dabba bhi chala gaya. Bouncer ko dabba mila nahi, naya Ravi samajh ke bhara dabba (5 token) bana diya, script 5 OTP aur le gayi, kisi ko pata nahi chala.**

**▸ Arpan ka jawab**

Pehli baat to hum sochenge ki alag-alag Redis me rakho: home page / feed alag Redis me, Ravi ka alag Redis me, to kabhi dikkat nahi aayegi.

Agar ek me hi rakhna hai (kharcha bachana hai) to phir hum LRU nahi laga sakte, kyunki dono important hain, kuch evict nahi kar sakte. Ravi ke token aise evict karne ke nahi, wo to use honge.

LRU lagaya to usne Ravi ka token hata diya, wahi dikkat ho jaayegi. To LRU eviction policy hata do, Ravi ka mat hatao.

Product page Diwali ke baad ek-do din me thanda ho jaayega, tab use hata denge, baaki Redis apna chalta rahega, dikkat hi nahi.

*Technical me:* "feed alag Redis, Ravi ka alag" = sach (limiter ka dabba) aur cache alag Redis me, "LRU hata do, Ravi ka mat hatao" = maxmemory-policy noeviction (Redis kuch nahi phenkta), "Diwali ke baad thanda, tab hatao" = cache pe TTL.

**▸ Maan lo ek hi Redis, LRU hata diya (noeviction). Diwali ki raat page itne padhe gaye ki TTL khatam hone se pehle hi memory bhar gayi. Ravi ki agli request pe bouncer ko dabbe se token nikaal ke likhna hai.**

**Arpan:** Ab hamare paas raaste kam ho gaye, kyunki Redis ko bol diya kuch mat phenk; Redis itna bhar sakta hai ki kuch rakh hi na paaye. OTP wali cheez (Ravi ka dabba) nahi phenk sakte, warna dikkat.

To product page me kuch karna padega.

Hamari team pehle se soche ki Redis bhar sakta hai: jo product page logon ne dekh liya, uska TTL kam kar do, wo jaldi Redis se nikal jaayega; doosra dekh liya to uska bhi kam kar do, Redis balance rahega.

Jo nahi dekha uska TTL wahi, dheere-dheere wo bhi nikalta jaayega. Product page to DB se bhi la sakte hain, thodi loading zyada dikhegi, par Redis theek chalega. Redis gira to replica hai.

Phir bhi zyada dikkat hui to sabse baad me Redis tod do: product page ka Redis alag, Ravi (OTP) ka alag. Thodi peak DB aur Redis se sambhal lenge, Diwali thandi padi to phir Redis se sab hata denge, baaki chalta rahega.

*Technical me:* "dekh liya to TTL kam kar do" = cache pe chhota TTL (bheed me jaldi expire), "product page DB se, thodi loading" = cache miss pe DB, thoda dheema chalega (graceful degradation), "Ravi ka dabba nahi phenk sakte" = sach wali key kabhi evict nahi, "sabse baad me Redis tod do" = sach aur cache alag Redis.

*Asli company:* GitHub ka rate limiter pehle Memcached me tha jo app ke cache ke saath share tha; cache bhara to limiter ki key evict hui aur client ko waqt se pehle naya window mil gaya. Isliye limiter alag Redis pe gaya (key se shard, Lua se atomic) (2021). Padh: https://blog.github.com/engineering/infrastructure/how-we-scaled-github-api-sharded-replicated-rate-limiter-redis/


████████████████████████████████████████████████

**12. Gate ka bouncer ka niyam: ek banda 1 second me 5 request se zyada nahi. Isi dukaan me "order history PDF" ka button. Ek PDF banne me 10 second lagte, tab tak server ka ek thread pakda rehta. Ravi ka script har second theek 5 bhejta; bouncer ginta "5, had ke andar, jaane do". 10 second baad andar server pe 50 PDF ek saath chal rahi, saari Ravi ki; thread khatam, baaki logon ka login bhi atak gaya. Bouncer chup, kyunki wo sirf ginta hai kitni AAYI; andar kitni CHAL rahi, ye uska kaam hi nahi.**

**▸ Arpan ka jawab**

Main bank ka guard hoon. 5-5 karke andar bhejta rahun aur andar bheed lag gayi, to 5-5 bhejne ka fayda kya hua? Kuch nahi. Guard ko dekhna hai ki andar abhi kitne hain. Andar 10 ho gaye to sab ruko. 10 me se 2-3 kaam karke nikle, to agle 2-3 andar jaao; 3-4 nikle, to agle 3-4. Aaram se, dheere-dheere: jitne nikle, utne andar.

*Technical me:* "andar kitne, jitne nikle utne andar" = concurrent limiter (ek bande ki ek waqt pe kitni request chal rahi, uski had; request khatam hui tabhi jagah khaali). Gate ka bouncer ginta kitni AAYI (ghadi se); bank ka guard dekhta abhi andar kitni CHAL rahi (ek nikli tabhi agli andar). Dono saath khade hote. Had bhari to 429.

*Asli company:* Stripe me bhi dono saath hain: "second me kitni" aur "ek waqt pe kitni chal rahi" (concurrent limiter), kyunki bhaari endpoint pe user baar-baar retry karke aur dabata; upar se poore server ke load shedder (2017). Padh: https://stripe.com/blog/rate-limiters

&nbsp;

Poora design = [02_rate_limiter.md](02_rate_limiter.md)

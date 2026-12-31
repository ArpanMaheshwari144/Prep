# Distributed cache: Arpan aur Ravi ke profile page ki kahani

Arpan ki app me har bande ka profile page hai (naam, photo, bio). Ravi mashhoor hai, uska profile din me lakhon log
kholte hain. Data DB me hai, aur har baar server DB se padh ke laata hai. Kaam: profile turant khule, DB na baithe,
aur bheed ek jagah toot pade tab bhi chale.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +--------------------+     +--------------------+     +-----------------+     +------------------+
   | User               | --> | Server (kai)       | --> | Redis           | --> | DB + replicas    |
   | browser ka cache   |     | apna local cache   |     | bhara -> LRU    |     |                  |
   +--------------------+     +--------------------+     | purana -> TTL   |     +------------------+
                                                         +-----------------+

saath me:
  · Ravi --> server --> cache (Redis, RAM) --miss--> DB (asli sach)
  · tukdon me (hash), ring pe (consistent hashing), garam key ki copy
  · bhara to LRU
  · naam badla to parchi kaato + sync job
  · bheed pe ek chhotu (single flight)

 1   DB 50 ms, profile hazaaron baar               ->  DB se pehle ek dabba (cache, Redis; cache-aside)
 2   dabba bhar gaya                               ->  purana, kam use wala nikaalo (LRU)
 2b  LRU kyun, LFU kyun nahi                       ->  banana aasaan; der se nahi chhua = kaam ka nahi
 3   1 TB ek machine me nahi                       ->  tod do, hash se baanto (sharding)
 4   11vi machine judi, har key ki jagah badli     ->  paas ka petrol pump (consistent hashing, ring)
 4b  key 47: peeche 45 paas, aage 52               ->  highway pe U-turn nahi: hamesha aage wali machine (clockwise)
 4c  bhare dabbe alag kamre me kyun nahi           ->  ring me sab barabar bharte; locker wala tareeka = directory
 4d  ring ke saare dabbe phir bhar gaye            ->  aur dabbe jodo (scale out), dhoondhna ek hi hisaab
 5   naam badla, cache me purana "Ravi"            ->  pehle parchi kaato, phir DB; chhed = sync job + lamba TTL
 5b  TTL, delete, sync job: kaunsa                 ->  teen raaste (TTL / delete / sync job), jagah dekh ke chuno
 5c  pehle DB phir kaato, ulta kyun nahi           ->  chhed chhota; kaatna fail to retry; pakka = version / lock
 5d  1 TB me sync job kaunsi key dekhe             ->  sirf pichhle ghante me badli row, window chhoti-badi
 5e  naam badla, turant khola, purana dikha        ->  naam 30 sec, photo 10-30 min (per-key TTL)
 6   Priya viral, 10,000 miss, sab DB pe           ->  ek chhotu jaaye, baaki ruko (single flight); backup bheed se ek
 6b  aur raaste?                                   ->  do chhotu, hot key lambi umar, 3 copy alag expire (TTL jitter)
 6c  live score bar, har ball badle                ->  score badle to turant parchi pe (write-through)
 6d  chhotu dheeme DB pe 2 min atka                ->  DB ki padhne wali copy (read replica), dheemi chhodo doosri pe
 6e  saari copy bhi dheemi                         ->  purana dikhao (serve stale), local cache 30-45 sec TTL
 6f  chhotu parchi laaya, baaki bheed              ->  traffic dheere-dheere wapas (ramp-up), ek saath nahi
 6g  bot nakli id maange                           ->  range check pehle; nahi mila to "500 = null" (negative cache)
 6h  beech ki id delete ho gayi                    ->  normal hai, galti nahi; wahi null raasta
 7   lakhon log, sirf machine 4 pe                 ->  machine 4 ki copy 8, 9 pe (hot key replica)
 7b  bheed pehle se pata (sale, World Cup)         ->  pehle se cache garam (pre-warm), capacity badhao
 7c  key 3 machine pe, sirf 1 se kati              ->  har copy se kaato + sync job bhi saari copies pe
 7d  naam badla, copy tak der                      ->  thodi der main machine se padhwao (read-your-own-writes)
 7e  garam parchi ki umar 8 baje khatam            ->  umar badhao (refresh-ahead) + alag umar (TTL jitter) + ek chhotu
 7f  chhotu gira, parchi mit gayi, purana kahan    ->  doosri parchi se purana (soft / hard TTL); retry, phir backoff
 7g  50 server, 50 chhotu DB pe                    ->  sabke beech ek taala (distributed lock: Redis SET NX + umar)
```

Arpan (round): Browser ka local cache (Chrome), server ka local cache, phir Redis, phir DB. (browser cache + server local cache + Redis (distributed cache) + DB = cache ki parat, multi-level cache)

Arpan: Cache ka kaam bas itna: get kar sakein, put kar sakein, delete kar sakein. "Asli sach DB me" sabko pata hai, FR me daalne ka matlab nahi. "Cache sirf tez copy" hatao, tez to NFR me pehle se hai. DB pe bojh kam = cache ka matlab hi yahi.
Technical me: FR = cache ka API (get / put / delete), NFR = latency, staleness (TTL har data ka alag), eviction.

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

Cache pe chala ke:
```
FR   get / put / delete (key)
NFR  S  30 lakh log roz padh rahe, Doomsday poster pe bheed
     C  A > C: thoda purana chalega (naam badla to TTL tak purana dikhe)
     L  bahut tez
     jagah bhare to purana nikle (LRU)
     cache kho gaya to DB se wapas aa jaata = D ki zaroorat nahi
```

```
Numbers 1 crore user, 50 lakh DAU, unme 30 lakh sirf padh rahe -> roz itna padhna = cache chahiye
```

```
API     GET    key          -> value
        PUT    key, value   -> rakh diya
        DELETE key          -> hata diya
```

&nbsp;

---

## 1. DB ki saans phooli (DB se pehle ek dabba)

Ravi ka profile har second hazaaron log khol rahe, aur har baar server DB tak jaata, ek baar me 50 ms. Jabki uska data
din bhar me shayad ek baar badalta. Page dheema, DB ki saans phooli. To information thodi store kar lete hain. DB se
pehle ek dabba rakh lo, jisme aisi information rakho jo famous ho, ya jo padhi bahut ja rahi ho aur update bahut kam
ho rahi ho. Ab koi bhi maange to pehle dabbe me dekho, wahan mila to wahin se de do; nahi mila to DB se laao aur dabbe
me bhi rakh do. Baar-baar DB jaane ki zaroorat hi nahi, dikkat khatam.

**Asli naam:** dabba = cache (Redis, RAM me, ~1 ms), padhi bahut update kam = cache ke laayak data, dabbe me mila =
cache hit, nahi mila to DB se laake rakho = cache-aside. DB = source of truth.

**Ek aur misaal (Arpan, round):** Tony Stark ne Doomsday ka poster daala (face reveal) aur bheed pel rahi hai; use cache me rakh lo, taaki har baar DB query na ho: request aayi to cache se liya. 5 saal ke bachche ko aise samjhaunga: main har baar tere paas kuch poochhne aata hoon aur tu har baar peeche jaake pata karke aata hai, phir batata hai; aisa mat kar, main baar-baar wahi poochh raha hoon, to kahin likh le aur wahin se bata de. Jo info server / user baar-baar maang rahe hain (Virat ki post, Robert Downey Jr. ki post), wahi cache me rakho.

```mermaid
flowchart TB
    U["Hazaaron log: Ravi ka profile<br/>(DB 50 ms, saans phooli)"]:::bad
    S["Server"]:::card
    subgraph DP["DB SE PEHLE EK DABBA<br/>(cache, Redis)"]
        C[("Padhi bahut, update kam:<br/>yahin se de de (Redis)")]:::pill
    end
    D[("DB")]:::card
    U --> S
    S -- "pehle dabba<br/>(cache)" --> C
    S -. "baar-baar nahi" .-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Dabba bhar gaya, Priya ki jagah nahi (purana nikaalo)

Dabba RAM ka hai, 64 GB. Log profile kholte gaye, sab jama hote gaye, dabba bhar gaya. Aaj Priya ka video viral,
lakhon log uska profile khol rahe, par uske liye jagah nahi. Aur dabbe me 3 saal purane profile pade hain jinhe mahino
se kisi ne nahi khola. To RAM ko thoda khaali karo: jo purana hai, jo kam use ho raha hai, use nikaal do, use
lena-dena hi nahi. Jo ab use nahi ho raha aur RAM me pada hai, wo befaltu ki jagah ghere hai.

**Asli naam:** RAM khaali karo = eviction, jo purana aur kam use ho raha wo nikaalo = LRU (Least Recently Used).

**Aur neeche (LRU kyun, LFU kyun nahi):** LRU chunta hoon, LFU nahi, kyunki banana aasaan aur jo der se nahi chhua wo kaam ka nahi.
**Asli naam:** LRU = haal me kab chhua, LFU = kitni baar chhua.

```mermaid
flowchart TB
    P["Priya viral: jagah nahi"]:::bad
    C[("Dabba bhar gaya (RAM, 64 GB)")]:::card
    subgraph KH["RAM THODA KHAALI KARO"]
        O(["Jo purana, kam use: nikaal do<br/>(3 saal purane profile, LRU)"]):::pill
    end
    OK["Priya ki jagah ban gayi"]:::good
    P --> C
    C --> O
    O --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. 1 TB ek dabbe me nahi aata (tod do, hash batata kahan)

Ab 1 crore users, roz khulne wale profile hi 1 TB. Ek machine me 64 GB, LRU kitna bhi chalao, 1 TB ek dabbe me nahi
aata. Upar se ek machine ki request ki had hai, bheed usse kai guna. To tod do. 1 crore ko tod do, 20-20 lakh ya 30-30
lakh ek dabbe me rakh do. Wo bhi kam pade to un 20 lakh ko bhi tod do, todte raho. Kaunsa profile kis dabbe me, ye
key ka hash batata hai, same key hamesha same dabbe pe jaayegi.

**Asli naam:** tod do = sharding, hash se dabba = `hash(key) % N`, same key hamesha same machine. Ye hisaab app ke andar ki
cache client library karti, beech me koi alag dabba nahi.

```mermaid
flowchart TB
    X["1 crore users, 1 TB:<br/>ek dabba 64 GB<br/>(cache ki ek machine)"]:::bad
    H(["Hash: same key, same dabba<br/>(sharding)"]):::pill
    subgraph TD["TOD DO (kam pade to aur tod do)"]
        M1[("Dabba 1: 20 lakh<br/>(cache ki ek machine)")]:::card
        M2[("Dabba 2: 20 lakh<br/>(cache ki ek machine)")]:::card
        MN[("... aur dabbe<br/>(cache ki ek machine)")]:::card
    end
    X --> H
    H --> M1
    H --> M2
    H --> MN
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. 11vi machine judi, saare miss (ring, kho-kho, paas ka petrol pump)

10 machine, formula `hash(key) % 10`, Ravi machine 3 pe. 11vi machine judi, formula `% 11`, ab Ravi ke liye machine
7, jahan uska data hi nahi. Lagbhag har key ki jagah badli, saari request miss, sab DB pe, DB baith gaya. To ring
lagao. Ek gol ring me machines paas-paas baithi hain. Key ka hash do slots ke beech gira to
aage ke sabse paas wale slot pe chala jaata. Kho-kho dekha hai? Bada bhaagta hai to main sabse paas wale bande ko
dhakka deta hoon: chal tu pakad jaake. Ya do padaav hain, ek 50 km pe, agla 100 km pe; gaadi ki headlight kharab hui
to main sabse paas wale padaav pe chupchaap ruk jaunga, 100 km pe nahi jaunga. Jaise highway pe petrol 50 km ka bacha
to paas ka pump dhoondhta hoon, door wala nahi; key bhi ring pe jahan giri, uske paas wale dabbe me jaati. Nayi
machine aayi to sirf uske paas wali thodi key hilti hain, baaki apni jagah. (Yahi soch leaderboard kadam 6 me: score
ke aas-paas wale hi maango.)

**Maan lo key 47 pe giri, peeche machine 45 pe (2 door), aage machine 52 pe (5 door):** ise highway maan lo. Petrol
pump peeche paas me hai, par highway pe U-turn nahi lete, ek hi disha me badhna hai. Peeche wala pump nikal gaya, chahe
paas ho, gaadi aage wale pump pe hi jaayegi. Kho-kho me bhi same: usi pe dhyaan jo us disha me baitha. Key bhi
52 pe jaati.

**Asli naam:** ring = consistent hashing, "aage ke sabse paas wale slot pe" = key ghadi ki disha me agli machine pe
(hamesha aage wali, peeche wali nahi, chahe peeche wali zyada paas ho; ek hi disha tay hai, isliye dhoondhne pe har baar
wahi machine milti). Kho-kho / headlight / paas ka petrol pump = machine giri to uski keys aage wali agli machine
sambhalti, door wali nahi. Machine judi to sirf uske paas ki key hilti, ~1/N key (`%` me lagbhag
saari). Har machine ring pe kai jagah (maan lo 100-200) = virtual nodes, taaki hissa barabar aaye.

**Ek aur jawab (Arpan, round):** Consistent hashing (ring, key paas wale dabbe pe, saare dabbe disturb nahi).

**Maan lo saare dabbe bhar gaye, to unhe ring se hata ke alag kamre me kyun nahi rakhte:** pehle lagta hai bank locker
jaisa: dabbe bhar gaye to unme ab kuch aana hi nahi, unhe alag kamre me daal do, khaali dabbe doosre kamre me, beech
me ek aadmi jo bataye "teri key is kamre me". Par ring me aise nahi chalta. Dabbe ek-ek karke nahi bharte: hash har
key ko ring pe kahin bhi giraata hai, to saare dabbe ek saath, barabar bharte hain. Koi dabba "khatam" nahi hota, nayi
key purane me bhi aati rehti hai, aur dhoondhne ke liye bhi wahi ring chahiye. Sab bharne lage to naya dabba lagao, wo
paas wale ka kuch hissa le leta hai, dono me jagah. (Do kamre wala tareeka bhi kahin chalta hai, par beech wale aadmi
ko crore key ka hisaab yaad rakhna padta, aur har request ek kadam extra.)
**Asli naam:** bank locker, ek-ek karke bharna + beech ka aadmi = lookup / directory se baantna; saare dabbe
ek saath bharte = hash se barabar baant.

**Maan lo ring ke saare dabbe phir bhar gaye:** ring me aur dabbe jodte jao. Ring bada hona dikkat nahi: ring koi
kamra nahi, ek niyam hai; dabbe 10 ho ya lakh, key dhoondhna ek hi hisaab, ring pe ghoomna nahi padta. Har naya dabba
bas paas wale ka thoda hissa leta hai. Consistent hashing ye khud sambhal leta hai, interview me naam kaafi.
**Asli naam:** dabbe jodte jao = scale out (nayi node ring me), ek hi hisaab = ring pe lookup.

![Gol ring: key jahan giri, ghadi ki disha me aage ka sabse paas wala dabba](../00_IMG/10_cache_ring_kadam4.svg)

## 5. Ravi ne naam badla, sabko purana dikh raha (parchi kaato, phir DB, peeche ek banda)

Ravi ne apna naam badal diya. DB me naya naam likh gaya, par cache me abhi bhi purana "Ravi", aur sab cache se padh
rahe. Mere paas ek diary (DB) aur ek cache ki parchi. Ravi aaya: mera naam "Ravi Kumar" kar do. Sabse pehle apni parchi
se "Ravi" kaat dunga, phir DB me "Ravi Kumar" likhunga. Ab koi get karne aaya, parchi pe Ravi hai nahi, to DB se
uthaya "Ravi Kumar" aur parchi pe likh diya. Kaam khatam.

**Asli naam:** parchi se kaato = cache key DELETE (update nahi, taaki do likhai ulte order me pahunchein to bhi galat
naam na baithe), phir DB me likho (DB = source of truth), agla GET miss -> DB se
naya = cache-aside.

**Maan lo parchi kaatne aur DB likhne ke beech koi request aa gayi:** parchi khaali thi, request DB pe gayi, abhi wala
purana "Ravi" laake parchi pe likh diya, phir DB me "Ravi Kumar" aaya. Iske liye ek banda hai jo har baar check kar
raha: yahan Ravi, wahan Ravi Kumar, to parchi pe Ravi Kumar kar do, kyunki DB hamara source of truth hai. Ho sakta hai
kuch second Ravi dikhe, par ye koi paisa thodi hai jo ekdum consistency chahiye. Chahiye hoti to lock laga lete.
**Asli naam:** banda har baar check kare, farak mila to theek = background sync (reconciliation) job, kuch second
Ravi dikhe, paisa nahi = eventual consistency chalegi.

**Maan lo poochhe "pehle DB phir parchi kaato, ulta kyun nahi?":** wo bhi chalta, chhed thoda chhota, par chhed wahan
bhi hai (dheemi read purana laake likh sakti hai). Isliye peeche wala banda dono order me chahiye; kaatna fail to dobara kaato.
**Asli naam:** write-then-invalidate, invalidation retry, pakka chahiye to version check / lock.

*Asli company:* Groww me parchi DB commit se PEHLE kat rahi thi; beech ki request ne purana padh ke wahi phir rakh diya. Fix: commit ke BAAD kaato (AFTER_COMMIT). Padh: https://tech.groww.in/holding-revamp-went-live-then-reality-check-hit-hard-5574010bade0

*Asli company:* RevenueCat: DB likhne se pehle parchi ki umar chhoti (~30 sec), phir DB, phir nayi parchi. Beech me gira to bhi purani 30 sec me khud khatam (2023). Padh: https://www.revenuecat.com/blog/engineering/data-caching-revenuecat.md

**Maan lo cache me 1 TB, sync job ko kaise pata kaunsi key dekhni hai:** wahi jo update hui. Job ko time do: pichhle ek
ghante me DB me jo row badli, sirf unki parchi milao. Ek saath 1 TB nahi badalta. Dikkat lage to 2-3 ghante ya ek din ka kar do.
**Asli naam:** sirf pichhle ghante me badli row ki key ka cache theek, chhoti time window.

**Maan lo TTL laga ke chhod dein:** TTL alag cheez hai. Sync job tab lagaunga jab data baar-baar update hota ho (din me
100-200 baar). TTL tab jab data thodi der ke liye hi rakhna ho, jaise koi form bhar raha: chhota TTL
laga do, form khaali chhod diya to apne aap gaayab. Har baar TTL se kaam nahi chala sakte, TTL kabhi-kabhi dhokha de
deta hai.
**Asli naam:** thodi der wala data, chhota TTL = TTL; baar-baar badalne wale data ke liye sync job. Sync job ke saath bhi ek lamba TTL rakho, taaki job chooke to purana data hamesha ke liye na atke (safety net).

**Teeno ek thaili ke:** TTL (time pe khud mite), delete (hum kaatein), sync job (peeche se update); ek answer nahi.
**Asli naam:** TTL / invalidate / reconciliation job.

**Ek aur jawab (Arpan, round):** LRU se alag hai TTL: Ravi ne DB me naam badla, par cache me abhi bhi purana naam pada hai; thodi der purana dikhega (isliye NFR me "thoda purana chalega"), phir TTL se apne aap hat jaayega, mujhe kuch nahi karna; agli request DB se naya naam laake cache me rakhegi, phir saari request cache pe jaayengi.
**Asli naam:** purana khud hate = TTL.

**Ek aur jawab (Arpan, round): maan lo Ravi ne naam badla, turant apna profile khola, purana naam dikha**
TTL sab ka ek nahi hota. Mujhe pata hai kaunsi value kitni der rakhni hai: naam badal sakta hai to 30 second, kisi aur ka 1 minute, 5 minute, 10 minute; Virat ki World Cup wali photo jaisi cheez ka 10-30 minute. Ravi ka 30 second rakha; naam badla to 15-20 second purana dikhega, aur wo NFR me pehle hi tay hai ("thoda purana chalega"). Hum kuch na karein to bhi TTL use udaa dega, aur agli GET DB se naya naam laake cache me rakhegi.
**Asli naam:** data ke hisaab se TTL (per-key TTL).

*Asli company:* Uber ne Docstore (MySQL) ke aage Redis (cache-aside) me purani value rokne ke liye TTL (5 min) ke bharose nahi chhoda: MySQL binlog (CDC) padh ke sirf badli rows ka cache seconds me hata / bhar diya, aur row ka timestamp version banaya taaki purani row nayi ko overwrite na kare; cache aur DB dono se padh ke milaaya to 99.99% sahi (2024). Padh: https://www.uber.com/blog/how-uber-serves-over-40-million-reads-per-second-using-an-integrated-cache/

```mermaid
flowchart TB
    R["Ravi: naam Ravi Kumar kar do"]:::card
    subgraph KR["ORDER"]
        C[("1. Parchi se Ravi kaat do<br/>(cache DELETE)")]:::pill
        D[("2. Diary (DB) me Ravi Kumar")]:::pill
    end
    G["Koi get kare: parchi khaali,<br/>DB se Ravi Kumar, parchi pe<br/>(cache)"]:::good
    J(["Ek banda har baar check:<br/>yahan Ravi, wahan Ravi Kumar?<br/>DB sach (sync job)"]):::card
    F[("Parchi pe DB wala naam:<br/>Ravi Kumar<br/>(cache)")]:::good
    R --> C
    C --> D
    D --> G
    J -. "farak mila to theek" .-> F
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. Priya viral, 10,000 log ek saath DB pe (ek chhotu bhejo)

Kuch hafte baad Priya ka craze utar gaya, log uska profile kam kholne lage, aur kadam 2 wale LRU ne uski parchi
dabbe se nikaal di. Aaj raat 9 baje uska naya video phir viral, ek second me 10,000 log, sabko miss,
sab ek saath DB pe, Priya ki ek hi query 10,000 baar. 10,000 log ek saath DB jaayenge to DB ko maar denge, pehle unhe
roko. Main chupchaap ek chhotu bhejunga: chhotu bhai, jaldi se DB me jaa, Priya ki parchi hot hai, le aa. Parchi pe
likh lunga aur sabko yahin se bhaga dunga, mote register ki taraf koi nahi jaayega.

**Asli naam:** 10,000 ek saath DB pe = cache stampede, ek chhotu bhejo baaki yahin ruko = single flight (lock: pehli
request lock leti, DB jaati, cache bharti; baaki thoda ruk ke cache dekhte).

**Maan lo chhotu raaste me gir gaya ya dheema pad gaya:** kuch second dekh lo. Nahi aaya to bheed me se ek aadmi
pakdunga: ae bhai tu idhar aa, mote register pe jaa, jo data tu maang raha wo utha la aur mujhe bhi de dena. Wo laya,
cache me daal diya, sabko bhej diya. Ye mera backup plan.
**Asli naam:** kuch second dekho, phir bheed me se ek = lock ki umar (timeout, jaise 2 sec), agli request lock le leti.

**Maan lo aur raaste pooche:** ek ki jagah do chhotu bhejo, ek gira to doosra le aayega. Hot key ko zyada der tak rakho.
Ya key ki 3 copy rakho aur sabka expire ka time alag, to sab ek saath kabhi expire nahi honge. Ek sahi jawab nahi,
company kya chahti hai us pe.
**Asli naam:** do chhotu = redundant fetch, hot key lambi umar = longer TTL, alag-alag expire = TTL jitter (staggered
expiry).

**Maan lo India-Pakistan ka match, profile page ke upar live score bar, hazaron log refresh kar rahe:** score
parchi (Redis) me rakhna majboori hai, warna har refresh DB pe. Lambi umar galat nahi, par score har ball badalta: umar
1 minute aur chhakka laga to 1 minute purana score. Isliye score badla to chhotu turant parchi pe naya likh de.
**Asli naam:** score badalte hi parchi pe naya = write-through (update on write) · lambi umar = sirf kam badalne wali key
(profile) ke liye.

**Maan lo wo chhotu DB pe atak gaya, DB zinda par bojh se dheema, 2 minute ho gaye:** dikkat chhotu ki nahi, DB ki hai.
Aur chhotu bhejne ka fayda nahi. Padhne ke liye DB ki 2-3 copy rakho; chhotu ek copy dheemi dekhe to doosri pe jaaye,
jawab cache me rakhe, aur 9,999 cache se le jaayein.

**Asli naam:** DB ki copy = read replica, dheemi chhod ke doosri pe = timeout + retry on another replica.

**Maan lo saari copy dheemi:** thodi der purani jaankari dikha do; baaki logon ko pata hi nahi Priya ne kya badla, Priya ko
UI pe "peeche update ho rahi hai". Purani jaankari local cache me 30-45 sec ki umar ke saath, taaki Redis pe bhi bheed
na aaye. DB theek hote hi chhotu naya laaye, umar khatam, sab naya le jaayein. (Parchi mit gayi to purani kahan se:
kadam 7, doosri parchi / app cache.)
**Asli naam:** serve stale (stale-while-revalidate), local cache short TTL, background refresh.

**Maan lo chhotu parchi bhar laaya, ab baaki bheed ka kya:** ek request laaye, cache bhare, phir normal traffic thoda slow wapas, warna phir gire.
**Asli naam:** ramp-up after refill.

*Asli company:* Slack me 25% cache machine khaali laut aayi. Har miss ki query DB ke har shard pe jaati thi, DB dab gaya, timeout se cache bhar hi nahi paaya. Fix: query aisi table pe jahan ek hi shard se jawab mile (2022). Padh: https://slack.engineering/slacks-incident-on-2-22-22/

**Maan lo ek bot har second 10,000 aise user id maang raha jo hain hi nahi (50 crore, 70 crore, 99 crore...). Cache me kuch nahi, DB me bhi kuch nahi, cache me rakhne ko kuch nahi, to har baar seedha DB.**

Main khud ko scene me rakh ke dekhta hoon. Mere paas 1 se 10 tak gintee hai. Ek ladka aaya: "11 hai?" Main andar jaake dekhta hoon, nahi hai. Phir aaya: "33 hai?" Phir andar gaya, nahi hai. 2-3 baar aisa hua, har baar andar jaana pada, main pareshaan ho gaya. Aise to wo number badhata jaayega aur main har baar andar bhaagta rahunga.

To main parchi pe likh lunga "mere paas 1 se 10 tak hai", isse bada koi maange to wahin mana: "11 nahi hai, nikal", andar jaane ki zaroorat hi nahi. Fayda: sabka naam yaad rakhne ki zaroorat nahi, bas ek range. DB SQL hai, id 1, 2, 3 order se banti, to DB me 1 se 10 crore user hain to beech wale zyadatar milenge; koi na mile (user ne account delete kiya, ya number chhoot gaya) to neeche wala null raasta. 50 crore maanga to parchi dekh ke wahin mana, DB tak gaya hi nahi.

Range ke andar wala, jaise 500, nahi mila to null de do; null ka kya karna wo uska engineer if-else lagaye. Aur koi 500 baar-baar maange (range ke andar, par hai nahi), to main parchi pe likh lunga "500 = null"; ab koi bhi 500 maange, DB jaaunga hi nahi.
**Asli naam:** "nakli id, har baar andar (DB) bhaagna" = cache penetration. "parchi pe range, bahar wala wahin wapas" = request aate hi id range check (input validation), cache aur DB se pehle; galat id na cache tak pahunchti na DB tak. (Yahan parchi = range ki parchi, cache wali key nahi.) Range ke andar par nahi mila = null ko bhi cache me rakho (negative caching, thodi der ki umar), taaki baar-baar wahi nakli id DB tak na pahunche.

**Aur neeche (beech ki id delete ho gayi to):** Beech ki row delete ho gayi (user ne account hataya, ya save fail hua to number chhoot gaya) to ye normal hai, galti nahi; wahi null wala raasta, parchi pe "500 = null".
**Asli naam:** beech ka delete = normal gap (wahi null wala raasta).

*Asli company:* Facebook ne memcache me ek key pe bheed (thundering herd) rokne ke liye miss pe sirf ek client ko token (lease) diya, wahi DB se laake cache bharta, baaki thoda ruk ke cache dobara padhte; ek key pe token 10 sec me ek hi baar, aur isi token se purani value ka galat set bhi rukta (2013). Padh: https://www.usenix.org/system/files/conference/nsdi13/nsdi13-final170_update.pdf

```mermaid
flowchart TB
    U["Priya viral: 10,000 log,<br/>sab miss"]:::bad
    subgraph CH["CHUPCHAAP EK CHHOTU<br/>(single flight)"]
        L(["Chhotu jaldi DB jaa,<br/>Priya ki parchi le aa<br/>(single flight)"]):::pill
    end
    B["Chhotu gira? kuch second dekho,<br/>bheed me se ek aadmi bhejo<br/>(lock ki umar)"]:::card
    D[("Mota register (DB)")]:::card
    C[("Parchi pe likh, sabko<br/>yahin se bhaga do<br/>(cache)")]:::good
    U --> L
    L --> D
    D --> C
    B -.-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Lakhon log, akeli machine 4 pe (ek aur gaadi)

Priya ki parchi cache me aa gayi, par ek second me lakhon log. Ring pe uski key sirf machine 4 pe. Baaki 9 aaram se,
akeli machine 4 pe poori bheed, dheemi hote-hote girne lagi. To baaki machine pe baant do. Machine 4 ka replica bana
do, teen jagah ho gayi, to bheed bant gayi. Ya ring me aur jagah bitha do: machine 8 tu bhi dekh le, machine 9 tu bhi
dekh le. Jaise bheed zyada ho gayi to ek aur gaadi extra kar lo; ek gaadi me sab nahi aa sakte, to ek-do chhoti gaadi
kar lo.

**Asli naam:** machine 4 pe poori bheed = hot key, machine 4 ka replica / 8 aur 9 tu bhi dekh = hot key ki copies kai
machine pe, ek aur gaadi = padhne ki bheed copies me bat-ti (padhne wale koi bhi copy chunte). Machine badhane se akela kaam
nahi chalta, kyunki ek key ek hi machine pe jaati.

**Maan lo Priya ki key machine 4, 8, 9 teeno pe hai (copies), usne naam badla, aur sirf machine 4 ki parchi kati:** Refresh pe kabhi naya naam aayega, kabhi purana, kyunki 8 aur 9 pe abhi purani parchi padi hai. Kadam 5 wala niyam "pehle parchi kaato" sirf ek machine pe nahi, jitni copies hain sab pe lagao. Aur kadam 5 wala peeche ka banda (sync job) bhi sirf ek jagah nahi, saari copies jaanche.
**Asli naam:** copies pe bhi delete = hot key ki har replica invalidate, sync job copies bhi = reconciliation sab replicas pe.

**Maan lo Priya ab roz ki mashhoor, parchi 4, 8, 9 pe garam, aaj 8 baje umar khatam, chhotu ko 2 second:** aisi garam
parchi ko ek saath khatam hone hi mat do. Us pe nazar rakho aur umar badhate raho (+60, +60). 10 lakh log aa rahe to ek counter pe nahi,
10 pe baant do (10 copy), sabki umar alag, to sab ek saath nahi mitengi. Machine 8 ki mit gayi to wahan sab ruko, ek chhotu mote register se laaye (kadam 6).
**Asli naam:** umar badhate raho = hot key TTL extend (refresh-ahead), copy umar alag = TTL jitter, ek chhotu = single flight.

**Maan lo chhotu gira, aur parchi to umar khatam hote hi mit gayi, purani information kahan se:** ek parchi nahi.
Chupchaap ek aur parchi apne paas rakho jisme wahi information; asli mite to "abhi ye le lo, thodi der purana dekh lo",
chhotu nayi laaye to purani phaad do. App / browser ke cache se bhi purana de sakte, par un pe chhoti umar, taaki log
jaldi Redis pe aayein. Ek chhotu gira to doosra; backoff tab jab 10 chhotu bhi na aayein, tab DB gira hai.
**Asli naam:** doosri parchi = stale copy (soft / hard TTL, stale-while-revalidate), app / browser chhoti umar = local
cache short TTL, 10 na aayein tab = DB down pe retry with backoff (chhotu gira to thoda ruk ke
doosra, phir thoda zyada ruk ke teesra, 1, 2, 4 sec; bombard nahi). Jitter = kadam 7 wali "umar alag" (chain me 7e) (+1, +2), yahan nahi.

**Maan lo 50 server, har server ka apna chhotu, mote register pe 50 chhotu:** saamne ek banda khada hai jo sabko
rokta: sab apne server pe chup, sirf ek chhotu jaaye, ek hi information to laani hai, wo sabko de dega.
**Asli naam:** distributed lock (sab server ke beech saajha lock: Redis me ek key, SET NX + umar). Kadam 6 ka lock sirf
ek server ke andar ho to 50 server ke 50 chhotu jaate.

**Maan lo pehle se pata hai (Diwali sale, iPhone launch, World Cup):** dev pehle se cache taiyaar rakhte, isliye kam toot-ta.
**Asli naam:** cache pre-warm.

**Isi pe ek aur raasta (thodi der main se padhwao):** Priya ne naam badla to copy tak pahunchne me time lagta, thodi der Priya ko main machine se padhwa do.
**Asli naam:** read-your-own-writes (thodi der primary se).

```mermaid
flowchart TB
    U["Lakhon log: Priya ki key<br/>sirf machine 4 pe"]:::bad
    subgraph GD["EK AUR GAADI"]
        M4[("Machine 4")]:::card
        M8[("Machine 8: tu bhi dekh le<br/>(replica)")]:::pill
        M9[("Machine 9: tu bhi dekh le<br/>(replica)")]:::pill
    end
    U --> M4
    U --> M8
    U --> M9
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style GD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["Ravi"]):::pill --> S["Server"]:::card
    S --> C[("Cache (Redis, RAM)<br/>tukdon me, ring pe")]:::pill
    S -. "miss: DB se lao" .-> DB[("DB (asli sach)")]:::card
    C --> H["Garam key ki copy ·<br/>bhara to LRU · TTL + jitter"]:::card
    DB -- "naam badla: parchi kaato + sync job" --> C
    S --> L["Bheed pe ek chhotu<br/>(single flight / lock)"]:::card
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [CACHE_HAND_NOTES.md](CACHE_HAND_NOTES.md)

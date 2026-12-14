# YouTube: Goa trip ka vlog, upload se viral tak

Arpan YouTuber hai. Goa trip ka vlog banaya: 1 ghante ki 4K video, badi file. Usi waqt duniya bhar ke lakhon
creator apni video daal rahe hain, aur crore log dekh rahe hain. Kaam: upload kabhi app ko na roke, video jaldi live ho,
viral hone pe ginti DB ko na giraye, fake view gine na jaayen, aur storage ka bill aasmaan pe na jaaye.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

Dekhne wala raasta (manifest, net ke hisaab se quality, paas ka CDN) = [Netflix](../18_netflix/18_netflix.md) kadam 1-4 (CDN) + P3 (manifest, quality),
wahi yahan bhi. Upload ke tukde aur resume = [File upload](../07_file_upload_validate_system/07_file_upload.md).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +----------------------------+     +----------------------------------+     +----------------------------+
   |  User 1: upload bhi,       | --> |  YouTube ke servers (bahut,      | <-- |  User 2: sirf dekhta       |
   |  dekhta bhi                |     |  auto scale) + local cache,      |     |  (jaise main)              |
   +----------------------------+     |  app ka cache                    |     +----------------------------+
                 | upload             |  video inse hoke NAHI jaati      |               ^  chhote tukde: pehle 4 min,
                 v (seedha)           +----------------------------------+               |  phir 5, phir aage
   +----------------------------+     +-------------------------------+     +-----------------------------+
   |  Storage box               | --> |  Bahut saare chhotu: tod do   | --> |  CDN (Google ke apne:       |
   |  (S3 / Google Cloud        |     |  144, 240, 360p -> 480p ->    |     |  Mumbai, Dubai, Europe)     |
   |   Storage jaisa)           |     |  1080p -> 4K                  |     +-----------------------------+
   +----------------------------+     +-------------------------------+

   24 ghante ki video ek saath nahi banao: use tod do, bahut saare chhotu, har tukda jaldi bane;
   pehle 144, 240, 360p (sabse chhoti, kam samay lagta), phir 480p, 1080p, phir 4K.
   DB: view / like ki likhai = Cassandra jaisa · user + video jaankari = Postgres jaisa (SQL)

saath me:
  · creator --presigned URL--> storage box (file seedha locker me, server se nahi) --> 20-25 worker tukde baant ke har quality (chhoti quality pehle = jaldi live)
  · dekhne wala --> manifest + CDN (Netflix jaisa)
  · garam video garam jagah, purani sasti jagah, trend pe wapas CDN
  · view +1 --> Kafka parchi, chhotu batch me jode
  · bot ke view gate pe hi rok
  · nayi video --> Twitter wala fan-out, subscribers ko khabar
  · reels: agle kuch shuru ke tukde pehle se

 1   10 hazaar creator, video server me phansi   ->  parchi do, file seedha bade locker me (presigned URL, S3 / GCS)
 2   ek machine har quality, 3 ghante            ->  khabar pe 20-25 log tukde baantein, chhoti pehle (parallel encoding)
 3   1 lakh view, ek row ke lock pe line         ->  +1 parchi pe, chhotu batch me jode (Kafka); likhai = Cassandra
 3b  Kafka ki jagah kuch aur                     ->  Redis counter (INCR) me jama, gaddi bani to batch DB me
 3c  user ko view turant badhta dikhe            ->  screen pe animation, asli ginti batch se
 4   bot / phone se 10 lakh "view"               ->  gate pe rok (rate limit), phir WAF / ban; worker pattern pakde
 5   10 saal purani video bhi mehngi jagah       ->  garam garam jagah, thandi sasti (hot / cold, lifecycle)
 6   2010 ka gaana aaj trend pe                  ->  thodi der garam + CDN, Mumbai copy; ginti giri to wapas
 7   MrBeast ki video, crore subscriber          ->  push fan-out, queue + workers (notification); feed alag hybrid
 8   reels me har swipe pe spinner               ->  agli kuch reel pehle se phone pe, CDN paas (pre-fetch)
 8b  mobile data, reels skip                     ->  net ke hisaab se quality (ABR); 1 sec wali reel kam dikhao
 8c  har reel poori pehle se, 29 sec bekaar      ->  sirf shuru ke tukde (2, phir 4, 8 sec); pattern se kitna laana
 8d  pattern kaise banta                         ->  pehle region trending, phir user signal (cold start)
 8e  1-2 reel achhi nahi lagi                    ->  ek-do skip pe nahi hatao, 7 din koi nahi dekhe tab
 9   viral vlog private kiya, CDN se phir bhi chali ->  chhotu ko bolo CDN se hatao (invalidate) + CDN pe TTL, wapas aake setting dekhe
10   Goa se LIVE, tukde pehle se bane hi nahi     ->  chhote tukde aate hi process, seedha CDN ko (paper ek-ek karke); 4K se neeche ki quality bhi saath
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

YouTube pe chala ke:
```
FR   badi video upload (100-200 GB) · har quality me bane (144p se 4K) · dekho, roko, kisi device pe wahi se
     · view count · subscribe kiya to nayi video ki khabar · shorts swipe
NFR  S  roz ~5 crore user · viral video pe ginti DB na giraye
     C  view count thoda der se chalega · nakli / bot ke view ginti me na aayein
     A  upload app ko kabhi na roke (badi file app server se na guzre) · purani video achanak trend pe aaye to bhi chale
     L  video jaldi live (pehle chhoti quality) · swipe pe spinner nahi
     kharcha: purani video sasti jagah · skip hui reel pe data / battery bekaar na jaaye
```

Pehle sawaal: poora YouTube (sign-up se logout) nahi, scope = upload, jaldi live, dekhna, view count, khabar, shorts · download scope me? (nahi) · search / recommendation chahiye? (maange to Elasticsearch; recommendation ki algorithm / ML design ka hissa nahi, kadam 8)

```
Numbers global, 1-10 crore user, roz ~5 crore aate.
        · lakhon video roz, ek video 100-200 GB tak -> app server se nahi guzar sakti
        · viral video pe ek minute me lakhon view -> ek row pe +1 nahi chalega
        · saalon ki videos x kai quality -> sab tez storage me nahi rakh sakte

DB      likhai bahut (view, like ek saath) to Cassandra jaisa (ya Google ka apna); user aur video ki jaankari
        (metadata) Postgres jaisa SQL; aur storage box.
```

Trade-off: view count thodi der se badhta (DB bachane ke liye) · thandi jagah sasti par laane me der
(isliye trend pe wapas garam) · pehle chhoti quality (4K wale ko thoda intezaar) · reels pehle se zyada laaye to data / battery, kam laaye to spinner.

**Arpan (FR / NFR pe):** nakli view FR nahi, NFR hai. "Bina buffering" jhootha vaada, Netflix jaisa: net ke hisaab se buffering hogi.

**Isi pe ek aur raasta (round me: storage, CDN):**
```
Apna storage box (S3 / Google Cloud Storage jaisa).
Zyada hissa Netflix jaisa, bas video upload ka system alag.
Quality net ke hisaab se ("kabhi na ruke" wala vaada nahi).
Google ke apne CDN hain (Mumbai, Dubai, Europe); unpe poori video nahi, chhote tukde jaate hain
(YouTube ki safed patti = itna aa chuka).
```

**API (round me):** POST upload · GET saari video (home page) · GET ek video · POST view · GET recommendation · POST
subscribe · nayi video ki khabar YouTube khud push karta (fan-out).
```
API     POST /videos              -> upload (upload ki parchi = presigned URL)
        GET  /feed                -> home page, saari video ek saath
        GET  /videos/{id}         -> ek video
        POST /videos/{id}/view    -> view gino
        GET  /recommendations     -> suggestion
        POST /subscriptions       -> subscribe
        nayi video ki khabar = API nahi, server ka push (Android: Firebase FCM, iPhone: Apple APNs)
```

---

## 1. Video app server se hokar ja rahi, sabka app atka (seedha storage me)

Maine upload dabaya, aur video hamare app server se hokar storage ja rahi hai. Usi waqt 10 hazaar creator aur apni badi
videos daal rahe hain. App server ki saari bandwidth aur memory in videos me phans gayi, aur jo log sirf search ya
comment kar rahe the, unka app bhi atak gaya. Ye isliye hua kyunki badi file hamare apne darwaze se guzar rahi thi. To
badi file apne paas mat rakho. Jaise bank me koi bahut moti file le aaya ki locker me rakh lo: hum badi file locker me
kyun rakhenge? Watchman ko bulao, iska bas ek chhota sa hissa (parchi) apne paas rakho, aur file seedha bade storage me
bhijwa do.

**Asli naam:** file seedha bade storage me = pre-signed URL (server sirf ek parchi deta hai, phone seedha object
storage, S3 / GCS, me tukdon me upload karta hai; net toota to wahi se resume), chhota hissa apne paas = DB me sirf
video ki parchi (metadata: title, owner, status), app server pe video kabhi nahi.

**Isi pe ek aur misaal (round me: chhote bank ki parchi):** mere chhote bank ka locker sab ke saaman se ek din me bhar
jaayega; file main nahi leta, parchi deta hoon, parchi le ke bade bank jao, wo apne bade locker me rakh lenge. 100-200 GB
ki video aur lakhon creator, app server baith jaayega; seedha bade godown me.

```mermaid
flowchart TB
    subgraph C["CREATOR: Arpan ka phone"]
        F["Goa vlog, 40 GB"]:::card
    end
    subgraph A["APP SERVER"]
        P(["sirf parchi deta<br/>(pre-signed URL)"]):::pill
        M[("parchi ka register<br/>(metadata DB)")]:::card
    end
    subgraph S["OBJECT STORAGE (S3 / GCS)"]
        T["tukda 1 · tukda 2 · tukda 3 ...<br/>(net toota to wahi se resume)"]:::good
    end
    P -- "1. le, ye parchi<br/>(pre-signed URL)" --> F
    F == "2. seedha upload, tukdon me" ==> T
    T -- "3. aa gaya (event)" --> M
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style C fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style A fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style S fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Ek machine, 3 ghante, subscribers poochh rahe "video kab?" (tod ke kai log, chhoti quality pehle)

Video storage me aa gayi. Ab use 360p, 720p, 1080p aur 4K me banana hai, taaki har phone aur net pe chale. Ek machine
poori video ek-ek quality me bana rahi hai, 3 ghante lag rahe hain. Ye isliye hua kyunki saara kaam ek ke sar pe hai. To
badi file hai to 20-25 log lagao: file tod do, chhote-chhote hisse, sab apna hissa fatafat banayein, jab sab ho jaaye to
ek jagah jod do. Upload hote hi storage khud khabar bhej de ki ho gaya. Aur pehle sabse chhoti, theek-thaak quality
banao. Jaise dulha-dulhan ko apni shaadi ki video jaldi dekhni hai: pehle chhoti quality de do, ek baar dekh ke
santusht ho jaayenge, aur peeche hamare log 720p aur 4K banate rahenge.

**Asli naam:** upload hua, khabar bhejo = storage event -> queue, file tod do, 20-25 log = video ko segment (jaise 10
second) me kaat ke parallel encoding (har tukda, har quality), phir jod do = merge + manifest, pehle chhoti quality =
360p pehle publish (video jaldi live), 4K baad me.

```mermaid
flowchart TB
    subgraph U["UPLOAD HO GAYA"]
        E(["storage event"]):::pill
        Q[("kaam ki line<br/>(queue)")]:::card
    end
    subgraph W["TOD DO: kai log ek saath (parallel encoding)"]
        W1["tukda 1"]:::card
        W2["tukda 2"]:::card
        W3["... tukda 360"]:::card
    end
    subgraph O["NATEEJA"]
        L(["pehle 360p: video live"]):::good
        H["peeche 720p · 1080p · 4K"]:::card
    end
    E --> Q
    Q --> W1
    Q --> W2
    Q --> W3
    W1 --> L
    W2 --> L
    W3 --> L
    L -. "baad me" .-> H
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style U fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style W fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style O fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Viral: 1 minute me 1 lakh view, ek row pe line (parchi pe +1, chhotu batch me)

Vlog viral ho gaya, 1 minute me 1 lakh view. Har view pe hum DB me us video ki ek hi row me `views + 1` kar rahe the.
Ek lakh request ek row ke lock pe line me lag gayi, DB atak gaya, aur us DB pe baaki videos ke like aur comment bhi
ruk gaye. Ye isliye hua kyunki har +1 pe mote register tak bhaag rahe the. To +1 abhi parchi pe likh do. Peeche chhotu
rakh lo: wo parchi dekhta rahe aur batch me mote register me jodta rahe, "is batch me itne +1 aaye". Ek chhotu gira to
2-3 aur hain. Aur YouTube pe likhai bahut zyada hai, to Cassandra jaisa DB.

**Asli naam:** parchi pe +1 = har view ek event, stream me (Kafka), chhotu batch me jode = batch aggregation (memory me
gino, kuch second me ek baar DB me likho; lakh likhai ki jagah ginti ki), likhai zyada = Cassandra. Trade-off: count
thodi der se badhta hai.

Isi pe ek aur raasta (Kafka ya Redis, pehle ek dabbe me jama): koi har ghante ek rupaya de jaaye to har rupaye ke liye bank nahi bhaagte; apne paas jama karo, gaddi
bani to ek saath jama. **Asli naam:** Redis counter (INCR) / Kafka, phir batch me DB.

**Isi pe ek aur misaal (round me: 10-10 rupaye):** screen pe +1 turant dikha do, DB me har baar nahi. Roz 10 rupaye leke
aane wale ke liye har baar bank nahi jaata, 500-700 jama hone pe ek saath; waise hi 1000-2000 view pe batch. Beech me
Kafka ki line, disk pe hai to kuch nahi khota.

```mermaid
flowchart TB
    subgraph V["VIRAL: 1 minute me 1,00,000 view"]
        P1(["+1"]):::pill
        P2(["+1"]):::pill
        P3(["+1 ..."]):::pill
    end
    subgraph K["PARCHI (Kafka stream)"]
        S["har view ek event"]:::card
    end
    subgraph C["CHHOTU (batch aggregation)"]
        G["memory me gino<br/>har kuch second: +4,812"]:::good
    end
    D[("mota register<br/>(Cassandra, ek likhai)")]:::card
    P1 --> S
    P2 --> S
    P3 --> S
    S --> G
    G == "batch" ==> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style V fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style K fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style C fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Script se ek ghante me 10 lakh fake view (gate pe rok, ginti me hi mat lo)

Ek creator ne script likh di: hazaar phone / bot se har 3 second refresh, ek ghante me 10 lakh "view". Views pe paisa milta
hai, wo trending me upar aa gaya, asli creators shikayat kar rahe hain. Ye fraud hai. Aisa view ginti me gino hi mat.
API gateway pe hi rok do, request andar hi mat aane do: ek hi bande / IP se 10 lakh request? Rate limit laga do.
Baar-baar kare to WAF me daal do, ya permanent ban. Peeche Kafka ka worker / consumer pattern dekhta rahe: 3-4 baar wahi pattern
dikha to daal do.

**Asli naam:** gateway pe rok do = rate limit per user / IP / video ([Rate limiter](../02_rate_limiter/02_rate_limiter.md)),
WAF me daal do = WAF ban, worker / consumer pattern dekhe = fraud detection worker / consumer (bot / repeat view ginti se pehle filter, kadam
3 wali stream padh ke).

**Isi pe ek aur misaal (round me: gate pe bouncer):** API gateway = gate pe bouncer: ek view / like wala andar, 10,000
ya script wala gate pe hi bahar, line me ghuse hi nahi.

```mermaid
flowchart TB
    B["Script: hazaar phone / bot,<br/>har 3 sec"]:::bad
    R["Asli dekhne wale"]:::card
    subgraph G["DARWAZA (API gateway)"]
        RL(["had: rate limit"]):::pill
        WF(["baar-baar: WAF ban"]):::pill
    end
    subgraph K["KAFKA STREAM"]
        FD["pattern dekhne wala<br/>(fraud detection)"]:::card
    end
    CNT["ginti (kadam 3)"]:::good
    B -. "roka" .-> RL
    R --> RL
    RL --> K
    FD -- "sirf asli view" --> CNT
    FD -. "3-4 baar wahi pattern" .-> WF
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
    style K fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. Har purani video bhi mehenge storage me, bill aasmaan pe (garam jagah, thandi jagah)

Roz lakhon video aati hain, har ek ki 40 GB original aur 5 quality ki copies. 10 saal purani videos, jinhe mahine me ek
aadmi dekhta hai, wo bhi mehenge tez storage me padi hain. To storage baant do: garam cheez garam jagah, thandi cheez
thandi jagah. Arijit Singh ka naya gaana aaya, YouTube ke paas saalon ka pattern hai, pata hai ye chalega. Uske fan India
me hain, to India ke CDN pe rakh do aur garam storage me. 10-20 saal purana gaana jo koi nahi sunta, thande storage me.
Jo ladka roz file lene aata hai, uski file apne paas; jo mahine me ek baar aata hai, uski file locker me, wo aaye tab
jaake le aao.

**Asli naam:** garam / thanda storage = hot / cold storage tiering (lifecycle policy: itne din koi nahi dekha to sasti
jagah), pehle se India ke CDN pe = popular video ko pehle se regional CDN pe.

```mermaid
flowchart TB
    subgraph HOT["GARAM (tez, mehenga)"]
        A1["Arijit ka naya gaana"]:::good
        CDN(["India ka CDN"]):::pill
    end
    subgraph COLD["THANDA (sasta, laane me der)"]
        O1["10 saal purani video"]:::card
    end
    A1 --> CDN
    A1 -. "itne din koi nahi dekha<br/>(lifecycle)" .-> O1
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style HOT fill:#2a1f14,stroke:#f59f00,color:#ffd27a
    style COLD fill:#14202a,stroke:#4a8fbf,color:#9fd0f0
```

## 6. Purana gaana reel se phat gaya, thandi jagah se late (thodi der garam, phir wapas)

2010 ka ek gaana thandi jagah pada tha. Aaj wo reels pe trend ho gaya, 1 ghante me 50 lakh log. Thandi jagah se laane me
har baar time lag raha, video ghoom rahi, log likh rahe "YouTube down hai?". To aaj wo phat gaya hai, thodi der ke liye
garam storage aur CDN pe rakh lo. Pattern pata hai: ek-do din phatega, roz koi nahi sunega. Jaise Saiyaara ka gaana
India ka hai, Europe wale nahi sunenge, to India ke CDN pe. Fati jeans jaisa: kabhi nahi pehenta tha, trend aaya to 4-5
din pehni, trend thanda hua to wapas almaari me. Roz ginti dekho, 50 lakh, 16 lakh, 10 lakh, 5 lakh... trend khatam,
wapas thande storage me. Purana gaana US ke server pe tha aur India ka traffic roz US tak ja raha, to ek copy Mumbai ke
server pe; 10 din peak ke baad ginti girti dikhe to wapas thandi jagah.

**Asli naam:** phat gaya, garam me lao = trend detect (view spike, kadam 3 wali ginti se), promote to hot storage +
regional CDN; ginti giri, wapas almaari = demote (CDN se hatao, phir cold storage, TTL / lifecycle).

```mermaid
flowchart LR
    C[("THANDA<br/>2010 ka gaana")]:::card
    T(["reel pe trend<br/>50 lakh / ghanta"]):::pill
    H["GARAM + India CDN<br/>(promote)"]:::good
    D(["ginti giri: 16L -> 5L -> khatam"]):::pill
    C --> T
    T --> H
    H --> D
    D -. "wapas almaari (demote)" .-> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

## 7. MrBeast ki nayi video, crore subscribers ko khabar (subscriber wala fan-out)

Arpan ka vlog chal gaya, par asli bojh tab jab MrBeast jaisa bada YouTuber nayi video daale. MrBeast ne nayi video daali, uske crore subscribers ko turant pata chalna chahiye. Ye wahi subscriber wala fan-out hai
jo Twitter me kiya: jisne subscribe kiya hai, sabko notification push kar do, jaise Instagram / Twitter pe follow karte
hain to feed me aata hai.

**Asli naam:** sab subscribers ko push = fan-out ([Twitter](../03_twitter_feed/03_twitter_feed.md)) + [Notification](../04_notification_system/04_notification_system.md)
system. Ghanti ke liye pull nahi chalta (user ko pata hi nahi kuch aaya), isliye bade creator pe bhi push; crore
subscribers ko queue me daal ke workers / consumers thoda-thoda bhejte. Home feed me video dikhana alag baat: wahan Twitter wala
hybrid (bade creator ka pull: feed kholne pe uski nayi video khinch lo) chalta.

```mermaid
flowchart TB
    MB["MrBeast: nayi video"]:::good
    Q[("khabar ki line<br/>(Kafka)")]:::card
    subgraph F["FAN-OUT"]
        N1["subscriber ke tukde 1"]:::card
        N2["subscriber ke tukde 2"]:::card
        N3["... crore tak"]:::card
    end
    P(["push notification"]):::pill
    MB --> Q
    Q --> N1
    Q --> N2
    Q --> N3
    N1 --> P
    N2 --> P
    N3 --> P
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    style F fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. Reels me har swipe pe spinner (agli reels pehle se, sirf shuru ke tukde)

YouTube Shorts ho ya Instagram Reels, chhoti video ka swipe ek hi baat.
Arpan ne Goa vlog se 30 second ke shorts bhi kaat ke daale. Arpan ka dost Ravi Instagram pe reels dekh raha, har swipe pe app server se agli reel maangta, beech me 1-2 second ka spinner aur Ravi
aage swipe kar gaya. Reel ke tukde pehle se CDN pe hain (kai quality me bane, transcoding). Ek banda dhadadhad page padh
raha, to main 20ve page ke khatam hone ka intezaar nahi karunga, chhotu ko bolunga "turant agle 20 page utha la"; wo
intezaar nahi karta, mere paas pehle se saamaan hai.

**Asli naam:** agle page pehle se = pre-fetching (aage ki reels ki list ek saath, unke tukde pehle se phone pe, agli
reel ka player bhi taiyaar).

**Isi pe ek aur misaal (round me: roz ki kitaab):** reel chhoti (30 second se 1 minute); Delhi wale ko har reel US se
nahi, Mumbai ke CDN se; ek dekhi to agli 3-4 saath mangwa ke rakh lo. Roz wahi kitaab padhne wale ki kitaab thodi der
counter pe rakh do.

**Maan lo Ravi mobile data pe, zyadatar reels 1 second me skip, app 5 reels poori achhi quality me utaar raha, pack
shaam tak khatam:** Net dekho: kamzor hai to kam quality laao (240p bahut, pehle blur phir saaf).
Aur jis reel pe engagement 1 second, wo aage dikhani nahi; jisme 30 second guzaare, wahi
dekhna chah raha. Library jaisa: 10 log roz aate, unka pattern samajh ke wahi kitaabein zyada aur alag-alag variety rakh di.
**Asli naam:** ABR (adaptive bitrate), recommendation ka engagement signal (kitni der dekhi).

**Maan lo net achha, par 5 me se 4 reel 1 second me skip, har reel poori 30 second pehle hi aa chuki:** Poori 10
reel laana bewakoofi; shuru ke kuch chunks lo, achha laga to baaki. Chhotu ko sirf 3-4 page laane ko bolo, poora padha to
baaki chupchaap aa jaayenge. Par 1-2 page dekh ke kitaab mat hatao; 1-2 din pattern dekh ke laana kam karo.
**Asli naam:** pre-fetch me sirf pehle kuch second, kitna laana = user ke pattern se. Trade-off: zyada laaye to data aur
battery, kam laaye to spinner. Data saver on ho to pehle se laana band.

**Isi pe ek aur misaal (round me: 8 page ka chhota version):** roz 4 page padhne wale ke liye 100 page ki nahi, 8-10
page ka chhota version counter pe. Har reel 2 second dekh ke swipe, to pehle 2 second hi; aage dekhe to 4, phir 8 second
CDN se turant. Skip kiya to bas 6 second aaya, poori reel nahi.

**Maan lo pattern kaise:** pehle region (India, phir north / south) ka, phir roz ke dekhne se apna. **Maan lo 1-2 reel
achhi nahi lagi:** 1-2 page pe kitaab nahi phaadte, 7 din koi na padhe to hatao. **Asli naam:** region trending, engagement signal.

```mermaid
flowchart TB
    R["Ravi: reel 1 dekh raha"]:::card
    X["Har swipe pe server tak:<br/>1-2 sec spinner"]:::bad
    subgraph PF["AGLE PAGE PEHLE SE"]
        P(["Reel 2, 3, 4 ke shuru ke tukde<br/>phone pe pehle se (pre-fetch)"]):::pill
    end
    C[("CDN: tukde, kai quality")]:::card
    S["Swipe kiya aur chali"]:::good
    R -.-> X
    C --> P
    P --> S
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style PF fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. Viral vlog PRIVATE kiya, par CDN se phir bhi chal gaya (chhotu ko bolo hatao + TTL)

Goa vlog viral, uske tukde Mumbai / Delhi / Dubai ke CDN pe. Ravi ne link dost ko bheja. Shaam ko Arpan ne vlog private
kar diya, DB me flag lag gaya. Agle din dost ne link khola: request seedha Mumbai ke CDN pe gayi, mere paas aayi hi nahi,
tukde wahan pade the, video chal gayi.

CDN ek bada bhai hai jo maan ke chalta ki cheez badalti nahi; par yahan cheez badal chuki. Video chhotu ko di thi, chhotu
saamne serve kar raha, main peeche chai pi raha. Setting private hui to main chhotu ko bolunga: "ye video private ho
chuki, apne CDN se hata de." Ya CDN pe TTL rakho: 1 ghante tak hi rakho, 1 ghante baad CDN wapas mere paas aayega aur
setting dekhega. Jaldi chahiye to jaldi invalidate kar do. YouTube ke CDN apne hain, cheez hamare haath me.

**Asli naam:** chhotu ko bolo hata de = CDN cache invalidation (purge) · 1 ghante tak rakho = CDN pe TTL · wapas aake
setting dekhe = origin pe permission check (private flag).

**Trade-off:** view count 2 minute late chalega, par private video me samjhauta nahi; isliye private hote hi purge, TTL
ke bharose nahi chhodna.

```mermaid
flowchart LR
    U(["dost ne link khola"]):::pill
    C["Mumbai CDN<br/>(tukde pade)"]:::bad
    O["mere paas: DB me PRIVATE"]:::card
    U --> C
    C -. "pehle: seedha chal gayi" .-> U
    O -- "chhotu, hata de<br/>(invalidate)" --> C
    C -- "TTL khatam: wapas aao,<br/>setting dekho" --> O
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

## 10. Goa se LIVE: tukde pehle se bane hi nahi (aate hi chhota tukda, seedha CDN)

Arpan ne Goa se sunset live kiya, 50 hazaar log. Normal video ke tukde pehle se bane padhe the, yahan video abhi ban hi
rahi. Live me tu video aage nahi kar sakta, live ek second hi badhta, to poori video rakhni hi nahi. Tukda aaya, process,
turant bhejo: hamare server pe aaya, wahan se CDN ko, CDN serve karega, phir agla. Paper wali misaal: banda 100 paper
ek-ek karke deta, main har paper chhotu ko deta "baant aa". Thodi buffering net ke hisaab se hogi, wo har jagah.

4K camera se live, Rohan gaon me 5 MB net pe: 4K se 360p banana aasaan (10 km daudne wale ko 1 km), 360p ko 4K koi nahi
banata. To 4K aate hi saath me 360p, 480p bhi bana do, Rohan ko net ke hisaab se chhota.

**Asli naam:** chhote tukde aate hi = live segments (1-2 second) · server se CDN ko = live ingest se CDN edge pe push ·
4K se neeche ki quality saath = live transcoding (sirf downscale) · net ke hisaab se = ABR (kadam 8b jaisa).

```mermaid
flowchart LR
    A(["Arpan ka camera<br/>(4K live)"]):::pill
    S["hamara server<br/>chhota tukda + 360p / 480p / 4K"]:::good
    C["CDN<br/>(paper ek-ek karke)"]:::card
    R(["Ravi: 4K"]):::pill
    K(["Rohan: 360p"]):::pill
    A -- "1-2 sec ka tukda" --> S
    S -- "turant bhejo" --> C
    C --> R
    C --> K
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

---

## Wrap

Upload seedha storage me (parchi server ke paas) -> event pe tod ke parallel encoding, chhoti quality pehle -> dekhna
Netflix jaisa (manifest + CDN) -> har view stream me, ginti batch me (Cassandra) -> fake view gate pe aur stream me
chhaano -> garam / thanda storage, trend pe upar-neeche -> nayi video ki khabar fan-out se -> reels me agli reels ke shuru ke tukde pehle se (pre-fetch, kitna = user ke
pattern se).

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    CR(["Creator"]):::pill -- "presigned URL" --> S3[("Storage box<br/>(S3 / GCS jaisa)")]:::card
    S3 --> W["20-25 worker: tukde,<br/>har quality (chhoti pehle)"]:::card
    W --> CDN[("CDN · garam / thanda storage")]:::pill
    V(["Dekhne wala"]):::pill -- "manifest" --> CDN
    V -- "view +1" --> K["Kafka parchi, chhotu batch me jode<br/>bot gate pe"]:::card
    W --> FO(["Nayi video: fan-out<br/>subscribers ko khabar"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [YOUTUBE_HAND_NOTES.md](YOUTUBE_HAND_NOTES.md)

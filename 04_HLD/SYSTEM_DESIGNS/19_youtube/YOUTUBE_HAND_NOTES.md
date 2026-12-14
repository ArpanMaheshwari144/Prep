# YouTube: hand notes (Goa trip ka vlog)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan YouTuber hai. Goa trip ka vlog: 1 ghante ki 4K video, badi file. Lakhon log dekhenge, viral bhi ho sakta.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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
Numbers YouTube global hai, maan lo 1 se 10 crore user, roz ~5 crore (50 million)
        · lakhon video roz, ek video 100-200 GB tak -> app server se nahi guzar sakti
        · viral video pe ek minute me lakhon view -> ek row pe +1 nahi chalega
        · saalon ki videos x kai quality -> sab tez storage me nahi rakh sakte

DB      likhai bahut (view, like ek saath) to Cassandra jaisa (ya Google ka apna); user aur video ki jaankari
        (metadata) Postgres jaisa SQL; aur storage box.
```

Trade-off: view count thodi der se badhta (DB bachane ke liye) · thandi jagah sasti par laane me der
(isliye trend pe wapas garam) · pehle chhoti quality (4K wale ko thoda intezaar) · reels pehle se zyada laaye to data / battery, kam laaye to spinner.

**▸ Arpan ne round me aise bola**

**Arpan (FR / NFR pe):** nakli view FR nahi, NFR hai. "Bina buffering" jhootha vaada, Netflix jaisa: net ke hisaab se buffering hogi. Net alag-alag (gaon me 5-10 MB, shahar me WiFi 1 GB/s), isliye 144p se 4K; kharab net pe thodi rukegi ya blur, "kabhi na ruke" vaada nahi kar sakte, net dekh ke quality.

**Arpan (round me: storage, CDN):** Apna storage box (S3 / Google Cloud Storage jaisa). YouTube ka zyada hissa Netflix jaisa, bas isme video upload ka system alag. Garam cheez garam jagah, thandi thandi; Google ke apne CDN (Mumbai, Dubai, Europe ...), Delhi se dekh raha to har baar US nahi jaata. CDN pe poori 10 ghante ki video nahi, chhote tukde: pehle 4 minute, phir 5, phir aage; YouTube ki safed patti = itna aa chuka, net band karo tab bhi utna chalega.

```
API     POST /videos              -> upload (upload ki parchi = presigned URL)
        GET  /feed                -> home page, saari video ek saath
        GET  /videos/{id}         -> ek video
        POST /videos/{id}/view    -> view gino
        GET  /recommendations     -> suggestion
        POST /subscriptions       -> subscribe
        nayi video ki khabar = API nahi, server ka push (Android: Firebase FCM, iPhone: Apple APNs)
```

**API (round me):** POST upload (main API). GET saari video (home page khola to sab ek saath). Video pe click: POST, phir GET wo ek video. POST view. GET recommendation (bahut video dekh li to suggestion). POST subscribe, phir GET se pata ki subscribe ho gaya. Nayi video aayi to notification: YouTube apni taraf se push karta (fan-out).

&nbsp;


████████████████████████████████████████████████

**1. Upload dabaya, video hamare app server se hokar storage ja rahi. Usi waqt 10 hazaar creator aur, server ki bandwidth / memory videos me phans gayi, jo sirf search / comment kar rahe the unka app bhi atka.**

**▸ Arpan ka jawab**

Badi file apne paas mat rakho, seedha storage me bhejo. Jaise bank me koi bahut moti file le aaya ki locker me rakh lo. Hum badi file locker me kyun rakhenge? Watchman ko bulao: iska bas ek chhota sa hissa (parchi) apne paas rakho, aur file seedha bade storage me bhijwa do. Khatam kahani.

*Technical me:* "file seedha bade storage me" = pre-signed URL, phone seedha object storage (S3 / GCS) me upload karta, "chhota hissa apne paas" = DB me sirf video ki parchi (metadata), app server pe video nahi.

**▸ Arpan ki ek aur misaal (round me: chhote bank ki parchi)** Mere bank ka chhota locker hai, doosre shehar me mera hi bada bank, bada locker. Sab apna saaman mere chhote locker me rakhne lagein to ek din me bhar jaayega.

To file main nahi leta, use parchi deta hoon jisme sab likha hai: parchi le ke bade bank jao, wo tera saaman apne locker me rakh lenge. Chhote locker me badi file kyun rakhun, uske chakkar me kyun girun.

40 GB kya, 100-200 GB ki video bhi, aur lakhon creator; app server baith jaayega. Seedha bade godown me.


████████████████████████████████████████████████

**2. Video storage me aa gayi. Ab 360p, 720p, 1080p, 4K banana hai. Ek machine poori video ek-ek quality me bana rahi, 3 ghante lag rahe, subscribers poochh rahe "video kab?".**

**▸ Arpan ka jawab**

Badi file hai to 20-25 log lagao. File tod do, chhote-chhote hisse, sab apna hissa fatafat banayein, jab sab ho jaaye to poori file ek jagah jod do. Upload ho jaaye to storage mujhe ek khabar bhej de ki ho gaya. Phir pehle sabse chhoti, theek-thaak quality bana do. Jaise dulha-dulhan ko apni shaadi ki video jaldi dekhni hai: pehle chhoti quality de do, ek baar dekh ke santusht ho jaayenge, aur peeche hamare log 720p, 4K banate rahenge.

*Technical me:* "upload ho gaya, khabar bhejo" = storage event, queue, "file tod do, 20-25 log" = segment me kaat ke parallel encoding (har tukda, har quality), "phir jod do" = merge, "pehle chhoti quality" = 360p pehle publish, baaki baad me.


████████████████████████████████████████████████

**3. Vlog viral: 1 minute me 1 lakh view. Har view pe DB me ek hi row me views + 1. Ek lakh request ek row ke lock pe line me, DB atka, baaki videos ke like / comment bhi ruke.**

**▸ Arpan ka jawab**

Har +1 pe mote register tak bhaagna pagalpan hai. +1 abhi parchi pe likh do. Peeche chhotu rakh lo: wo parchi dekhta rahe aur batch me mote register me jodta rahe: "is batch me itne +1 aaye". Ek chhotu gira to 2-3 aur hain. Ye Kafka jaisa hai: ek stream me aate rahein, chhotu batch me DB me daalein. Aur YouTube pe likhai bahut zyada hai, to Cassandra jaisa DB soch sakte.

*Technical me:* mota register = DB · "parchi pe +1" = view event stream me (Kafka), "chhotu batch me jode" = batch aggregation (memory me gino, kuch second me ek baar likho), count thodi der se badhta = trade-off, "likhai zyada" = Cassandra.

**▸ Arpan ka doosra jawab (Kafka ya Redis, pehle ek dabbe me jama)** Har baar DB me update karna pagalpan. Bheed aa rahi hai to Kafka bhi laga sakte, Redis bhi: sabko pehle ek dabbe me rakh lo. Jaise koi har ghante mere paas ek rupaya leke aa raha, to main har ek rupaye ke liye bank nahi bhaagunga; apne paas rakh lunga, dheere-dheere badhta rahe. Din poora hua, to jitni gaddi jama hui, poora batch chupchaap jaake update kar do.

*Technical me:* "pehle dabbe me" = Redis counter (INCR) / Kafka, "gaddi jama hone pe ek saath" = batch flush to DB.

**▸ Arpan ki ek aur misaal (round me: 10-10 rupaye)** Screen pe animation dikha do ki view badha, par DB me har baar update nahi. Ek aadmi roz 10 rupaye leke aata ki bank me jama kar do; main har baar bank nahi jaata, apne paas rakhta, 500-700 ho gaye to ek saath jama. Waise hi 1000-2000 view jama hone pe batch me update. Beech me Kafka ki line: producer phenkta rahe, consumer dheere-dheere kaam kare, disk pe hai to kuch nahi khota.

*Technical me:* screen pe turant +1 = phone pe hi dikhaya, asli count batch se.


████████████████████████████████████████████████

**4. Ek creator ne script likhi: hazaar phone / bot se har 3 second refresh, ek ghante me 10 lakh "view". Views pe paisa milta, wo trending me upar, asli creators shikayat kar rahe.**

**▸ Arpan ka jawab**

Ye fraud hai. Aisa view ginti me gino hi mat. API gateway pe hi rok do, request andar hi mat aane do: ek hi bande / IP se 10 lakh request? Rate limit laga do. Baar-baar kare to WAF me daal do, ya permanent ban. Peeche Kafka ka worker / consumer pattern dekhta rahe: 3-4 baar wahi pattern dikha to daal do. Rate limiter, Kafka, WAF pehle padh chuke hain.

*Technical me:* "gateway pe rok do" = rate limit per user / IP / video, "WAF me daal do" = WAF ban, "worker / consumer pattern dekhe" = fraud detection worker / consumer (bot / repeat view ginti se pehle filter).

**▸ Arpan ki ek aur misaal (round me: gate pe bouncer)** API gateway = gate pe bouncer: Arpan ek like / view leke aaya, andar jao; Ravi 10,000 leke aaya, ya koi 1000 / 1 lakh ki script leke aaya, gate pe hi rok do, line me ghuse hi nahi.


████████████████████████████████████████████████

**5. Roz lakhon video, har ek ki 40 GB original + 5 quality ki copies. 10 saal purani videos jo mahine me ek baar koi dekhta, wo bhi mehenge tez storage me. Bill har mahine badh raha.**

**▸ Arpan ka jawab**

Storage baant do: garam cheez garam jagah, thandi cheez thandi jagah. Arijit Singh ka naya gaana aaya, YouTube ke paas saalon ka pattern hai, pata hai ye chalega.

Uske fan India me hain, to India ke CDN pe rakh do, aur garam storage me. 10-20 saal purana gaana jo koi nahi sunta, thande storage me.

Jo ladka roz file lene aata hai, uski file main apne paas rakhta hoon; jo mahine me ek baar aata hai, uski file locker me, wo aaye tab jaake le aaunga.

*Technical me:* "garam / thanda storage" = hot / cold storage tiering (lifecycle policy: itne din koi nahi dekha to sasti jagah), "pehle se India ke CDN pe" = popular video ko pehle se regional CDN pe.


████████████████████████████████████████████████

**6. 2010 ka gaana thandi jagah pada tha. Aaj reels pe trend ho gaya, 1 ghante me 50 lakh log. Thandi jagah se laane me har baar time, video ghoom rahi, log likh rahe "YouTube down hai?".**

**▸ Arpan ka jawab**

Aaj wo phat gaya to thodi der ke liye garam storage aur CDN pe rakh lo. Pattern pata hai: ek-do din phatega, roz koi nahi sunega. Jaise Saiyaara ka gaana: India ka hai, Europe wale nahi sunenge, to India ke CDN pe.

Kishore Kumar ka gaana 4 log sun rahe, achanak reel se phat gaya, to use bhi 1-2 din CDN pe. Fati jeans jaisa: kabhi nahi pehenta tha, trend aaya to 4-5 din pehni, trend thanda hua to wapas almaari me.

Roz ginti dekho: 50 lakh, 16 lakh, 10 lakh, 5 lakh... trend khatam, wapas thande storage me. Purana gaana US ke server pe pada tha, India ka traffic roz US tak ja raha aur badhta hi ja raha: ek copy Mumbai ke server pe rakh do.

10 din peak, phir 11, 12, 15, 18 din ginti girti dikhe to wapas thandi jagah.

*Technical me:* "phat gaya, garam me lao" = trend detect (view spike, view count wala stream), promote to hot storage + CDN, "ginti giri, wapas almaari" = demote (CDN se hatao, phir cold storage, TTL / lifecycle).


████████████████████████████████████████████████

**7. Arpan ka vlog chal gaya, uske subscriber nayi video ka intezaar karte. Par asli bojh tab, jab MrBeast jaisa bada YouTuber nayi video daale. MrBeast ne nayi video daali. Uske crore subscribers ko turant pata chalna chahiye.**

**▸ Arpan ka jawab**

Ye wahi subscriber wala fan-out hai jo Twitter me kiya: jisne subscribe kiya hai, sabko notification push kar do, jaise Instagram / Twitter pe follow karte hain to feed me aata hai. Ye pehle ho chuka hai.

*Technical me:* "sab subscribers ko push" = fan-out (Twitter design) + notification system. Ghanti ke liye pull nahi chalta (user ko pata hi nahi kuch aaya), isliye bade creator pe bhi push; crore subscribers ko queue me daal ke workers / consumers thoda-thoda bhejte (Notification design). Home feed me video dikhana alag baat: wahan Twitter wala hybrid (bade creator ka pull) chalta.


████████████████████████████████████████████████

**8. Arpan ne Goa vlog se 30 second ke shorts bhi kaat ke daale. Chhoti video ka swipe (YouTube Shorts ho ya Instagram Reels, ek hi baat). Arpan ka dost Ravi Instagram pe reels dekh raha. Har swipe pe app server se agli reel maangta: phone se server, server se CDN, phir chale. Beech me 1-2 second ka spinner, aur reels me 1 second bhi bahut; spinner dikha aur Ravi aage swipe kar gaya.**

**▸ Arpan ka jawab**

Instagram ke servers yahan hain nahi, to har reel pe bahar tak nahi jaayega; reel ke saare tukde CDN me laake rakh leta hai.

Reel upload hui to 720p, 480p, jitne bhi p hote honge utne me todta hoga, transcoding yahan bhi lagti hogi: reel chhoti hoti hai to pehle chhoti quality bani, phir usse badi, phir usse badi, aur sab CDN ke server pe store.

Ravi ki Instagram ki algorithm set hogi ki wo kis-kis ki reel dekhta hai, wahi reels aayengi. Ab koi dekh raha to 5 reel apne paas rakh lo. Ek scene lete hain: ek banda mere paas aaya, use page padhne hain, mere paas 20 page hain.

Wo dhadadhad padhta raha. To kya main 20ve page ke khatam hone ka intezaar karunga? Nahi, chhotu ko bolunga "turant agle 20 page utha la". Wo 20 page padh le to agle 20 de diye, phir agle 20.

Wo intezaar nahi kar raha, mere paas pehle se saamaan hai use dene ke liye. Bas yahi Instagram karta hai.

*Technical me:* chhotu = phone ka background pre-fetch · "agle 20 page pehle se" = pre-fetching (aage ki reels ki list ek saath aati, aur unke tukde pehle se phone pe, agli reel ka player bhi taiyaar, swipe kiya aur chali), "tukde paas me" = CDN, "kai quality" = transcoding.

**▸ Arpan ki ek aur misaal (round me: roz ki kitaab)** YouTube ke paas har jagah CDN (India, Europe, Dubai). Reel chhoti hai, 30 second se 1 minute, 1 GB bhi nahi. Delhi wala dekh raha to har reel US se kyun, Mumbai ke CDN se.

Arpan ne ek reel dekhi to agli 3-4 saath mangwa ke rakh lo. Net kharab to kam quality me de do; net achha to buffering nahi, kharab to thodi hogi hi.

Ek aadmi roz wahi kitaab padhne aata, main har baar andar se laane jaata; to thodi der ke liye wo kitaab counter pe rakh do.

**▸ Maan lo Ravi metro me mobile data pe hai, 1.5 GB ka pack. Zyadatar reels 1 second me skip karta, par app har baar aage ki 5 reels poori, achhi quality me utaar raha. Shaam 4 baje pack khatam.**

**Arpan:** Dekho uska net kaisa hai. Net itna badhiya nahi chal raha to reels kam quality ki laao, faltu me zyada quality kyun; 240p bahut hai.

Net slow to pehle thodi blur dikhegi; net theek chala to saaf. Net ke hisaab se 240p, 480p ya 1080p.

Aur Instagram ka main funda engagement hai: kisi reel pe meri engagement 1 second hai to wo reel ab dikhani nahi; kisi me 30 second gujaar diye to samajh jaayega ye dekhna chah raha.

Library jaisa: 10 log roz aa rahe, unka pattern samajh gaya ki ye log ye padhne aate hain, to wahi kitaabein zyada aur alag-alag variety rakh di.

*Technical me:* "net ke hisaab se quality" = ABR (adaptive bitrate, pehle blur phir saaf), "1 second wali reel ab nahi" = recommendation ka engagement signal (kitni der dekhi).

**▸ Maan lo Ravi ka net achha, reels 1080p me aa rahi, par 5 me se 4 reels 1 second me skip. App ne har reel poori 30 second ki pehle hi utaar li thi, skip hui reel ke 29 second ka data bekaar.**

**Arpan:** 10 reel poori laana thoda bewakoofi hai: 10 ki 10 skip kar di to aage 10 reel ke liye phir mehnat. To shuru ke kuch chunks le lo; use achha laga to theek, hamari mehnat bhi bekaar nahi gayi.

Copy wala scene: chhotu ko 20 page laane bheja, dekha banda 1-2 page padh ke chala gaya; kal phir aaya, phir 1-2 page. Agle din kaha "chhotu, sirf 3-4 page la, bahut hai".

Usne poora padh liya to chhotu ko chupchaap bhej dunga, wo poore le aayega. Par 1-2 page dekh ke kitaab nahi hataunga, kya pata use teesra-chautha page achha lage.

Shuru me Instagram ke paas hamara kuch nahi hota, kuch bhi dikhata; 1-2 din pattern dekhega ki kya padhta, kitna padhta, phir laana kam karega. Pre-fetch bina soche nahi, dekh ke laaya hua.

*Technical me:* chhotu = phone ka background pre-fetch · "shuru ke kuch chunks" = pre-fetch me sirf pehle kuch second, baaki tab jab reel sach me chale; "kitna laana" = user ke pattern se (kitna skip karta). Trade-off: zyada laaye to data aur battery, kam laaye to spinner. Data saver on ho to pehle se laana band.

**▸ Arpan ki ek aur misaal (round me: 8 page ka chhota version)** Wo roz kitaab ke 4 page padh ke chala jaata, main poori 100 page ki laata, counter bekaar bhar raha.

4-5 din pattern dikha to kitaab ka chhota version, 8-10 page wala, counter pe rakho, kam jagah. Waise hi Arpan har reel 2 second dekh ke swipe karta, to pehle 2 second hi mangwao; aage dekhe to 4, phir 8 second CDN se turant.

2 second pe skip kiya to bas 6 second aaya, poori reel nahi; hamara bhi bacha, uska net bhi.

**▸ Maan lo pattern kaise banta**

**Arpan:** Shuru me Instagram ke paas hamara kuch nahi hota, kuch bhi reel dikhata. Roz jaate hain to use pata lag jaata ye Arpan ye zyada dekhta, to feed me wahi. Algorithm set hota: is region (India) ke log ye zyada dekhte, phir India me north ke log ye, south ke ye. Main bhi library me aisa karunga: is region ke log comic zyada padhte, is region ke horror fantasy.

**▸ Maan lo 1-2 reel achhi nahi lagi**

**Arpan:** 1-2 page pe poori kitaab nahi phaadunga; kya pata teesre-chauthe page pe interesting lage. Thoda-thoda dikhao, pattern samjho. Haan, 7 din nikal gaye aur kisi ne nahi padhi, to us kitaab ko zaroor hata dunga.

*Technical me:* region / sub-region pe trending (cold start), user signal se personal feed; ek-do skip pe nahi hatao, lambe waqt tak koi engagement nahi to hatao.

**9. Arpan ka Goa vlog viral, tukde Mumbai / Delhi / Dubai ke CDN pe. Ravi ne link dost ko WhatsApp kiya. Shaam ko Arpan ne vlog PRIVATE kar diya, DB me flag lag gaya. Agle din dost ne link khola: request seedha Mumbai ke CDN pe, tukde wahan pade the, video chal gayi.**

**Arpan:** CDN ek tarah ka bada bhai hai jo maan ke chalta ki cheez badalti nahi. Par yahan cheez badal chuki hai. Maan lo ek banda mujhe video de ke gaya, log baar-baar dekhne aa rahe, to maine wo chhotu ko de di; chhotu saamne baith ke serve kar raha, main peeche chai pi raha. Ab setting private ho gayi. Request to CDN tak hi jaayegi, mere paas nahi aayegi. To main chhotu ko bolunga: "chhotu, ye video private ho chuki hai, apne CDN se hata de."

Ya CDN pe TTL rakh sakte: video daali to 1 ghante tak rakho. 1 ghante baad CDN wapas mere paas aayega, setting dekhega; theek hai to theek. Jaldi expire karna ho to jaldi invalidate kar do. YouTube ke CDN apne hain, cheez hamare haath me hai: DB me flag laga, dekha video CDN me hai, to cache invalidate kar do, ya TTL apne aap expire.

*Technical me:* "chhotu ko bolo CDN se hata de" = CDN cache invalidation (purge) · "1 ghante tak rakho" = CDN pe TTL · "wapas aake setting dekhe" = origin pe permission check (private flag).

**10. Arpan ne Goa se sunset LIVE kiya, 50 hazaar log. Normal video ke tukde pehle se bane the, yahan video abhi ban hi rahi. Ravi ke phone pe har thodi der spinner, aur dost ko Arpan ka wave 30 second baad dikha. Phir: Arpan 4K camera se live, Rohan gaon me 5 MB net pe.**

**Arpan:** Live me hamara hi fayda hai. Pehle poori video process karni padti thi, ab sirf chhote-chhote tukde. Thodi buffering hogi, wo har kisi me hoti hai: net achha nahi to hogi, achha hai to bahut kam.

Live me tu video aage nahi kar sakta, 10 minute aage kaise karega? Live to ek second hi badhta hai. To poori video rakhne ki zaroorat hi nahi. Tukda aaya, process, turant bhejo; aaya, process, bhejo. Hamare server pe aaya, wahan se CDN ko bhej diya, CDN serve karega, phir agla tukda, phir CDN. Itna tez hota ki user ko pata hi nahi lagta; ek-do baar ghooma, phir aage.

Paper wali misaal: ek aadmi bola "tujhe 100 paper baantne hain, par ek-ek karke dunga". Theek hai, wo ek paper deta, main chhotu ko bolta "le, ise baant aa", phir agla paper. Chhoti si 1 second wali bit dekhni hai, 1 minute wali to abhi bani hi nahi.

4K se live: tu 360p se 4K nahi bana raha, 4K se 360p bana raha. Jis aadmi ko roz 10 km daudata hai, use 1 km daudne bolo to bahut aasaan. Bade se chhota (downscale) aasaan; 360p ko 4K banana mushkil, aur YouTube karta bhi nahi (net pe dekha), warna hazaaron crore server pe phoonk do. To 4K aaya to saath me 360p, 480p bhi bana do, Rohan ko net ke hisaab se chhota.

*Technical me:* "chhote tukde aate hi process" = live segments (1-2 second) · "server se CDN ko bhejo, CDN serve" = live ingest se CDN edge pe push · "poori video rakhni nahi" = live me sirf aakhri kuch tukde chahiye · "4K se 360p bhi" = live transcoding (kai quality ek saath, sirf downscale) · "net ke hisaab se chhota" = ABR.

&nbsp;

Poora design = [19_youtube.md](19_youtube.md)

# Cache: hand notes (Arpan aur Ravi, profile page)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan ki app me har bande ka profile page hai (naam, photo, bio). Ravi mashhoor hai, uska profile din me lakhon log kholte hain. Data DB me hai, aur har baar server DB se padh ke laata hai.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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

**Arpan:** Cache ka kaam bas itna: get kar sakein, put kar sakein, delete kar sakein. "Asli sach DB me" sabko pata hai, FR me daalne ka matlab nahi. "Cache sirf tez copy" hatao, tez to NFR me pehle se hai. DB pe bojh kam = cache ka matlab hi yahi.

*Technical me:* FR = cache ka API (get / put / delete), NFR = latency, staleness, eviction.

**▸ Arpan ne round me aise bola**

**Arpan:** Cache ka kaam get key aur put key, bas. Delete key maine apni taraf se joda (seedha hatana ho to), TTL se wo apne aap bhi hat jaata. Jisne cache padha hai, wo "cache kya, kyun" se hi FR / NFR nikaal dega. NFR me bahut tez, thoda purana chalega (naam badla to kitni der purana dikhe), jagah bhare to purana nikle; baaki jo likha tha wo NFR me nahi aata.

**Numbers (Arpan):** 1 crore user, 50 lakh DAU, unme 30 lakh sirf padh rahe. Pehle samjho ki sach me cache ki zaroorat hai: 30 lakh log roz server pe aake kuch na kuch padh rahe, to haan, cache lagaunga.

&nbsp;


████████████████████████████████████████████████

**1. DB se ek baar padhne me ~50 ms, aur DB ek second me kuch hazaar query hi jhelta. Ravi ka profile har second hazaaron log khol rahe, jabki uska data din bhar me shayad ek baar badalta. Page dheema, DB ki saans phooli.**

**▸ Arpan ka jawab**

Information thodi store kar lete hain. DB se pehle ek dabba rakh le jisme kuch information store kar le: kuch bhi famous, ya aisi information jo padhi bahut ja rahi ho aur update bahut kam ho rahi ho. Ab koi bhi information maange to us dabbe me se de de, baar-baar DB me jaane ki zaroorat na pade. Dikkat hi khatam.

*Technical me:* "DB se pehle ek dabba" = cache (Redis), "padhi bahut, update kam" = cache ke laayak data, "dabbe me se de de, baar-baar DB nahi" = cache hit (cache-aside).

**Ek aur misaal (Arpan, round):** Tony Stark ne Doomsday ka poster daala (face reveal) aur bheed pel rahi hai; use cache me rakh lo, taaki har baar DB query na ho: request aayi to cache se liya. 5 saal ke bachche ko aise samjhaunga: main har baar tere paas kuch poochhne aata hoon aur tu har baar peeche jaake pata karke aata hai, phir batata hai; aisa mat kar, main baar-baar wahi poochh raha hoon, to kahin likh le aur wahin se bata de. Jo info server / user baar-baar maang rahe hain (Virat ki post, Robert Downey Jr. ki post), wahi cache me rakho.


████████████████████████████████████████████████

**2. Dabba RAM ka hai, 64 GB. Log profile kholte gaye, sab jama hote gaye, dabba bhar gaya. Aaj Priya ka video viral, lakhon log uska profile khol rahe, par uske liye jagah nahi. Dabbe me 3 saal purane profile pade hain jinhe mahino se kisi ne nahi khola.**

**▸ Arpan ka jawab**

RAM ko thoda khaali kar do, usme se purana data nikaal do. Jo purana hai, jo kam use ho raha hai, wahan se nikaal do, use lena-dena hi nahi. Jo ab use nahi ho raha aur RAM me pada hai, wo befaltu ki jagah ghere hai, use hata do.

*Technical me:* "RAM khaali karo" = eviction, "jo purana, kam use ho raha, nikaal do" = LRU (Least Recently Used).

**▸ Neeche gaye: LRU kyun, LFU kyun nahi**

**Arpan:** LRU chunta hoon, LFU nahi, kyunki banana aasaan aur jo der se nahi chhua wo kaam ka nahi.

*Technical me:* LRU = haal me kab chhua, LFU = kitni baar chhua.


████████████████████████████████████████████████

**3. Ab 1 crore users, roz khulne wale profile hi 1 TB. Ek machine me 64 GB, LRU kitna bhi chalao, 1 TB ek dabbe me nahi aata. Upar se ek machine ki request ki had, bheed usse kai guna.**

**▸ Arpan ka jawab**

Tod do. 1 crore ko tod do, 20-20 lakh ya 30-30 lakh ek dabbe me rakh do. Wo bhi kam pade to aur tod do, un 20 lakh ko bhi tod do, todte raho. Aur jo dikhta hai wo hash hai, same pe chala jaayega. Hash hum kai baar padh chuke hain.

*Technical me:* "tod do, alag dabbe me" = sharding, "hash, same pe chala jaayega" = key ka hash batata machine, same key hamesha same machine.


████████████████████████████████████████████████

**4. 10 machine, formula `hash(key) % 10`, Ravi machine 3 pe. 11vi machine judi, formula `% 11`, Ravi ke liye machine 7, jahan data hi nahi. Lagbhag har key ki jagah badli, saari request miss, sab DB pe, DB baith gaya.**

**▸ Arpan ka jawab**

Consistent hashing kar do, jo ring me discuss ki thi. Ek ring me machines paas-paas hain. Key ka hash do khaanon ke beech gira to sabse pehle khaane pe chala jaayega. Kho-kho dekha hai?

Jab bada bhaagta hai to main sabse paas wale bande ko dhakka deta hoon: chal tu pakad jaake. Ya do padaav hain, ek 50 km pe, agla 100 km pe.

Gaadi ki headlight kharab hui to main sabse paas wale padaav pe chupchaap ruk jaunga, 100 km pe nahi jaunga. Ring me bahut saare server, beech me jo gira wo sabse paas wale pe jaake baith jaayega.

Jaise highway pe petrol 50 km ka bacha to paas ka pump dhoondhta hoon, door wala nahi (yahi soch leaderboard 6 me: score ke aas-paas).

*Technical me:* "ring me machines paas-paas" = consistent hashing (ring), "sabse pehle khaane pe" = key ghadi ki disha me agli machine pe (hamesha aage wali, peeche wali nahi, chahe peeche wali zyada paas ho; ek hi disha tay hai, isliye dhoondhne pe har baar wahi machine milti). "kho-kho, headlight, paas ka petrol pump" = machine giri to uski keys aage wali agli machine sambhalti, door wali nahi.

**Ek aur jawab (Arpan, round):** Consistent hashing (ring, key paas wale dabbe pe, saare dabbe disturb nahi).

**▸ Maan lo key 47 pe giri. Peeche machine 45 pe (2 door), aage machine 52 pe (5 door). "Sabse paas" to 45 hua, key kahan jaayegi?**

**Arpan:** Ise highway maan le. Petrol pump peeche paas me hai, par highway pe U-turn thodi lunga, U-turn bahut kam hote hain, ek hi disha me badhna hai. Gaadi ghuma ke nahi jaunga. Peeche wala pump nikal gaya, chahe paas ho, main aage wale pump pe hi jaunga. Highway pe aam taur pe yahi hota hai. Kho-kho me bhi same: hum usi aadmi pe dhyaan dete jo us disha me baitha ho.

*Technical me:* "U-turn nahi, aage wala pump" = ring pe ek hi disha (clockwise), key hamesha aage wali machine (52) pe.

**▸ Maan lo saare dabbe bhar gaye, to unhe ring se hata ke alag kamre me kyun nahi rakhte**

**Arpan:** Maine socha bank locker jaisa: dabbe bhar gaye to unme ab kuch aana hi nahi, to unhe ek alag kamre me daal do, khaali dabbe doosre kamre me. Beech me ek aadmi khada kar do jo bataye "teri key is kamre me", aur nayi key khaali kamre me.
Par ring me aise nahi chalta. Ring me dabbe bank locker ki tarah ek-ek karke nahi bharte. Hash har key ko ring pe kahin bhi giraata hai, to saare dabbe ek saath, barabar bharte hain.

Koi dabba "khatam" nahi hota, nayi key purane me bhi aati rehti hai, aur dhoondhne ke liye bhi wahi ring chahiye. Sab bharne lage to naya dabba lagao, wo paas wale ka kuch hissa le leta hai, dono me jagah.

(Mera do kamre wala tareeka bhi kahin chalta hai, par beech wale aadmi ko crore key ka hisaab yaad rakhna padega, aur har request ek kadam extra.)

*Technical me:* dabba = cache ki ek machine · "bank locker, ek-ek karke bharna + beech ka aadmi" = lookup / directory se baantna, "saare ek saath bharte" = hash se barabar baant.

**▸ Maan lo ring ke saare dabbe phir bhar gaye**

**Arpan:** Ring me aur dabbe jodte jao. Ring bada hona dikkat nahi, ring koi kamra nahi, niyam hai; dabbe 10 ho ya lakh, dhoondhna ek hi hisaab. Consistent hashing apna kaam khud karta, interview me naam kaafi.

*Technical me:* "dabbe jodte jao" = scale out (nayi node ring me), "ek hi hisaab" = ring pe lookup.


████████████████████████████████████████████████

**5. Ravi ne apna naam badal diya. DB me naya naam likh gaya, par cache me abhi bhi purana "Ravi", sab cache se padh rahe. (Sawaal: parchi kaatne aur DB likhne ke beech koi request aayi aur purana naam parchi pe likh gaya, to wo theek kaun karega?)**

**▸ Arpan ka jawab**

Mere paas ek diary (DB) aur ek cache ki parchi. Ravi aaya: mera naam "Ravi Kumar" kar do. Sabse pehle apni parchi se "Ravi" kaat dunga, phir DB me "Ravi Kumar". Ab koi get karne aaya, parchi pe Ravi hai nahi, to DB se uthaya "Ravi Kumar" aur parchi pe likh diya. Kaam khatam.
Beech me parchi khaali thi aur request DB pe aa gayi, to ye ek job hai: ek banda hai jo har baar check kar raha, yahan Ravi, wahan Ravi Kumar, to parchi pe Ravi Kumar kar do, kyunki DB hamara source of truth hai. Ho sakta hai kuch second Ravi dikhe, par ye koi paisa thodi hai jo ekdum consistency chahiye. Chahiye hoti to lock laga lete.
TTL alag cheez hai. Sync job tab lagaunga jab cache baar-baar update hota ho (din me 100-200 baar). TTL tab jab data thodi der ke liye hi rakhna ho, jaise koi form bhar raha: chhota TTL laga do, form khaali chhod diya to apne aap gaayab. Har baar TTL se kaam nahi chala sakta, TTL kabhi-kabhi dhokha de deta hai.

*Technical me:* diary = DB, parchi = cache · "parchi se kaat do" = cache DELETE, "DB source of truth" = DB = sach, "banda har baar check kare, farak mila to theek" = background sync (reconciliation) job, "kuch second Ravi dikhe, paisa nahi" = eventual consistency chalegi, "thodi der wala data, chhota TTL" = TTL. Sync job ke saath bhi ek lamba TTL rakho, taaki job chooke to purana data hamesha ke liye na atke (safety net).

**Arpan (teeno ek saath):** Sab ek hi thaili ke chatte-batte hain, ek answer sahi nahi hota. TTL me kuch time baad apne aap delete hota, delete hum khud karte, sync job me hum cache ko update kar rahe; bolne ka tareeka same, bas thoda farak.

*Technical me:* TTL (time pe khud mite) / delete (likhte waqt hum kaatein) / sync job (peeche se milaye) = teen raaste, jagah dekh ke chuno.

**▸ Maan lo poochhe: pehle DB likho phir parchi kaato, ulta kyun nahi?**
Wo bhi chalta hai, beech ka chhed thoda chhota hota hai, par chhed wahan bhi hai: ek dheemi read purana naam laake parchi pe likh sakti hai. Isliye peeche wala banda dono order me chahiye; kaatna fail hua to dobara kaato. Bilkul pakka chahiye to wahi lock / version check.

*Technical me:* "pehle DB phir kaato" = write-then-invalidate, "kaatna fail to dobara" = invalidation retry, "pakka chahiye" = version check / lock.

*Asli company:* Groww me parchi DB commit se PEHLE kat rahi thi; beech ki request ne purana padh ke wahi phir rakh diya. Fix: commit ke BAAD kaato (AFTER_COMMIT). Padh: https://tech.groww.in/holding-revamp-went-live-then-reality-check-hit-hard-5574010bade0

*Asli company:* RevenueCat: DB likhne se pehle parchi ki umar chhoti (~30 sec), phir DB, phir nayi parchi. Beech me gira to bhi purani 30 sec me khud khatam (2023). Padh: https://www.revenuecat.com/blog/engineering/data-caching-revenuecat.md

**▸ Maan lo cache me 1 TB, crore-on key. Sync job ko kaise pata kaunsi key check karni hai? Har key roz DB se milana sambhav nahi.**

**Arpan:** Wahi key dekho jo update hui, baaki se lena-dena nahi. Ek saath 1 TB update nahi hota. Sync job ko time de do: pichhle ek ghante me kaunsi row update hui, sirf unki parchi DB se milao. Phir agla ghanta. Dikkat lage to 2-3 ghante ya ek din ka kar do.

*Technical me:* "pichhle ghante me update hui" = sirf un badli row ki key ka cache milao / theek karo; "time badha do" = window chhoti-badi.

**Ek aur jawab (Arpan, round):** LRU se alag hai TTL: Ravi ne DB me naam badla, par cache me abhi bhi purana naam pada hai; thodi der purana dikhega (isliye NFR me "thoda purana chalega"), phir TTL se apne aap hat jaayega, mujhe kuch nahi karna; agli request DB se naya naam laake cache me rakhegi, phir saari request cache pe jaayengi.
*Technical me:* purana khud hate = TTL.

**Ek aur jawab (Arpan, round): maan lo Ravi ne naam badla, turant apna profile khola, purana naam dikha**

**Arpan:** TTL sab ka ek nahi hota. Mujhe pata hai kaunsi value kitni der rakhni hai: naam badal sakta hai to 30 second, kisi aur ka 1 minute, 5 minute, 10 minute; Virat ki World Cup wali photo jaisi cheez ka 10-30 minute. Ravi ka 30 second rakha; naam badla to 15-20 second purana dikhega, aur wo NFR me pehle hi tay hai ("thoda purana chalega"). Hum kuch na karein to bhi TTL use udaa dega, aur agli GET DB se naya naam laake cache me rakhegi.

*Technical me:* data ke hisaab se TTL (per-key TTL).

*Asli company:* Uber ne Docstore (MySQL) ke aage Redis (cache-aside) me purani value rokne ke liye TTL (5 min) ke bharose nahi chhoda: MySQL binlog (CDC) padh ke sirf badli rows ka cache seconds me hata / bhar diya, aur row ka timestamp version banaya taaki purani row nayi ko overwrite na kare; cache aur DB dono se padh ke milaaya to 99.99% sahi (2024). Padh: https://www.uber.com/blog/how-uber-serves-over-40-million-reads-per-second-using-an-integrated-cache/


████████████████████████████████████████████████

**6. Kuch hafte baad Priya ka craze utar gaya, log uska profile kam kholne lage, aur kadam 2 wale LRU ne uski parchi dabbe se nikaal di. Aaj raat 9 baje uska naya video phir viral, ek second me 10,000 log, sabko miss, sab ek saath DB pe, Priya ki ek hi query 10,000 baar.**

**▸ Arpan ka jawab**

10,000 log ek saath DB jaayenge to DB ko maar denge, pehle unhe roko. Main chupchaap ek chhotu bhejunga: chhotu bhai, jaldi se DB me jaa, Priya ki parchi hot hai, le aa.

Parchi pe likh lunga aur sabko yahin se bhaga dunga, mote register ki taraf koi nahi jaayega. Chhotu raaste me gir gaya ya dheema pad gaya, to kuch second dekh lo.

Nahi aaya to unme se ek aadmi pakdunga: ae bhai tu idhar aa, mote register pe jaa, jo data tu maang raha wo utha la aur mujhe bhi de dena. Wo laya, cache me daal diya, sabko bhej diya. Ye mera backup plan.

*Technical me:* parchi = cache me Priya ki key, mota register = DB · "10,000 ek saath DB pe" = cache stampede, "ek chhotu bhejo, baaki yahin se" = single flight (lock), "kuch second dekho, phir bheed me se ek" = lock ki umar (timeout).

**▸ Maan lo interviewer poochhe, aur raaste?**

**Arpan:** ek ki jagah do chhotu bhejo, ek gira to doosra le aayega. Hot key ko zyada der tak rakho. Ya key ki 3 copy rakho aur sabka expire ka time alag, to sab ek saath kabhi expire nahi honge. "Ek sahi jawab nahi, company kya chahti hai us pe."

*Technical me:* do chhotu = redundant fetch, hot key lambi umar = longer TTL, alag-alag expire = TTL jitter (staggered expiry).

**▸ Maan lo India-Pakistan ka match hai, aur app ne profile page ke upar live score bar laga di. Har profile khulte hi score bhi aata hai, hazaron log refresh kar rahe. "Hot key ki umar badhao" wala tareeka yahan chalega?**

**Arpan:** Score parchi (Redis) me rakhna to majboori hai, warna har refresh pe mote register se score uthega aur wo baith jaayega. Umar lambi karna galat nahi, ek tareeka hai, kab galat hai wo jagah batati hai. Profile din me ek baar badalta, wahan lambi umar theek. Score har ball badalta: umar 1 minute rakhi aur chhakka lag gaya, to 1 minute purana score dikhega. Isliye score badla to chhotu turant jaake parchi pe naya score likh de, umar ke bharose nahi.

*Technical me:* score badalte hi parchi pe naya likhna = write-through (update on write) · lambi umar (longer TTL) = sirf kam badalne wali key (profile) ke liye.

**▸ Maan lo wo ek chhotu DB pe jaake atak gaya, DB zinda hai par bojh se bahut dheema, 2 minute ho gaye. Baaki 9,999 kab tak rukenge?**

**Arpan:** Yahan dikkat chhotu ki nahi, DB ki hai, to ilaaj bhi DB ka. 10-15 chhotu aur bhejne ka fayda nahi, wo bhi dheeme DB pe atkenge. Padhne wale zyada hain to DB ki 2-3 copy bana do: ek primary jo likhta hai, baaki padhne ke liye. Chhotu ne dekha ye copy dheemi hai, to use chhod ke doosri pe jaaye, wahan se jaldi jawab mila, cache me rakha, aur 9,999 sab free, cache se utha ke le gaye.

*Technical me:* "DB ki copy, padhne ke liye" = read replica, "dheemi copy chhod ke doosri pe" = timeout + retry on another replica.

Isi Maan lo me aur neeche (saari copy bhi dheemi): Pehle replica se serve karne ki koshish. Wo bhi dheemi, to thodi der ke liye purani (stale) jaankari dikha do. (Parchi mit gayi to purani kahan se: kadam 7f, doosri parchi / app cache.)

Logon ko pata hi nahi ki Priya ne kya badla; Priya ne naam badla to baaki refresh karein to purana naam dikhega, koi baat nahi, ye sirf Priya ko, hamare server ko aur hume pata hai.

Priya ko UI pe dikha do "tumhari jaankari peeche update ho rahi hai". Purani jaankari local cache me rakh do, saath me TTL (jaise 30-45 second), taaki baar-baar Redis tak bhi na aayein.

DB theek hua, chhotu dobara gaya, nayi jaankari Redis me daali, local ka TTL khatam hua, sab dobara aake naya le gaye.

*Technical me:* "thodi der purani jaankari" = serve stale (stale-while-revalidate), "Priya ko UI pe batao" = read-your-writes ka UI message, "local cache + TTL 30-45 sec" = local cache with short TTL, "DB theek, chhotu dobara" = background refresh.

**▸ Maan lo chhotu parchi bhar laaya, ab baaki bheed ka kya**

**Arpan:** Ek thread andar bhejo, ek request jaaye, laaye, return kare, hum use cache kar denge; phir dobara normal traffic bhejenge, par thoda slow, ekdum se nahi, warna wo dobara gir bhi sakta hai.

*Technical me:* refill ke baad traffic dheere-dheere wapas (ramp-up / warm-up), ek saath nahi.

*Asli company:* Slack me 25% cache machine khaali laut aayi. Har miss ki query DB ke har shard pe jaati thi, DB dab gaya, timeout se cache bhar hi nahi paaya. Fix: query aisi table pe jahan ek hi shard se jawab mile (2022). Padh: https://slack.engineering/slacks-incident-on-2-22-22/

**▸ Maan lo ek bot har second 10,000 aise user id maang raha jo hain hi nahi (50 crore, 70 crore, 99 crore...). Cache me kuch nahi, DB me bhi kuch nahi, cache me rakhne ko kuch nahi, to har baar seedha DB.**

**Arpan:** Main khud ko scene me rakh ke dekhta hoon. Mere paas 1 se 10 tak gintee hai. Ek ladka aaya: "11 hai?" Main andar jaake dekhta hoon, nahi hai. Phir aaya: "33 hai?" Phir andar gaya, nahi hai. 2-3 baar aisa hua, har baar andar jaana pada, main pareshaan ho gaya. Aise to wo number badhata jaayega aur main har baar andar bhaagta rahunga.

To main parchi pe likh lunga "mere paas 1 se 10 tak hai", isse bada koi maange to wahin mana: "11 nahi hai, nikal", andar jaane ki zaroorat hi nahi. Fayda: sabka naam yaad rakhne ki zaroorat nahi, bas ek range. DB SQL hai, id 1, 2, 3 order se banti, to DB me 1 se 10 crore user hain to beech wale zyadatar milenge; koi na mile (user ne account delete kiya, ya number chhoot gaya) to neeche wala null raasta. 50 crore maanga to parchi dekh ke wahin mana, DB tak gaya hi nahi.

Range ke andar wala, jaise 500, nahi mila to null de do; null ka kya karna wo uska engineer if-else lagaye. Aur koi 500 baar-baar maange (range ke andar, par hai nahi), to main parchi pe likh lunga "500 = null"; ab koi bhi 500 maange, DB jaaunga hi nahi.

*Technical me:* "nakli id, har baar andar (DB) bhaagna" = cache penetration. "parchi pe range, bahar wala wahin wapas" = request aate hi id range check (input validation), cache aur DB se pehle; galat id na cache tak pahunchti na DB tak. (Yahan parchi = range ki parchi, cache wali key nahi.) Range ke andar par nahi mila = null ko bhi cache me rakho (negative caching, thodi der ki umar), taaki baar-baar wahi nakli id DB tak na pahunche.

**▸ Neeche gaye: beech ki id delete ho gayi to**

**Arpan:** Beech ki row delete ho gayi (user ne account hataya, ya save fail hua to number chhoot gaya) to ye normal hai, galti nahi; wahi null wala raasta, parchi pe "500 = null".

*Technical me:* beech ka delete = normal gap (wahi null wala raasta).

*Asli company:* Facebook ne memcache me ek key pe bheed (thundering herd) rokne ke liye miss pe sirf ek client ko token (lease) diya, wahi DB se laake cache bharta, baaki thoda ruk ke cache dobara padhte; ek key pe token 10 sec me ek hi baar, aur isi token se purani value ka galat set bhi rukta (2013). Padh: https://www.usenix.org/system/files/conference/nsdi13/nsdi13-final170_update.pdf


████████████████████████████████████████████████

**7. Priya ki parchi cache me aa gayi, par ek second me lakhon log. Ring pe uski key sirf machine 4 pe. Baaki 9 aaram se, akeli machine 4 pe poori bheed, dheemi hote-hote girne lagi.**

**▸ Arpan ka jawab**

Baaki machine pe baant de. Machine 4 ka replica bana de, teen jagah ho gayi, to bant gaya. Ya ring me aur jagah bitha de: machine 8 tu bhi dekh le, machine 9 tu bhi dekh le. Jaise bheed zyada ho gayi to ek aur gaadi extra kar lo. Ek gaadi me sab nahi aa sakte, to ek-do chhoti gaadi kar lo.

*Technical me:* "machine 4 ka replica, 8 aur 9 tu bhi dekh" = hot key ki copies kai machines pe, "ek aur gaadi" = padhne ki bheed copies me bat-ti.

**▸ Maan lo pehle se pata hai bheed kab aayegi (Diwali flash sale, iPhone launch, World Cup)**

**Arpan:** Ye predicted hai; website ko pehle se pata hota, isliye wo sab taiyaar karke rakh dete. Twitter ko bhi pata hai World Cup kab hai. Isliye ye cheez bahut kam hoti: sale kab hai, dev ko pehle se pata hota.

*Technical me:* cache pre-warm (event se pehle garam key cache me bhar do), capacity pehle se badhao.

**▸ Maan lo Priya ki key machine 4, 8, 9 teeno pe hai (copies), usne naam badla, aur sirf machine 4 ki parchi kati.**

**Arpan:** Refresh pe kabhi naya naam aayega, kabhi purana, kyunki 8 aur 9 pe abhi purani parchi padi hai. Kadam 5 wala niyam "pehle parchi kaato" sirf ek machine pe nahi, jitni copies hain sab pe lagao. Aur kadam 5 wala peeche ka banda (sync job) bhi sirf ek jagah nahi, saari copies jaanche.

*Technical me:* parchi = copy wali machine pe cache key · copies pe bhi delete = hot key ki har replica invalidate, sync job copies bhi = reconciliation sab replicas pe.

**▸ Arpan ka doosra jawab (thodi der main se padhwao)**

**Arpan:** Priya ne naam badla to copy tak pahunchne me time lagta, thodi der Priya ko main machine se padhwa do.

*Technical me:* read-your-own-writes (thodi der primary se).

**▸ Maan lo Priya ab roz ki mashhoor hai, uski parchi machine 4, 8, 9 pe garam padi rehti, pelam pel log padhte. Aaj theek 8 baje parchi ki umar khatam, ek saath lakhon log, chhotu ko mote register se aane me 2 second.**

**Arpan:** Sabse pehle to aisi parchi ko ek hi baar me khatam hone hi nahi dunga. Wo parchi bahut garam hai, us pe pel ke users aa rahe, 1000 nahi, 10 lakh, 20 lakh, pelam pel.

To main us pe nazar rakhunga: chhotu dekh, sun idhar aa, iski umar abhi 20 second ki hai, badha de, 60 kar de, phir +60, phir +60.

Aur 10 lakh log aa rahe to ek counter pe nahi, 10 pe baant do, aur sabki umar ek saath khatam nahi hogi, kisi me thoda jitter, kisi ki 20 second me, kisi ki 30 me, kisi ki 50 me.

Maan lo kuch der ke liye meri nazar hat gayi aur counter 7 ki umar khatam ho gayi, wahan ek saath ek lakh request aa gayi. Kya wo ek lakh DB pe jaayengi? Nahi.

Mote register pe bheed lag jaayegi, aur bhi log wahan apna kaam kar rahe, unke liye dikkat hogi. To main bolunga: sab ruko, chupchaap, ekdam shaanti.

Chhotu bhai ja, yahan parchi ud gayi hai, mote register me ja, jo ye log maang rahe uska pata la, aur yahan likh de. Chhotu parchi le ke aaya, maine dekha kya likha hai, likh liya: aa jao sab, dobara aa jao.

*Technical me:* mota register = DB · (jawab me "counter" = Priya ki copy wali machine (4, 8, 9...), "10 counter pe baant do" = 10 copy, "counter 7 ki umar khatam" = jis copy ki parchi mit gayi, jaise machine 8.) "garam parchi pe nazar, umar badhate raho" = hot key ka TTL extend (refresh-ahead), "copies ki umar alag" = TTL jitter, "sab ruko, ek chhotu jaaye" = single flight (lock, kadam 6).

**▸ Maan lo chhotu gira, aur tune kaha thodi der purani information de do. Par umar khatam hote hi machine 8 ki parchi to mit gayi, purani doge kahan se?**

**Arpan:** Ek parchi nahi hai. Mujhe pata hai 60 second me ye khatam ho gayi to sab log ek saath aa jaayenge, mujhe dikkat ho jaayegi.

To main chupchaap ise ek aur parchi pe likh ke apne paas rakh leta hoon, jisme information pehle se hai. Asli wali khatam ho gayi to bolunga: bhai abhi ke liye ye le lo, thodi der purana dekh lo.

Phir wahi chhotu jaayega, la ke parchi dega: le bhai, updated information, ab sab yahan se padh lo. Apni parchi maine phaad ke phenk di, khatam kahani.

Purani information app ke cache se, browser ke cache se bhi de sakte; un pe thodi umar rakho, 60 second purana dekh lenge, koi baat nahi, phir wo udega aur log Redis pe aayenge, wahan naya mil jaayega.

Chhotu gir gaya to ek aur chhotu laga do: yaar ye to 2 second ka kaam hai, use 10 second ho gaye, chhodo use, tu chala ja. Backoff tab, jab maine 10 chhotu bheje aur ek bhi nahi aaya; tab maanunga ki DB gira.

Ek chhotu gira to DB nahi gira, baaki counter to chal rahe hain.

*Technical me:* "chupchaap doosri parchi, thodi der purana" = stale copy (soft / hard TTL: soft umar nikli to purana turant do aur peeche se naya lao = stale-while-revalidate), "app / browser ka purana, chhoti umar" = local cache pe chhota TTL, "ek gira to doosra chhotu" = retry, "10 na aayein tab backoff" = backoff: chhotu bheja, nahi aaya, thoda ruko, doosra bheja, nahi aaya, ab thoda zyada ruko, teesra bheja; har baar intezaar badhta (1, 2, 4 sec), mote register pe bombard nahi. 10 me se ek bhi na aaye tab maano mota register (DB) gira. Jitter yahan nahi: jitter kadam 7 wala hai (chain me 7e), counter / copies ki umar me thoda +1, +2 jod do taaki sab ek saath na mitein.

**▸ Maan lo machine 8 tak log seedhe nahi aate, hamare 50 server ke raaste aate hain. Har server ne dekha parchi nahi hai, har server ne apna-apna chhotu bhej diya. Mote register pe ek ki jagah 50 chhotu khade.**

**Arpan:** Sahi baat hai, LB to round robin / load ke hisaab se bhej raha, kabhi kisi pe, kabhi kisi pe: pehla aaya counter 1 pe gaya, phir counter 10 pe, phir 17 pe, phir 20 pe, aur har counter ka apna chhotu mote register ki taraf bhaaga.

To main bahar saamne khada hoon, sab counter ko dekh raha hoon. Ruko sab, hold on, chup, ekdam shaanti banaye rakho. Saare 50 counter ko roko, bas 1 second, kuch nahi.

Chhotu log chup ho jao, shor nahi, sabke chhotu apne counter pe jaake chup khade ho jao.

Ek counter ka chhotu bulaya: bhai chhotu sun, ye sab pagal hain, inki baat na sun, faltu ki baat kar rahe tere se, idhar aa, mote register pe ja, usme information padi hogi, padh ke sabko de de, khatam kahani.

50 chhotu ko jaane ki zaroorat hi nahi, 50 ki jagah 1 chhotu bhi kaam kar lega. Ek information hi to laani hai yaar, 50 chhotu kyun bhejne? Ek chhotu jaayega, 50 ka apne aap update ho jaayega.

*Technical me:* (yahan "counter" = hamara server, "50 counter" = 50 server, har server ka apna chhotu.) "sabke saamne ek banda, sirf ek chhotu jaaye" = distributed lock (sab server ke beech saajha lock: Redis me ek key, SET NX + umar; jisne pehle liya wahi DB jaaye, baaki ruk ke cache dekhein). Kadam 6 ka lock sirf ek server ke andar ho to 50 server ke 50 chhotu jaate; isliye lock saajha.


&nbsp;

Poora design = [10_distributed_cache.md](10_distributed_cache.md)

# Yelp search: hand notes (5 km ke andar burger)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Ravi raat 10 baje app kholta hai aur "burger" likhta hai. Use aas-paas ke burger wale restaurant chahiye, galat spelling pe bhi. Restaurant ki asli jaankari (naam, menu, khula / band) Postgres me hai. (Reel se aaya: Yelp search design; Elasticsearch pehle Foundations 12 me padha, aas-paas wala geohash Uber se.)

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

```
   +-----------------+     +------+     +---------------------+
   |  User (Ravi)    | --> |  LB  | --> |  Yelp server (3-4)  |
   |  lat / long     |     +------+     +---------------------+
   +-----------------+                     |               |
                                           v               v
                              +-------------------+   +------------------------+
                              |  Elasticsearch    |<--|  DB: AWS RDS Postgres  |
                              |  search + aas-paas|   |  dukaan, menu, time,   |
                              +-------------------+   |  rating (writes kam)   |
                                       ^  event       +------------------------+
                                       +-- badlaav aate hi

   CDN: restaurant ki photos / menu paas ke shehar se (US bhi bahut bada)

saath me:
  · Elasticsearch = search ki copy (aas-paas + text + sort) --> pehle 10
  · badlaav aate hi change event (+ raat ki job, jo chhoota wo bhi)
  · Postgres = asli sach (naam, menu, khula / band)

 1   "burger" pe 8 sec, "burgr" pe zero          ->  aas-paas (geohash) + Elasticsearch, galat spelling bhi (geo filter, fuzzy)
 1b  aas-paas kam restaurant mile                ->  hexagon ka ghera bada karte jao, phir rating se sort (H3 k-ring)
 1c  DB kaunsa                                   ->  writes kam, NoSQL nahi: AWS RDS Postgres = asli sach, search ES pe
 2   Burger Singh band, search me abhi bhi       ->  Postgres aur ES sync, band dukaan "Closed" dikhe, Zomato jaisa (DB -> search sync)
 3   dopahar ka naya burger, ES ko raat 2 baje   ->  badlaav aate hi event ES ko + raat ki job jo chhoota (change event, reconciliation)
 3b  Kafka chahiye?                              ->  numbers dekh ke: 10-20 hazaar seedha sambhle, Kafka nahi; 1 lakh peak pe socho
 4   300 m wali 4.6 star 15ve number pe          ->  sort user chune (rating / doori), server sort kare, phone ko pehle 10 (pagination)
 5   10 user "11 baje", 1 user "9 baje"          ->  maalik ka likha sach, nahi to saare saal ke review (owner-verified > crowdsourced)
```

**Arpan ka nichod:** "Yelp = Uber aur search ka mixture. Aas-paas ka salon / restaurant dhoondho, rating padho, wahan chale jao ya contact karo. Uber me driver chalta, yahan dukaan khadi rehti; isliye bas aas-paas + search."

████████████████████████████████████████████████

## FR / NFR / Numbers (interview me pehle 2 minute)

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

Yelp pe chala ke (Arpan, 2-Dec):
```
FR   kuch bhi search karo, aas-paas ki cheezein dikhein (chhota app, bas yahi)
NFR  S  bahut saare user aayein to app na gire
     C  jhooth na dikhe: address / dukaan ki jaankari sahi
     A  system available rahe
     L  search tez ho
     jhootha review = hamare haath me nahi, NFR nahi
```

**▸ Arpan ne round me aise bola**

Koi bhi kuch dhoondhe to use aas-paas ka search milna chahiye, jaise Zomato karta; kisi ne kuch dhoondha aur mil gaya aas-paas ki range me, geo filter wahi. Iska FR simple hi hai, aas-paas ka dhoondha mila, bas. Yelp chhota hai, FR / NFR bhi chhote hi banenge. Kadam 1 aur 4 FR me, 2 aur 3 NFR me.

*Technical me:* FR = geo search (fuzzy bhi) + sort; NFR = DB aur search ka sync (Closed badge, change event + raat ki job).

**Numbers:** Zomato jaisa aas-paas dhoondhne wala app, worldwide nahi (US me chalta). Ek area me 5 lakh log ek saath "pizza" faltu number hai; 10-20 hazaar maano, itna server sambhal leta, iske liye alag hal nahi chahiye.

████████████████████████████████████████████████

## Round: Arpan ke shabd + API (dhaancha upar Ek nazar me)

Yelp aas-paas dhoondhne wala app hai, Zomato jaisa. Writes kam hain, trillion writes nahi; isliye NoSQL ki zaroorat nahi, AWS RDS Postgres. Search ka kaam Elasticsearch karega. Ravi lat / long bhejega, aas-paas ke hexagon dekhenge (Uber jaisa), kam mile to ghera bada karte jayenge, phir rating se sort. Yelp Google reviews jaisa hai: users rating aur review se jaankari theek karte rehte. DB me update hua to event Elasticsearch ko.

*Technical me:* "event bhej do ES ko" = change event (DB -> search index sync) · "hexagon bada karte rahenge" = ring badhana (H3 k-ring) · "users ki rating se data theek" = crowdsourced data.

```
API     POST search   -> "burger" + Ravi ke coordinates (lat / long)
        GET  results  -> aas-paas ke, sort kiye hue, pehle 10
```

**▸ Arpan (API)**

"API yahan koi lambi kahani nahi: user search POST karega, saath me uske coordinates; GET se apne result."

&nbsp;


████████████████████████████████████████████████

**1. Raat 10 baje Ravi "burger" likhta hai. Abhi sirf Postgres hai, 50 lakh restaurant, har ek ke naam aur menu me "burger" dhoondhna (LIKE '%burger%'), 8 second. Upar se "burgr" likha to ek bhi result nahi.**

**▸ Arpan ka jawab**

Ravi ne burger likha, to uske aas-paas ka, geohash, uska latitude longitude hoga, aur uske aas-paas ke jitne restaurant me burger hai wo dikha denge. Ye wahi cheez hai jo Uber me karte, same. Ab usne "burger" nahi "burgr" likha, to Elasticsearch hai, ek cheez jo kuch bhi likho sahi option de degi: burger. Almost easy hai, pehle se padha hua.

*Technical me:* "aas-paas ke restaurant, latitude longitude" = geo filter (geohash / radius), "kuch bhi likho sahi option" = Elasticsearch (inverted index) + fuzzy search (typo tolerance). (bana-banaya: AWS OpenSearch / Elastic Cloud; hum sirf sikhate kya aur kaise dhoondhna, Foundations 12)


████████████████████████████████████████████████

**2. Search ab Elasticsearch se, asli data Postgres me. "Burger Singh" ne aaj ke liye dukaan band ki (chhutti), Postgres me "closed". Par Ravi ke search me Burger Singh abhi bhi aa raha, ES ke paas purani jaankari.**

**▸ Arpan ka jawab**

Postgres aur Elasticsearch ko sync kar do: Burger Singh close ho gaya to close dikha do. Ye thodi hoga ki Burger Singh search me aana hi band; Zomato me restaurant aate hain, bas Closed dikhta hai, dikkat kya hai. To Postgres aur Elasticsearch ke beech sync job chala do: ye ab close ho chuka, to close.

*Technical me:* "Postgres aur ES sync" = DB -> search index sync (Postgres sach, ES search ki copy), "band dukaan Closed dikhe" = status field (filter / badge), thodi der ES peeche = eventual consistency.


████████████████████████████████████████████████

**3. Sync job har raat 2 baje. Paas wale "Burger Point" ne dopahar 1 baje menu me "Paneer Burger" joda, Postgres me turant. Shaam 8 baje Ravi "paneer burger" search kare, nahi aata; ES ko raat 2 baje pata chalega. Restaurant wala shikayat kar raha.**

**▸ Arpan ka jawab**

Koi badlaav hua to ek single job chala do. Raat ko jo job chalegi wo to chalegi, par badlaav ho rahe to jaise hi Postgres me aaye, ek event bhej do Elasticsearch ko: ye bhi aa gaya, ye bhi kar de. Jaise S3 me hota hai, same jawab.

**Arpan (Kafka kab):** Kafka numbers dekh ke decide karunga. Zomato jaise food delivery me ek saath zyada se zyada 20 hazaar order maano, wo seedha sambhal leta, Kafka ka matlab nahi. Haan, ekdum peak pe 1 lakh log ek saath aa gaye to gola ghoomta dikhao, "order place ho gaya", Kafka peeche sambhal lega. Amazon jaise ke liye Kafka soch sakta; Yelp kahan chalta (US / Europe) pata nahi, to wo alag baat.

*Technical me:* "badlaav pe event" = change event (Postgres me badlaav hua to event), "raat wali job bhi" = reconciliation job (jo event chhoota wo pakde).


████████████████████████████████████████████████

**4. Ravi ne "burger" likha, 5 km ke andar 200 restaurant, screen pe 10. Upar wahi jinke naam me "burger" zyada; 4.9 km door 2 star sabse upar, 300 meter wali 4.6 star 15ve number pe. Kaun upar?**

**▸ Arpan ka jawab**

Rating wale upar aayenge, par ye depend karta hai. Frontend pe sort ka option laga sakte: kilometer se sort ya rating se, user jo chune wo upar. Server ke paas saare restaurant rahenge, phone ke paas wahi jaayenge jo sort hue. Burger likha to saare aate hain: Burger King, naam me burger, menu me burger, neeche hi sahi par aate. Ravi ne "rating se sort" kiya to rating wale upar, chahe 4 km ho, 10 km ya 15 km.

*Technical me:* "sort ka option user chune" = sort param (rating / doori), "server ke paas saare, phone ko sorted pehle 10" = server-side sort (Elasticsearch me) + pagination.


████████████████████████████████████████████████

**5. Burger Singh ka band hone ka time: 10 users (2025) bolte "11 baje band", 1 user (Dec 2026) bolta "9 baje band". Ravi ko kaunsa dikhaoge?**

**▸ Arpan ka jawab**

Pehle dekho maalik ne khud time daala hai ya nahi; Yelp me dukaan wala apna page claim karke time badal sakta hai. Maalik ne likha to wahi sach: DB me likho, event bhejo, Elasticsearch update. Na 10 users sahi, na 1 user. Maalik ne nahi likha to 2023, 2024, 2025, 2026 ke saare review dekho, kya pata sardi me jaldi band karta ho; jo sabse theek lage wo time dikhao.

*Technical me:* source ki priority (owner-verified > crowdsourced), review history se time nikalna.

**Yelp me do raaste (net se jaancha):** (1) maalik apna page claim karta hai, phone / email se verify hota hai, uske baad time aur menu khud badal sakta hai, jab chahe dobara. (2) jis page ko maalik ne claim nahi kiya, uspe users "Edit Business" se badlaav bhejte hain.

&nbsp;

Poora design = [23_yelp_search.md](23_yelp_search.md)

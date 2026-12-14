# Google Maps: hand notes (Whitefield se Wilson Garden ka raasta)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan Whitefield me hai, scooty / gaadi me Wilson Garden jaana hai. Phone me Google Maps khola, "Whitefield se Wilson Garden" daala. Use raasta dikhna chahiye, 2-3 raaste, kahan traffic hai, kitna time lagega.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se. (Pehle se aaya: shehar ke hisse = Uber; Kafka + worker = Kafka; S3 + CDN = YouTube / Netflix.)

```
                         POST /route (from, to) -> LB
  +------------------+ ------------------------> +==== Google ka server (bahut saare, replica) =============+
  | Arpan ka phone   |                           | +-----------------+     +------------------------------+ |
  | (Whitefield)     | <------------------------ | | Route algo      | --> | Graph: chauraha + sadak      | |
  | [raasta + tile   |   2-3 raaste + ETA,       | | 2-3 raaste,     |     | + pehle se bane SHORTCUT     | |
  |  pehle se rakha] |   raasta update hota rahe | | ETA se sort     |     | wazan = abhi ka waqt         | |
  |                  |                           | +-----------------+     +------------------------------+ |
  |                  |                           +==========================================================+
  |                  |                                                                ^
  |                  |  har kuch sec: location + speed                                | har sadak ki
  |                  | ---------------> +-------+    +----------------------------+   | speed -> wazan
  |                  |                  | Kafka | -> | Worker: cell ke hisaab se  |---+
  |                  |                  +-------+    | jodo, metro / jam alag,    |
  |                  |                               | + pichhle hafton ka pattern |
  |                  |   GET /tile/{zoom}/{x}/{y}    +----------------------------+
  |                  | <------- CDN <------- S3 (pehle se bane tile + area ka graph / shortcut = offline download)
  +------------------+

  phone ki location ---> +------------------------------+
                         | Naya raasta pakdo: traces se | ---> Graph me naya edge
                         | shak, satellite / bahut log  |
                         | = pakka                      |
                         | (naya desh, bahut saara =    |
                         |  Kafka workers)              |
                         +------------------------------+

 0a  har request pe aadha shehar ghoomna (Dijkstra)   ->  pehle se SHORTCUT, request pe sirf bade road (Contraction Hierarchies)
 0b  2-3 raaste kaise                                 ->  pehla raasta mehenga karo, phir dhoondho; milte-julte hatao; ETA se sort
 0c  map ki tasveer kahan se                          ->  zoom ke chaukor TILE, pehle se bane, S3 -> CDN (YouTube jaisa)
 0d  laal / hara aur ETA                              ->  phone ki live speed -> sadak ka wazan + pichhle hafton ka pattern
 1   Silk Board pe truck palta, raat ka shortcut purana ->  dost ko itla: fase phone ki live speed se wazan abhi badlo
 2   50 lakh phone, har 2 sec chitthi                  ->  shehar ke hisse (cell) · laal batti / highway pe kam bhejo · Kafka + worker batch
 3   upar metro 60 km/h, neeche jam                    ->  metro me jam nahi lagta: chaal se group alag (mode detection) + line se milao
 4   baaton me galat mod, Domlur ki gali               ->  lagaataar location se pakdo, aakhri point se naya raasta (rerouting)
 5   Wilson Garden pe paas ka petrol pump              ->  apna cell + padosi cell, distance se sort
 6   Hebbal underpass me net gaya                      ->  raasta + tile pehle se phone pe, guddi (GPS gaya to andaze se), net aate hi wahin se
 7   naya flyover map me nahi                          ->  phones ke traces se shak, bahut traces / satellite se pakka, tab naya edge
 8   IPL ke baad MG Road laal                          ->  jam phones se, raaste walon ka ETA dobara + "X min faster" doosra raasta
```

████████████████████████████████████████████████

## FR / NFR / Numbers / API (interview me pehle 2 minute)

**Bolne ke shabd (12-Dec round, Arpan: "main Google kaise karta hoga bolta hoon, ye nahi ki MAIN kaise karunga"):**
```
"Google karta hoga / hota hoga"        -> "main aisa karunga" / "my design: ..."
"ek algorithm hai, naam nahi pata"     -> "main shortcut pehle se bana ke rakhunga"
maan ke chalna                         -> "I'm going to assume ... (100 crore user)"
do raaste ho                           -> "do option hain: X, Y. Main Y lunga, kyunki ..."
jo pata nahi                           -> "andar ka pata nahi, main aise design karunga"
```
Shabd ka source: "System Design Interview Fundamentals" kitaab ki misaalein ("I'm going to assume..." / "I would choose option 2 since...").

Google Maps pe chala ke (Arpan, 10-Dec):
```
FR   user ne daala "Whitefield se Wilson Garden" -> use sabse tez, sabse kam traffic wala raasta dikhe (2-3 raaste)

NFR  S  scalable: billion user pe na toote, crore log ek saath chala rahe
     C  "raasta hamesha sahi" ka vaada nahi (log Google ke raaste pe kahin aur pahunche, news me aata);
        C ka matlab: jo raasta dikhe usme sach me tezi ho, traffic kam ho, traffic ho to pehle pata lage (laal)
     A  24/7 chale, gola ghoomta na rahe
     L  zaroori: gaadi me baitha hoon, Maps load hi hota ja raha, raasta dikh nahi raha = kis kaam ka

Numbers  ~100 crore log roz (DAU, mota andaza); bahut bada system.
```

API (Arpan, 10-Dec):
```
POST /route     { from: (lat, long), to: (lat, long) }
                Google ko Whitefield / Wilson Garden ka naam nahi, coordinate pata hote hain
GET  /route     raasta wapas; 2 raaste dikhaye to dono isi se aayenge

Beech ki baat (yahan traffic hai to laal, ye raasta zyada jaata hai) API nahi:
phone aur Maps lagaataar real time baat karte. Shayad WebSocket (chat jaisa).
Offline map: area ka graph + shortcut CDN se phone pe (0a, 12-Dec round).
```

████████████████████████████████████████████████

## Padhai (10-Dec, chat me)

- Shehar = graph: chauraha = node, sadak ka tukda = edge, wazan = waqt (distance nahi). Seedha Dijkstra paani jaisa chaaron taraf phailta, crore log ek saath = Maps load hi hota rahe (S + L toot-te).
- Tez kaise: pehle se SHORTCUT (chhota chauraha B hatao, A -> C seedha 5 min). Request pe dono taraf se sirf bade road / shortcut pe. Kitaabi naam: Contraction Hierarchies.
  Arpan (12-Dec round): "roz wahi 10 km, har baar algorithm kyun chale? beech me point Z: A se Z aur Z se B pehle se bana lo, A se B jud gaya; chhote hisse dekho, pehle se bane."
  Arpan (12-Dec round), kahan rakhein: "sadak kal bhi 4 km, aaj bhi, raaton-raat nahi badalti, to pehle se bana ke CDN me, har baar calculate nahi." Jaanch: Google offline maps yahi (area download, phone khud raasta); par jam / ETA / doosra raasta live = server (offline me Google bhi nahi deta). Roz ka jam purane data se AI pehle se.
  Arpan: "har baari algorithm process thodi karega; CDN me daal diya, CDN se serve." Raasta: graph + shortcut -> S3 -> CDN -> phone (offline map phone me rehta, aata CDN se); jam / ETA / doosra raasta -> server.
- 2-3 raaste: sabse tez nikaalo -> us raaste ki sadak mehengi (jaise jam) -> phir dhoondho; bahut milte-julte hatao; ETA se sort.
- Map ki tasveer = TILE (zoom ke hisaab se chaukor tukde), GET /tile/{zoom}/{x}/{y}; pehle se bane -> S3 -> CDN -> phone (YouTube video jaisa). Aajkal data wala tile (vector), phone khud banata.
- Traffic / ETA: phone har kuch sec location + speed -> har sadak ki speed -> edge ka wazan -> laal / hara + ETA; saath me pichhle hafton ka pattern.
- Ek phone ruka = jam nahi (Arpan, 12-Dec round; reel se juda): "ek gaadi ruki to ek gaadi ke liye raasta laal nahi karenge. Dheere-dheere aur gaadi aayengi, 100 phir 200 khadi, unke saare phone ruke pade, tab laal kar do."
- Jam failna + pehle se (Arpan, 12-Dec round): "poori sadak jam to log aas-paas jaayenge, to aas-paas bhi jam ki sambhavna dikhao. Gurgaon highway pe shaam 4-5 office chhutti ka jam, Saturday nahi; sadak pe kaam chal raha ho to wo bhi pehle se. It's all about prediction."

████████████████████████████████████████████████

### Kadam 1: Silk Board pe truck palta, raat ka shortcut purana (CUE: dost ko itla)

**Scene:** Somvaar 9 baje Silk Board pe truck palta, 2 min pehle. Raat ke shortcut me Silk Board = 5 min, asal me 40 min. Maps Arpan ko Silk Board wala raasta na de, kaise?

**Arpan:** "Gali me shaadi ka band aa gaya, jam lag gaya. Main bheed se nikal ke doosre kone pe pahuncha, dekha mera dost bhi aa raha, aur log bhi aa rahe; ye bekaar me phansenge. Inhe PEHLE ITTILA kar dun: bhai yahan se mat aana. Wahan jo log pehle se phanse hain unke phone Maps se jude hain; phone se le lo: gaadi ruk gayi, bahut jam, laal dikha do. Ab peeche se kisi ne Maps khola, laal dikha, doosra raasta chun liya. Google phone se har second baat kar raha. Raat me map update hua ya nahi, koi dikkat nahi."

**Technical me:** fase hue phone ki live speed = crowd-sourced traffic -> us sadak ka wazan abhi badla -> naya raasta abhi ke wazan se. Raat ka shortcut = sirf dhaancha; wazan live se bharte (CH ka "customizable" roop).


████████████████████████████████████████████████

### Kadam 2: 50 lakh phone, har 2 sec chitthi, server baith jaayega (CUE: laal batti pe khade ko baar-baar mat poochho)

**Scene:** Somvaar 9 baje Bangalore me 50 lakh log Maps khol ke chal rahe, har phone har 2 sec "main yahan, is speed se" bhej raha. Server kaise na baithe?

**Arpan:** "Zomato me ye pehle kar chuke: seedha DB me update nahi. Server ke upar ek ladka baitha, neeche lakhon gaadiyan pelam pel bhej rahi, server phat gaya. (1) Shehar ko chhote hisson me baanto: Silk Board alag, Whitefield alag, Whitefield ke andar aur chhote, Koramangala bhi. (2) Laal batti 1 minute ki, 100-200 gaadi khadi, har 4 sec bhej rahi = bekaar; gaadi hil hi nahi rahi, pata hai jam hai, laal dikha do, ab 10-30 sec me poochho. 5 minute se truck ke peeche 1000 gaadi khadi, wahi baat. (3) Seedha highway, 10 km, dost saamne se seedha aa raha, use khade hoke dekhta nahi rahunga; har 1 km pe ek baar bata de, 10 km me 10 baar. (4) Sab ek saath server pe nahi: kahin likh lo, Kafka me daalo, peeche worker / consumer batch me update karein; ya Cassandra jaisa DB jo bahut likhna jhel sake. Par 100 crore DAU pe Cassandra bhi kitna jhelega pata nahi, aur bekaar ka bojh kyun badhana."

**Technical me:** hisse = geo sharding (geohash / cell, Uber jaisa) · kam bhejo jab kuch badla nahi = adaptive sampling (jam / highway pe kam) · Kafka + worker batch = stream processing, har sadak ki speed ek jagah jod ke.

████████████████████████████████████████████████

### Kadam 3: Silk Board ke upar metro, 800 phone 60 km/h, neeche jam (CUE: metro me jam nahi lagta)

**Scene:** Silk Board ke upar Namma Metro, neeche gaadiyan 5 km/h. Metro me 800 log, phone jeb me, sirf location on, Maps nahi khola. Google ko dikhta "Silk Board pe 800 phone 60 km/h", sadak hari dikhne lagi.

**Arpan:** "Jisne Maps me mode chuna (car / metro / paidal), Google ko pata hai; metro wale ki speed sadak me nahi ginegi. Jinhone kuch nahi chuna: metro me jam lag hi nahi sakta, jam sirf gaadi me (na plane, na rail, na metro). Do dost: ek gaadi me, ek metro me, dono Silk Board pe. Gaadi wale ki location 4-5 sec me hil hi nahi rahi, 5 minute ek jagah = pakka sadak pe jam. Metro wala 10 sec me Silk Board paar. Google ka server dono ko alag-alag dekh raha: jo ek saath tez nikal gaye wo metro, jo khade wo sadak. Metro hi kharab ho jaaye wo alag baat."

**Technical me:** chaal se group alag karna = mode detection (activity recognition) · point ko naqshe ki line (sadak ya metro track) se milaana = map matching.

████████████████████████████████████████████████

### Kadam 4: baaton me galat mod, Domlur ki gali me ghus gaya (CUE: dost ko "aage se le liyo")

**Scene:** Maps ke raaste pe Old Airport Road pe tha, baatein karte galat mod, Domlur ki gali me. Maps ko kaise pata, naya raasta kaun banaye: phone ya server?

**Arpan:** "Phone aur Google ka server lagaataar baat kar rahe, tabhi location taaza milti hai. Maps kabhi nahi bolta 'tu galat mud gaya'. Mera ghar ek chaukor ghere me, teen gali, sab judi hui; ghar doosri gali ke beech. Dost baaton me pehli gali me ghus gaya; main bolunga ya to peeche jaake doosri gali le, ya aage chal, aage se doosri le liyo, baat ek hi. Sadak judi hai, to Google mere aakhri point se turant raasta dobara nikaalega (server pe) aur aage dikhane lagega; right mudna tha aur aage nikal gaya to 'koi baat nahi, aage se U-turn, wahin pahunch jaayega'."

**Technical me:** raaste se hatna pakadna = off-route detection (phone pe ho sakta, raasta uske paas) · aakhri point se naya raasta = rerouting (server pe, wahi route algo).

████████████████████████████████████████████████

### Kadam 5: Wilson Garden pe "paas ka petrol pump", 50 lakh log ek saath (CUE: har ek ka apna gola)

**Scene:** Wilson Garden pahunch ke Maps me "paas ka petrol pump" dhoondha. Usi waqt Bangalore me 50 lakh log paas ka petrol pump / ATM / chai dhoondh rahe, har ek ka "paas" alag.

**Arpan:** "Ye Uber jaisa hai. Main SRV Agadi hospital ke paas khada, mere 2 km me ek pump. Doosra banda Wilson Garden bus stand pe, 1.5 km door, uske 500 m me pump. Google ke paas do raaste: ya poore Wilson Garden ka ek bada gola, dono ko same dikhao; ya chhote-chhote tukde. Bada gola galat: mujhe bus stand wala dikhega jo 2 km se zyada pad jaata hai. To shehar ko chhote tukdon me todo, aur har user ki apni location se sabse paas wala dikhao: is bande ko 500 m wala, us ko 200 m wala."

**Technical me:** chhote tukde = geohash / cell (Uber, Yelp jaisa) · user ke cell + padosi cell me hi dhoondho, phir distance se sort = nearby search. Raaste ki distance (sadak se) aur seedhi distance alag; "paas" sadak wali distance se tay ho sakta.

████████████████████████████████████████████████

### Kadam 6: Hebbal underpass me net gaya, 2-3 minute (CUE: dost ko pehle se "tunnel me ghabrana mat, seedha rehna")

**Scene:** Whitefield se Wilson Garden, Maps chal raha. Hebbal flyover ke neeche lamba underpass, phone me 2-3 minute koi signal nahi. Screen pe map / raasta dikhe ya khaali? Bahar nikalte hi aage ka raasta aur ETA kahan se? Beech me phone ko kaise pata ki tu kahan hai?

**Arpan:** "Net chala gaya to ye Google ke server ki galti nahi; offline map milega ya nahi, ye FR me pehle hi saaf kar lete hain. Net nahi hai to phone aur Google ka server us waqt baat nahi kar paate, ye 100% pakka. Par jo raasta shuru me phone pe aa chuka, us pe guddi seedha chalta reh sakta hai (Zomato me padha tha). Jaise dost mere ghar aa raha aur beech me badi tunnel hai, main pehle hi bol deta hoon: 'tunnel me net jaayega, ghabrana mat, seedha rehna'. Waise hi Google ko pata hai ki is tunnel me roz net jaata hai (roz 10-15 hazaar gaadi nikalti), to wo chhota sa patch pehle hi phone me daal de: yahan seedha jaana hai. Tunnel A pe net gaya, B pe wapas aaya; A se B ka Google ko kuch nahi pata. B pe net aate hi phone location bhejega, taar jud gaya, server wahin se aage ka raasta aur ETA de dega."

**Technical me:** raasta + aas-paas ke map tukde navigation shuru hote hi phone pe = prefetch / cache (isliye chalti navigation me screen khaali nahi hoti; net band karke NAYA search karo to "can't reach internet") · underpass me NET (server se baat) aur GPS (satellite, chhat ke neeche nahi aata) dono ja sakte; sirf net gaya to guddi asli GPS se, GPS bhi gaya to aakhri speed + disha (+ sensor) se guddi aage = dead reckoning · net aate hi location bhej ke wahin se raasta / ETA = reconnect + reroute.

████████████████████████████████████████████████

### Kadam 7: Bellandur me naya flyover, map me hai hi nahi (CUE: Google har jagah gaadi nahi bhejta)

**Scene:** Bellandur me kal naya flyover khula. Map me abhi wo hai hi nahi; log us pe chal rahe, par Maps unhe neeche jam wali sadak pe dikha raha aur raasta bhi purana bata raha. Map me flyover kaise aayega, kisi ke haath se daale bina? Aur sirf 2 gaadi us line pe chali to utne pe hi daal de?

**Arpan:** "Google har baar apni gaadi nahi bhejta. Phones lagaataar coordinates bhejte rehte hain. Ek gaadi pul ke neeche ruki khadi, ek usi coordinate pe thoda upar tez chal rahi; Google dono dekhta hai. Wilson Garden se Koramangala pehle 30 minute lagte the, ab kuch log 15 minute me pahunch gaye: ye kaise? kuch naya khula hai. Par ETA tabhi nikalega jab raasta graph me ho. Raat 2 baje 2 gaadi tez nikli to seedha nahi daal sakte; pehle 'shak' (naya raasta ho sakta hai), phir pakka karo: ya apni gaadi bhejo, ya satellite ki tasveer, ya aas-paas ke aur logon ke phone us line pe chalte dikhein. Pehle server / log bhi dekh lo ki koi gadbad to nahi."

**Technical me:** phones ke coordinates = GPS traces (probe data) · un se naya raasta pakadna = map inference · 2 gaadi = sirf shak (candidate), bahut saare traces + satellite / Street View gaadi se pakka hone par hi graph me naya edge · edge aane ke baad hi us raaste ka ETA / routing.

**Ek aur jawab (Arpan, 12-Dec round):** "Mongolia jaise desh me bahut saari nayi sadkein hain; wahan 10-15 ki jagah 100-200 gaadi utaar do, satellite bhi. Itna naya data ek saath, to peeche Kafka workers laga do jo raasta bana ke algorithm me daal dein."

████████████████████████████████████████████████

### Kadam 8: IPL ke baad Chinnaswamy se 40,000 log ek saath, MG Road laal (CUE: dost ko phone, "is road pe jam, doosra le")

**Scene:** Raat 11 baje match khatam, 40,000 log ek saath nikle, zyadatar Indiranagar / Koramangala. Sabse tez MG Road (20 min), Cubbon Park wala 25 min. Sab MG Road pe gaye, 10 minute baad MG Road laal, ETA 50 min, Cubbon Park khaali.

**Arpan:** "Google ka kaam raasta dikhana hai; jam Google ki galti nahi, sadak pe kaun kaise chala wo insaan ki baat. 40,000 log ek saath MG Road pe nahi pahunchte: koi tez chalata hai, koi aaram se. Jaise hi gaadiyan ruki, Google ko phones se pata chalta hai: bahut saare phone ek jagah khade, to wahan laal. Jo abhi raaste me hain unke liye ETA dobara nikalta hai aur doosra raasta dikhata hai, '10 min faster' wala, touch karo to wahi raasta. Jaise mera dost peeche aa raha, main jaam me phansa to usse phone karta hoon: 'is road pe jam, Maps pe doosra raasta dekh, wahan se nikal'. Jo MG Road pe ghus chuke wo U-turn le ke upar se nikal sakte hain."

**Technical me:** phones ki live speed se jam pakadna = live traffic · raaste me chal rahe logon ka ETA dobara + "X min faster" wala doosra raasta = dynamic rerouting (Kadam 1 jaisa, ab bheed wale scene pe).

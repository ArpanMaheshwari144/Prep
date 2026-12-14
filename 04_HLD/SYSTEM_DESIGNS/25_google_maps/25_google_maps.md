# Google Maps: Whitefield se Wilson Garden ka raasta

Arpan Whitefield me hai, scooty / gaadi me Wilson Garden jaana hai. Phone me Google Maps khola, "Whitefield se Wilson
Garden" daala. Use 2-3 raaste dikhne chahiye, kahan traffic hai, kitna time lagega, aur raaste me galti ho to naya raasta.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd).

**Pehle se aaya:** shehar ko chhote hisson (cell) me baantna = [Uber](../15_uber/15_uber.md) · Kafka me daal ke worker
batch me = [Kafka](../12_message_queue_kafka/12_message_queue_kafka.md) · pehle se bani cheez S3 + CDN se =
[YouTube](../19_youtube/19_youtube.md), [Netflix](../18_netflix/18_netflix.md) · bahut saare phone ki lagaataar location =
[Uber](../15_uber/15_uber.md). Neeche sirf naya.

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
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

---

## FR / NFR / Numbers / API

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

Google Maps pe chala ke (Arpan, 10-Dec):
```
FR   user ne daala "Whitefield se Wilson Garden" -> use sabse tez, sabse kam traffic wala raasta dikhe (2-3 raaste)

NFR  S  scalable: billion user pe na toote, crore log ek saath chala rahe
     C  "raasta hamesha sahi" ka vaada nahi (log Google ke raaste pe kahin aur pahunche, news me aata);
        C ka matlab: jo raasta dikhe usme sach me tezi ho, traffic kam ho, traffic ho to pehle pata lage (laal)
     A  24/7 chale, gola ghoomta na rahe
     L  zaroori: gaadi me baitha hoon, Maps load hi hota ja raha = kis kaam ka
```

**Numbers (Arpan):** ~100 crore log roz (DAU, mota andaza), bahut bada system.

**API (Arpan):** "Google ko Whitefield / Wilson Garden ka naam nahi, coordinate pata hote hain. Beech ki baat (yahan traffic,
laal dikha do) API nahi, phone aur Maps lagaataar baat karte hain; shayad WebSocket (chat jaisa)."

```
API     POST /route                 -> { from: (lat, long), to: (lat, long) }
        GET  /route                 -> raasta wapas; 2-3 raaste ho to sab isi se, ETA ke saath
        GET  /tile/{zoom}/{x}/{y}   -> screen pe dikhne wale tukde (CDN se)

        (phone -> Google: har kuch sec location + speed = lagaataar baat, alag API nahi)
        (offline map: area ka graph + shortcut CDN se phone pe, 0a)
```

---

## 0a. Har request pe aadha shehar ghoomna (pehle se shortcut)

Maps ke liye Bangalore ek graph hai: har chauraha ek node, do chauraahon ke beech ka sadak ka tukda ek edge, aur edge ka
wazan = us tukde pe lagne wala WAQT (distance nahi; jam me 1 km bhi 20 min). Seedha Dijkstra Whitefield se paani ki tarah
chaaron taraf phailta hai, ulti disha (Hoskote) bhi, aur tab rukta hai jab Wilson Garden mile. Delhi se Mumbai maango to aadha
Bharat. Crore log ek saath = Maps load hi hota rahega (S aur L dono toote).

Zindagi me tu har gali nahi sochta: ghar ki gali -> bada road -> Old Airport Road -> Richmond Road -> Wilson Garden ki gali.
Beech me sirf bade road. Graph me yahi = SHORTCUT, aur ye pehle se bante hain, request aane se pehle: chhota chauraha B
hatao, A -> C seedha (2 + 3 = 5 min). Request aane pe dono taraf se (Whitefield se upar, Wilson Garden se upar) sirf bade
chauraahon / shortcut pe chalo, beech me milo. Aadhe Bangalore ki jagah kuch hazaar node.

**Asli naam:** graph (node, edge, wazan) · Dijkstra · Contraction Hierarchies (shortcut + dono taraf se Dijkstra).

**Ek aur misaal (Arpan, 12-Dec round):** main roz wahi 10 km jaata hoon, to har baar poora algorithm kyun chale? A se seedha B mat dekho. Beech me ek point Z maan lo: A se Z ka raasta aur Z se B ka raasta pehle se bana ke rakho, to A se B jud gaya. Google ko poora raasta nahi, chhote hisse dekhne hain, aur wo hisse pehle se bane hon.

**Ek aur jawab (Arpan, 12-Dec round), pehle se bana maal kahan:** sadak kal bhi 4 km thi, aaj bhi, parson bhi; raaton-raat nahi badalti. To jo nahi badalta (sadak, distance, shortcut) wo ek baar bana ke CDN se phone tak bhej do, har baar server pe calculate mat karo. Google ke **offline maps** yahi karte: area download, poora raasta usi area me ho to phone khud raasta nikaal leta. Jo har minute badalta (jam, ETA, "10 min faster" wala doosra raasta) wo live wazan se server pe; offline me Google bhi traffic aur alternate route nahi deta ([Google Maps Help](https://support.google.com/maps/answer/6291838)). Roz ka pattern (shaam 6 baje yahan jam) bahut saare purane data se AI pehle se nikaal ke rakhta hai.

Arpan: "har baari algorithm process thodi karega; ek baar bana ke CDN me daal diya, CDN se serve." Offline map aakhir me phone me rehta, par aata CDN se (YouTube ka download bhi phone me rehta, aata CDN se).

```
sadak-graph + shortcut (pehle se bana, roz nahi badalta)
    -> S3 -> CDN (paas wala) -> phone me download -> phone khud raasta
jam / ETA / doosra raasta (har minute badalta) -> sirf server
```

```mermaid
flowchart LR
    X["Seedha Dijkstra:<br/>paani jaisa chaaron taraf,<br/>aadha shehar ghooma"]:::bad
    subgraph G["PEHLE SE SHORTCUT<br/>(Contraction Hierarchies)"]
        A["A"]:::card -- "2 min" --> B["B (chhota chauraha)"]:::card
        B -- "3 min" --> C["C"]:::card
        A == "shortcut 5 min" ==> C
    end
    W(["Whitefield"]):::pill -- "upar: bade road" --> M["beech me mile"]:::good
    WG(["Wilson Garden"]):::pill -- "upar: bade road" --> M
    W -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style G fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## 0b. 2-3 raaste kaise (pehla mehenga karo, phir dhoondho)

Dost bole "koi aur raasta bata", to tu sochta hai "Old Airport Road band hai", phir dhoondhta hai. Wahi: sabse tez raasta
nikaalo (Old Airport Road, 35 min) -> us raaste ki sadkon ka wazan badha do (jaise jam) -> phir dhoondho (ORR -> Koramangala,
42 min) -> phir badhao, phir dhoondho. Jo raasta pichhle se 80-90% same ho, hata do. Bache 2-3 ko ETA se sort, sabse upar
neela, baaki dhoosar.

**Asli naam:** alternative routes (penalty method) · candidate raaste aate hain, unhe ETA se rank karte hain.

```mermaid
flowchart LR
    R1["Raasta 1: Old Airport Rd<br/>35 min"]:::good --> P["Old Airport Rd<br/>ka wazan badhao"]:::pill
    P --> R2["Raasta 2: ORR -> Koramangala<br/>42 min"]:::card
    R2 --> P2["phir badhao, phir dhoondho"]:::pill
    P2 --> R3["Raasta 3"]:::card
    R3 --> S["80-90% same = hatao<br/>bache ETA se sort"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

---

## 0c. Map ki tasveer kahan se (tile, S3, CDN)

Poori duniya ki ek tasveer phone pe bhejna bekaar. Duniya ko chaukor tukdon (TILE) me kaato: zoom 0 = 1 tile, har zoom pe
har tukda 4 me, zoom 15 pe ek tile = kuch galiyan. Phone sirf screen wale tile maangta hai: GET /tile/{zoom}/{x}/{y}; ungli se
khiskaya to kinare ke naye. Tile roz nahi badalte, isliye pehle se bana ke S3 jaise store me, aur Bangalore ke paas CDN se
(YouTube / Netflix ka video jaisa). Aajkal aksar tasveer ki jagah DATA wala tile (yahan sadak, itni chaudi, ye naam), phone
khud map banata hai, ghumao / zoom pe dhundhla nahi.

**Asli naam:** map tiles (z / x / y) · vector tile · CDN · object store (S3).

```mermaid
flowchart LR
    T["Pehle se bane tile<br/>(zoom / x / y)"]:::pill
    T --> S3[("S3 jaisa store")]:::card
    S3 --> CDN["CDN<br/>(Bangalore ke paas)"]:::good
    CDN -- "GET /tile/15/x/y<br/>sirf screen wale" --> P(["Arpan ka phone"]):::pill
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

---

## 0d. Laal / hara aur ETA (phone se lagaataar baat)

Gaadi me Maps khula hai to phone har kuch second chupchaap bhejta hai: "main yahan, is speed se". Laakhon phone. Old Airport Road
pe 200 phone 8 km/h = laal; ORR pe 150 phone 40 km/h = hara. Isse har sadak (edge) ka wazan badalta: laal / hara dikhta, ETA
nikalta, raasta badal sakta ("aage jam, ye 5 min tez"). Saath me pichhle hafton ka pattern: "har somvaar 9 baje Old Airport
Road jam".

**Asli naam:** crowd-sourced traffic (probe data) · live edge weights · ETA prediction.

**Ek aur jawab (Arpan, 12-Dec round):** ek gaadi ruki (chai pe, petrol pe) to ek gaadi ke liye raasta laal nahi karenge. Dheere-dheere aur gaadi aayengi, 100 phir 200 khadi, unke saare phone ruke pade, tab laal kar do. Akela phone = uski marzi, bahut saare ek saath = sadak.

**Ek aur jawab (Arpan, 12-Dec round), jam failna + pehle se dikhana:** ek poori sadak jam ho gayi to log aas-paas ki sadkon pe jaayenge, to wo bhi jam ho sakti hain; isliye aas-paas ki sadak pe bhi "jam ki sambhavna" dikha do. Aur jo roz hota hai wo pehle se: Gurgaon highway pe shaam 4-5 baje office chhutti ka jam, Saturday nahi; kisi sadak pe kaam chal raha ho to wo bhi. "It's all about prediction."

```mermaid
flowchart LR
    P(["Laakhon phone"]):::pill -- "location + speed" --> G["Google: har sadak<br/>ki speed"]:::card
    H["Pichhle hafton ka<br/>pattern"]:::card --> E
    G --> E["Edge ka wazan<br/>(waqt)"]:::pill
    E --> O["Laal / hara + ETA<br/>+ raasta badlo"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
```

---

## 1. Silk Board pe truck palta, raat ka shortcut purana (dost ko itla)

Somvaar 9 baje Silk Board pe truck palta, 2 min pehle. Raat ke shortcut me Silk Board = 5 min, asal me 40. Gali me shaadi ka
band aa gaya, jam; tu bheed se nikal ke doosre kone pe pahuncha, dekha dost aa raha, aur log bhi; ye bekaar phansenge, inhe
PEHLE ITTILA kar do. Wahan jo pehle se phanse hain unke phone Maps se jude hain: gaadi ruki, bahut jam -> laal dikha do. Peeche
se kisi ne Maps khola, laal dikha, doosra raasta chuna. Raat me map update hua ya nahi, farak nahi: raat ka shortcut sirf
dhaancha, wazan abhi ka.

**Asli naam:** crowd-sourced traffic · live wazan se dobara raasta (shortcut ka dhaancha pehle se, wazan baar-baar bharo =
Customizable Contraction Hierarchies).

```mermaid
flowchart LR
    X["Silk Board: raat ka shortcut 5 min,<br/>asal me 40 min"]:::bad
    F(["Fase hue phone:<br/>gaadi ruki"]):::pill -- "live speed" --> W["Silk Board ka wazan<br/>abhi 40 min"]:::pill
    W --> N["Peeche wale Arpan ko<br/>doosra raasta"]:::good
    X -.-> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 2. 50 lakh phone, har 2 sec chitthi (hisse, kam bhejo, Kafka)

Somvaar 9 baje Bangalore me 50 lakh phone, har 2 sec ek chitthi = har second ~25 lakh. Server ke upar ek ladka baitha, neeche
lakhon gaadi pelam pel bhej rahi, server phat gaya. Teen kaam:
1. Shehar ko chhote hisson me baanto: Silk Board alag, Whitefield alag, Whitefield ke andar aur chhote.
2. Kuch badla hi nahi to kam bhejo: laal batti pe 100-200 gaadi khadi, 5 minute se truck ke peeche 1000 gaadi, hil hi nahi
   rahi; pata hai jam hai, laal dikha do, ab 10-30 sec me poochho. Seedha 10 km highway, dost seedha aa raha, use khade hoke
   nahi dekhta; har 1 km pe ek baar.
3. Sab ek saath DB pe nahi: Kafka me daalo, peeche worker batch me har sadak ki speed jodein; ya Cassandra jaisa DB jo bahut
   likhna jhel sake (par 100 crore DAU pe wo bhi kitna, pata nahi; bekaar ka bojh kyun).

**Asli naam:** geo sharding (cell / geohash, Uber jaisa) · adaptive sampling · stream processing (Kafka + worker, batch).

```mermaid
flowchart LR
    X["50 lakh phone, har 2 sec<br/>= har second ~25 lakh"]:::bad
    P(["Phone"]):::pill -- "jam / highway pe<br/>kam bhejo" --> K["Kafka<br/>(cell ke hisaab se)"]:::pill
    K --> W1["Worker: Silk Board cell"]:::card
    K --> W2["Worker: Whitefield cell"]:::card
    W1 --> S[("Har sadak ki speed")]:::good
    W2 --> S
    X -.-> K
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 3. Upar metro 60 km/h, neeche jam (metro me jam nahi lagta)

Silk Board ke upar Namma Metro, neeche gaadiyan 5 km/h. Metro me 800 log, phone jeb me, sirf location on. Google ko dikhta hai
"Silk Board pe 800 phone 60 km/h", sadak hari, log jam me phans gaye. Jisne Maps me mode chuna (car / metro / paidal), uski
speed sadak me nahi ginni chahiye. Jinhone nahi chuna: metro me jam lag hi nahi sakta, jam sirf gaadi me. Gaadi wale ki location
4-5 sec me hil hi nahi rahi, 5 minute ek jagah = sadak pe jam; metro wala 10 sec me Silk Board paar. Jo ek saath tez nikle
wo metro, jo khade wo sadak; sadak ki speed sirf sadak walon se. (Metro hi kharab ho jaaye, wo alag baat.)

**Asli naam:** mode detection (chaal se group alag) · map matching (point ko sadak ki line ya metro track se milaana).

```mermaid
flowchart TB
    X["Silk Board pe 800 phone 60 km/h<br/>= sadak hari (galat)"]:::bad
    P(["Silk Board ke saare phone"]):::pill --> C{"Chaal kaisi?"}:::card
    C -- "5 min ek jagah,<br/>4-5 sec me hile nahi" --> R["Sadak: jam (laal)"]:::good
    C -- "10 sec me paar,<br/>ek saath 60 km/h" --> M["Metro: sadak me mat gino"]:::good
    X -.-> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 4. Baaton me galat mod, Domlur ki gali (aage se le liyo)

Maps ke raaste pe Old Airport Road pe tha, baatein karte galat mod, Domlur ki gali me. Phone aur server lagaataar baat kar
rahe, location taaza hai, isliye pata chal gaya ki tu raaste se hat gaya. Maps kabhi nahi bolta "tu galat mud gaya". Ghar
chaukor ghere me, teen gali judi hui, ghar doosri ke beech; dost pehli me ghus gaya to bolunga: peeche jaake doosri le, ya
aage chal, aage se le liyo, baat ek hi. Sadak judi hai, to server tere aakhri point se turant naya raasta nikaalta hai: "aage se
U-turn, wahin pahunch jaayega".

**Asli naam:** off-route detection (phone pe ho sakta, raasta uske paas hai) · rerouting (aakhri point se, server pe, wahi route algo).

```mermaid
flowchart LR
    X["Domlur ki gali:<br/>raaste se hat gaya"]:::bad
    P(["Phone: lagaataar location"]):::pill --> D["Phone: apne raaste ki<br/>line se door hoon"]:::card
    D --> N["Server: aakhri point se<br/>naya raasta"]:::pill
    N --> O["Aage se U-turn,<br/>wahin pahunch"]:::good
    X -.-> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 5. Wilson Garden pe "paas ka petrol pump" (har ek ka apna gola)

Wilson Garden pahunch ke "paas ka petrol pump" dhoondha; usi waqt 50 lakh log paas ka pump / ATM / chai dhoondh rahe, har ek
ka "paas" alag. Tu SRV Agadi hospital ke paas, tere 2 km me ek pump; doosra banda bus stand pe (1.5 km door), uske 500 m me.
Poore Wilson Garden ka ek bada gola banake dono ko same dikhaya to tujhe bus stand wala milega jo 2 km se zyada pad jaata hai.
Isliye shehar ko chhote tukdon me todo; har user ke apne tukde aur padosi tukdon me hi dhoondho, phir distance se sort.

**Asli naam:** geohash / cell (Uber, Yelp jaisa) · nearby search (apna cell + padosi cell, phir distance se sort). Raaste ki distance (sadak se) aur seedhi distance alag; "paas" sadak wali distance se tay ho sakta.

```mermaid
flowchart LR
    X["Ek bada gola poore Wilson Garden ka:<br/>dono ko same pump, ek ke liye door"]:::bad
    U(["Arpan: SRV Agadi ke paas"]):::pill --> C["Uska cell +<br/>padosi cell"]:::pill
    C --> S["Unme ke pump,<br/>distance se sort"]:::card
    S --> O["Sabse paas wala<br/>(2 km)"]:::good
    X -.-> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 6. Hebbal underpass me net gaya (dost ko pehle se "seedha rehna")

Navigation chal rahi thi, Hebbal ke neeche lamba underpass aaya, 2-3 minute koi signal nahi. Us waqt phone aur server baat
nahi kar sakte, ye pakka. Par raasta shuru hote hi Google raasta aur uske aas-paas ke map tukde phone pe bhej chuka hota hai,
isliye screen khaali nahi hoti. Underpass me do cheezein jaati hain: NET (server se baat band) aur GPS (satellite ka signal chhat
ke neeche nahi aata). Sirf net jaaye aur GPS ho to guddi asli jagah pe hi chalti hai; GPS bhi gaya to aakhri speed + disha
(+ phone ke sensor) se andaze se aage. Jaise dost ko pehle bata do
"tunnel me net jaayega, seedha rehna"; jis tunnel me roz net jaata hai, uska chhota patch pehle hi phone me ho sakta hai. Bahar (B) aate
hi phone location bhejta hai, server wahin se aage ka raasta + ETA deta hai. Offline map chahiye ya nahi, ye FR me pehle hi saaf kar lete hain.

**Asli naam:** prefetch / cache (raasta + tile phone pe) · dead reckoning (GPS gaya to andaze se guddi) · reconnect + reroute.

```mermaid
flowchart LR
    S["Raasta shuru:<br/>raasta + aas-paas ke tukde phone pe"]:::pill --> T["Underpass: net gaya<br/>(server se baat band)"]:::bad
    T --> D["Phone khud: aakhri speed + disha<br/>se guddi seedha chale"]:::card
    D --> B["B pe net wapas:<br/>location bhejo"]:::card
    B --> R["Server: wahin se<br/>raasta + ETA"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 7. Bellandur me naya flyover, map me hai hi nahi (Google har jagah gaadi nahi bhejta)

Kal naya flyover khula; map me nahi, Maps logon ko neeche jam wali sadak pe dikha raha. Google har jagah apni gaadi nahi
bhejta: phones lagaataar coordinates bhejte hain, neeche gaadi ruki khadi, usi coordinate pe thoda upar
gaadi tez chal rahi. Pehle 30 min,
ab kuch log 15 min me pahunch gaye = kuch naya khula. Par ETA tabhi jab raasta graph me ho. Raat ko 2 gaadi = sirf shak;
pakka tab jab aur bahut log us line pe chalein, satellite ki tasveer dikhaye, ya apni gaadi jaake dekhe. Tab graph me naya
edge, phir us pe routing + ETA.

**Asli naam:** GPS traces (probe data) · map inference (traces se naya raasta) · candidate -> verify (bahut traces / satellite / Street View) -> naya edge.

**Ek aur jawab (Arpan, 12-Dec round), poore desh ki nayi sadkein:** Mongolia jaise desh me ek saath bahut saari nayi sadkein bani. Wahan 10-15 ki jagah 100-200 apni gaadiyan utaar do, saath me satellite ki tasveer. Itna saara naya raasta ek saath aayega, to peeche Kafka + workers: naya raasta bana ke dheere-dheere algorithm (graph) me daalte rahein.

```mermaid
flowchart LR
    P(["Phones: lagaataar<br/>coordinates"]):::pill --> N["Map me sadak nahi,<br/>phir bhi tez chal rahe"]:::bad
    N --> C["Shak: naya raasta?<br/>(2 gaadi kaafi nahi)"]:::card
    C --> V["Pakka karo: bahut log +<br/>satellite + apni gaadi"]:::card
    V --> E["Graph me naya edge"]:::good
    E --> R["Ab routing + ETA<br/>flyover se"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## 8. IPL ke baad 40,000 log ek saath, MG Road laal (dost ko phone: "doosra le")

Raat 11 baje Chinnaswamy se 40,000 log nikle, sabse tez MG Road (20 min) dikha, Cubbon Park 25 min. Sab MG Road gaye, 10
minute baad wahan laal, ETA 50 min. Jam Google ki galti nahi, Google ka kaam raasta dikhana; sab ek saath pahunchte bhi
nahi (koi tez, koi aaram se). Gaadiyan ruki to phones se turant pata: bahut saare phone ek jagah khade = laal. Jo abhi raaste
me hain unka ETA dobara, aur "X min faster" wala doosra raasta (Cubbon Park, 25 vs 50) dikhao; jo MG Road me ghus gaye wo U-turn le
ke nikal sakte hain. Jaise peeche aate dost ko phone: "is road pe jam, doosra le".

**Asli naam:** live traffic (phones ki speed) · dynamic rerouting + alternate route ("X min faster").

```mermaid
flowchart LR
    M["40,000 log, sab<br/>MG Road (20 min)"]:::pill --> J["MG Road laal<br/>ETA 50 min"]:::bad
    J --> P["Phones: bahut saare<br/>ek jagah khade"]:::card
    P --> E["Raaste walon ka<br/>ETA dobara"]:::card
    E --> A["Doosra raasta dikhao:<br/>Cubbon Park, X min faster"]:::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## Wrap

Shehar = graph (chauraha, sadak, wazan = waqt) -> seedha Dijkstra dheema, isliye pehle se shortcut, request pe sirf bade road
-> 2-3 raaste: pehla mehenga karo, phir dhoondho, ETA se sort -> tasveer = tile, S3 -> CDN -> laakhon phone ki live speed se
sadak ka wazan, laal / hara, ETA (+ pichhle hafton ka pattern) -> truck palta to fase phone se abhi wazan badlo -> 50 lakh
phone: cell me baanto, jam / highway pe kam bhejo, Kafka + worker -> metro wale chaal se alag -> galat mod pe aakhri point
se naya raasta -> paas ka pump: apna cell + padosi cell, distance se sort -> underpass me net gaya: raasta + tile
pehle se phone pe, guddi andaze se, net aate hi wahin se -> naya flyover: phones ke traces se shak, bahut traces /
satellite se pakka, tab graph me naya edge -> IPL ke baad bheed: jam phones se pakdo, raaste walon ka ETA
dobara + "X min faster" doosra raasta.

---

## Poora dhaancha ek nazar me

```mermaid
flowchart LR
    subgraph GS["GOOGLE KA SERVER (bahut saare, replica)<br/>andar algo"]
        RS["Route algo<br/>2-3 raaste, ETA se sort"]:::card
        G[("Graph + pehle se shortcut<br/>wazan = abhi ka waqt")]:::new
        RS --> G
    end
    A(["Arpan ka phone<br/>Whitefield<br/>(raasta + tile cache)"]):::pill -- "POST /route" --> LB["LB"]:::card
    LB --> RS
    RS -- "raaste + ETA,<br/>update hota rahe" --> A
    A -- "har kuch sec<br/>location + speed" --> K["Kafka<br/>(cell ke hisaab se)"]:::card
    K --> W["Worker: har sadak ki speed<br/>metro / jam alag + pattern"]:::card
    W -- "wazan badlo" --> G
    A -- "phone ki location" --> NR["Naya raasta pakdo: traces se shak,<br/>satellite / bahut log = pakka<br/>(naya desh, bahut saara = Kafka workers)"]:::card
    NR -- "naya edge" --> G
    S3[("S3: tile + area ka graph / shortcut")]:::card --> CDN["CDN"]:::card
    CDN -- "GET /tile/z/x/y<br/>+ offline area download" --> A
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef new fill:#f5c542,stroke:#c99a10,color:#000
    style GS fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

Notes (Arpan ke shabd) = [GOOGLE_MAPS_HAND_NOTES.md](GOOGLE_MAPS_HAND_NOTES.md)

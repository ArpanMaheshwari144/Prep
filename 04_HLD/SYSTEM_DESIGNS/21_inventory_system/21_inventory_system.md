# Inventory system: Arpan ki online dukaan, teen godown ki kahani

Arpan ki Flipkart jaisi online dukaan hai; Ravi, Priya uske grahak. Maal teen godown me pada hai (Delhi, Mumbai, Bangalore) aur ek main warehouse
Delhi me. Inventory system ka kaam bas ek: har pal sach batana ki kaunsa maal, kis godown me, kitna pada hai. Ye galat
hua to do nuksaan: jo maal hai hi nahi wo bik gaya (overselling, refund, grahak naraaz), ya maal pada-pada sad raha aur
system bol raha "0".

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

E-com se aaya: wahan "cart sirf list hai, ginti pay pe" aur "counter khaali to doosra counter" padha tha. Yahan wahi
ginti apne aap me poora system hai, saare godown ke saath.

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +---------------+       +---------------------+       +-------------------------------+
   |  User (app)   | ----> |  App server         | ----> |  DB: AWS RDS (Postgres jaisa) |
   |  India        |       |  (bahut saare)      |       |  asli ginti                   |
   +---------------+       +---------------------+       |  dekhna + ghatana ek atomic   |
                              |                           |  transaction me               |
                              | sirf daam / ginti         +-------------------------------+
                              | dekhne wale                   |                    |
                              v                               v                    v
                   +------------------------+        +----------------+    +-------------+
                   | Redis = bahar ka dabba |        |  DB replica    |    |  Delivery   |  (scope se bahar; poochhe to kadam 4b)
                   | (local cache bhi)      |        +----------------+    +-------------+
                   +------------------------+

   30-40 lakh DAU = itni baar DB pe

saath me:
  · order / Pay --> server --> DB: "1 kam karo sirf tab jab 1 ho" (ek hi kaam), sale me ginti 5 dabbon me baanti
  · dekhne wale 30-40 lakh = cache (Redis) se, asli jaanch Pay pe
  · har badlaav ledger me, raat ka chhotu milaye
  · return darwaze pe jaanch
  · 5 se kam to alert
  · pehle apna shehar, phir main warehouse

 1   Buy dabaya, battery khatam, pay nahi        ->  cart me hai, kharida nahi; ginti pay pe ghate (koi reserve nahi)
 1b  do log ek pal me aakhri iPhone              ->  "ek kam karo sirf tab jab 1 ho" (atomic conditional update)
 1c  pay ho gaya, parcel kal niklega             ->  pay pe hi ginti ghatao, Ravi ke naam ka thappa (allocated)
 1d  dono ne pay kiya, ek ko iPhone              ->  doosre godown se de do, nahi to cancel + refund; chhota store arrange kare
 2   sale, 50-60 hazaar Pay ek row pe, taala     ->  1000 ko 5 dabbe, har counter apna (sharded counter)
 2b  dabba 3 khaali, baaki me 150                ->  doosre dabbe pe mod do, out of stock tab jab sab 0
 2c  sab dabbe 0, ek cancel                      ->  stock me +1 (kisi dabbe ka nahi), jo pehle pay kare uska (restock)
 2d  sale me phone hi kam pad gaye               ->  pehle se zyada mangwao (forecast), khatam = out of stock
 3   rack pe 48, system me 50                    ->  har bill register me, raat ka chhotu milaye (stock ledger, reconciliation)
 4   Bangalore khaali, Delhi 50, Mumbai 10       ->  pehle apna shehar, phir main warehouse; Delhi / Mumbai se = FR (hub and spoke)
 4b  Delhi se Bangalore pahunchega kaise         ->  delivery alag system, inventory ke scope se bahar
 5   30-40 lakh sirf page dekh rahe              ->  banner / copy = cache (Redis), page pe thodi purani ginti chale
 5b  andar bik gaye, Nattu kaka ki parchi pe 3   ->  Bagha bhejo: ginti badli to parchi phaado (cache invalidation)
 5c  Bagha pahuncha nahi, Priya ne Pay dabaya    ->  faisla Jethalal ka: Pay pe andar pooch lo (DB atomic), parchi sirf dekhne ko
 6   return aate hi +1, tooti screen Priya ko    ->  jaanch darwaze pe, ginti sirf bechne layak ki, kharab alag (damaged)
 7   5 se kam, ab kya                            ->  grahak mat roko, saare godown ka jod; alert alag se (order nahi rukta), email / SMS
 7b  naya stock kab                              ->  jaldi aaye to order lo (backorder), der = out of stock; mangwana = purchase team
 7c  email server down                           ->  doosra email server + SMS (kai raaste, failover)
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

Inventory pe chala ke:
```
FR   maal aaya to ginti badhao · order pe ghatao · cancel / wapsi pe badhao (condition dekh ke)
     · kabhi bhi "kitne, kahan" + out of stock · kam ho to alert
NFR  S  sale ke din ek iPhone pe second me hazaaron "Pay", sab ek hi row pe
     C  ginti me galti nahi: pakka na ho to "abhi nahi", galat "haan" nahi · dekhna thoda purana chalega, ghatana ekdum sahi
     D  har badlaav ka hisaab
     CAP ka kuch nahi: stock hi khatam to availability ka matlab nahi
```

Pehle sawaal: return policy kya? (kadam 6) · dekhna kitna purana chalega, 1-2 second ya turant? (kadam 5)

```
Numbers product lakhon, godown kuch hi · aam din ek product pe second me 1-2 order
        · sale ke din ek iPhone pe second me hazaaron "Pay", sab ek hi row pe
```

**Faisla FR se:** Order ke waqt pakka na ho ki maal hai, to "abhi nahi" bolna
behtar, galat "haan" bolne se. Par product page pe "sirf 3 bache" thoda purana chalega, asli jaanch Pay pe.

**Arpan ne round me aise bola:** CAP ka sawaal nahi hai: ek hi hub hai; apne paas nahi to main warehouse se poochho,
wahan bhi nahi to out of stock.

```
API     GET  product id se   -> kaunsa product, kitne bache        (app me dikhao, out of stock dikhao)
        POST quantity        -> +2 kiya                            (cart, ginti nahi ghat-ti)
        POST pay             -> kitni quantity li, pay kar diya     (order pe ginti ghatao)
```

---

## 1. Battery khatam, payment hua hi nahi (ginti Pay pe, ek hi kaam me)

Ravi ne Delhi ke aakhri iPhone pe "Buy" dabaya, payment page pe pahunchte hi phone ki battery khatam. Payment hua nahi
matlab wo cheez uske cart me hi hai, kharidi nahi gayi. Cart me daalne ka matlab ye nahi ki product kharid liya; jab
tak pay nahi karoge, maal tumhara nahi. Isi waqt Arpan ne app khola, iPhone dabaya aur pay kar diya, to iPhone Arpan
ka. Ravi wapas aayega to use out of stock dikhega, jo hota bhi hai aur aam baat hai.

Aur ghatana ek hi kaam me: "ek kam karo, sirf tab jab kam se kam 1 ho". Pehle padhna, phir sochna, phir likhna alag
kaam kiye to do log ek saath "1 bacha hai" padh lenge aur ek iPhone do ko bik jaayega. Banking me "check aur update ek
saath" jaisa hi.

**Asli naam:** ginti payment pe ghate, Buy pe nahi (koi reserve nahi). Ghatana = atomic conditional update:
`UPDATE stock SET qty = qty - 1 WHERE product = X AND godown = Y AND qty >= 1`. Ek row badli to order pakka, zero row
badli to "out of stock".

*Asli company:* Shopify me ginti Redis me ghatti thi aur hisaab MySQL me, dono ek transaction me nahi, to ek cheez do ko bikne ka khatra. Fix: dono MySQL me, har piece ki apni row; ek row kisi ne pakdi ho to use chhod ke agli khaali row lo (`FOR UPDATE SKIP LOCKED`), line nahi lagti (2026). Padh: https://shopify.engineering/scaling-inventory-reservations

**Maan lo net dheema, Pay do baar dabaya, ginti do baar ghati (Arpan, 12-Dec):** "wahi key wali baat (idempotency key), payment me ho chuka": har Pay ke saath ek key, wahi key dobara aayi to reject, ginti ek hi baar ghate.

**Ek aur jawab (Arpan, round):** Ravi ne iPhone book kiya, to dekhna aur ghatana ek hi atomic transaction me hoga: ek ne dekha, atomic hua, khatam, ginti zero, aur sabko (cart me bhi) out of stock dikha; aisa nahi ki ek iPhone do logon ko chala jaaye. Cart me daalne se ginti kam nahi hoti: 10 iPhone pade hain, kisi ne cart me daal diye, to bhi wo abhi inventory me hi hain.

**Maan lo Ravi aur Arpan dono ne ek hi second me aakhri iPhone ka pay kar diya, Arpan jeeta, Ravi ka paisa kat chuka:**
ya to doosri inventory (Haryana, Punjab) se iPhone de do, Ravi ko to iPhone chahiye; kahin nahi hai to "stock khatam",
order cancel aur paise refund (bank ki timeline, 2-7 din). Amazon jaisi badi company seedha refund karti hai; chhota store
ya jise naam banana hai, wo kahin se arrange karke deta hai. Ravi ko nahi pata tha ek hi bacha tha.
**Asli naam:** doosre godown se sourcing, nahi to order cancel + refund (E-com wala), kaunsa = business rule.

**Ek aur kahani (pay ho gaya, parcel kal niklega):** inventory me ek iPhone, Ravi ne pay kar diya, parcel kal niklega.
Tab tak bhi wo kisi aur ke liye available nahi: pack karke Ravi ke naam ka thappa, inventory se ek hata do, sabko out
of stock. Dukaandaar paise le ke "kal le jaana" bole aur lalach me doosre ko bech de, na mila to dukaan ki saakh gayi.
**Asli naam:** ginti pay pe ghati, parcel ka intezaar nahi; thappa = order ke naam pe alag rakha maal (allocated).

### DB kaunsa: SQL ya NoSQL?

Data kya: product, godown, kitne, aur har badlaav ki entry (kab, kitna, kis order se). Kaam kya: ginti ghatana bina
galti ke, "ek kam karo sirf tab jab 1 ho" ek hi baari me, aur ledger + ginti ek saath likhna. Iske liye transaction aur
row lock chahiye, jo SQL ki taakat hai. Isliye Postgres / MySQL. Product page pe padhne ki bheed cache sambhalega
(kadam 5), DB pe nahi aayegi.

```mermaid
flowchart TB
    R["Ravi: Buy dabaya,<br/>battery khatam"]:::bad
    A["Arpan: Buy + Pay"]:::card
    subgraph DB["STOCK (SQL)"]
        Q[("Delhi iPhone: 1")]:::pill
    end
    OK["Arpan ka: ek kam karo<br/>sirf tab jab 1 ho (atomic)"]:::good
    OS["Ravi wapas aaya:<br/>out of stock"]:::card
    R -. "pay hua hi nahi,<br/>ginti nahi ghati" .-> Q
    A --> OK
    OK --> Q
    Q -.-> OS
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Sale, ek row pe 50-60 hazaar "Pay" (stock ko dabbon me baanto)

Diwali se pehle Delhi godown me 1000 naye iPhone aaye. Diwali sale, raat 12 baje, ek second me 50-60 hazaar log "Pay", sab ek hi row pe "ek kam karo". DB us
row pe taala laga ke ek-ek ko line me chalata hai, log 20 second se spinner dekh rahe. Ek counter pe lambi line lagi
hai aur itna saamaan hi nahi. To 1000 ko baant do, 5 line kar lo, har counter ka apna dabba: 200 ek jagah, 200 ek
jagah. Log apne dabbe se uthayenge. Sab ek hi dabbe se uthayenge to taala dobara ek hi jagah lag jaayega, isliye
alag-alag tukdon me baanto aur har counter apna dabba ghatata rahe.

**Asli naam:** ek row pe sab toot pade = hot row. Stock ko tukdon me baanto = bucketing / sharded counter (har tukda
alag row), taala ek row pe nahi lagta.

**Maan lo Ravi ki request dabba 3 pe gayi, wo khaali ho chuka, baaki dabbon me 150 pade:** out of stock tab dikhega
jab 1000 ke 1000 khatam, ek counter khatam hone pe nahi. Teesre counter pe ghee nahi bacha par baaki pe hai, to grahak
ko mana nahi karte; uski request khud doosre dabbe pe mod do. Grahak ko maal chahiye, use pata hi nahi wo kis dabbe me
hai.
**Asli naam:** khaali bucket -> request agle bucket pe, out of stock = saare bucket 0.

**Maan lo sab dabbe 0, "Out of stock", aur Ravi ne order cancel kiya, ek iPhone wapas:** dabbe sirf bheed baantne ko,
phone kisi dabbe ka nahi. Wapas aaya to stock me +1 (koi bhi dabba), "Out of stock" hata do, jo pehle pay kare uska.
**Asli naam:** restock / inventory release, ginti payment pe (koi reserve nahi).

**Maan lo phone kam pad gaye:** pehle se zyada mangwao, ya jitne hain utne, phir out of stock; cart = khareed nahi.
**Asli naam:** forecast stock, cart != reservation.

```mermaid
flowchart TB
    X["50-60 hazaar Pay,<br/>ek row pe taala"]:::bad
    subgraph BK["1000 IPHONE, 5 DABBE (bucketing)"]
        B1(["Dabba 1: 200<br/>(bucket)"]):::pill
        B2(["Dabba 2: 200<br/>(bucket)"]):::pill
        B3(["Dabba 3: khaali<br/>(bucket)"]):::card
        B5(["... Dabba 5: 200<br/>(bucket)"]):::pill
    end
    M["Dabba 3 khaali:<br/>request agle dabbe pe<br/>(bucket)"]:::good
    X --> B1
    X --> B2
    X --> B3
    X --> B5
    B3 --> M
    M --> B5
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Rack pe 48, system me 50 (register + raat ka chhotu)

Mahine ke ant me manager rack pe ginta hai: 48 iPhone. System bolta 50. "Ye 2 kab gaye, kis order me, ya kabhi aaye hi
nahi?" Aur hamare paas sirf ek number, kitne = 50. To jaise-jaise iPhone bikta jaaye, bill banta jaaye, register me
likhte jao: Ravi ne ek iPhone liya, bill ban gaya, usi waqt system me bhi chadha do. Raat ko dukaan pe chhotu chhod
jao: "ye aaj ke bill hain, dekh kisne kya kharida aur system me kitne bache." Phir bhi kabhi fark aaya to register me
sab likha hai: 2 iPhone bike par likhe nahi gaye, ya likha kuch aur gaya. Gadbad dono taraf ho sakti hai, isliye
register hi sach batayega.

**Asli naam:** register = stock ledger (har badlaav ki entry: kab, kitna, kis order se; ginti badalna aur ledger me
likhna ek hi transaction me), raat ka chhotu = reconciliation job (ledger, ginti aur rack ki ginti ka milaan).

```mermaid
flowchart TB
    S["Bikri / truck / wapsi"]:::card
    subgraph TX["EK HI TRANSACTION"]
        L[("Register: kab, kitna,<br/>kis order se (ledger)")]:::pill
        G[("Ginti: kitne")]:::pill
    end
    C(["Raat ka chhotu:<br/>register vs ginti vs rack<br/>(reconciliation job)"]):::good
    F["Fark mila: register se<br/>pata, gadbad kahan<br/>(stock ledger)"]:::card
    S --> L
    S --> G
    C --> L
    C --> G
    C --> F
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TX fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. Bangalore khaali, Delhi aur Mumbai me maal (pehle apna shehar, phir main warehouse)

Ravi Bangalore me iPhone order karta hai. Bangalore godown khaali, Delhi godown me 50, Mumbai godown me 10. Ek main warehouse hota
hai; maal asal me wahin se aata hai, phir chhote godown tak pahunchta hai. Pehle dekho Bangalore
me iPhone hai kya, hai to wahin se. Nahi to main warehouse dekho, wahan hai to wahan se utha ke Bangalore bhej do, Ravi
ko out of stock nahi dikhega. Mumbai ka iPhone Bangalore bhejna ya nahi, ye FR tay karega. FR bole "maal hai to order
poora karo", to Delhi ya Mumbai se bhejo. FR bole har shehar ka maal usi shehar ke liye, to main warehouse aur
Bangalore dono khaali hone pe out of stock dikha do, kyunki kal Mumbai me 10 log aaye to unke liye wahan maal rehna
chahiye.

**Asli naam:** main warehouse + shehar ke godown = hub and spoke, kahan se maal uthana = fulfilment / sourcing rule
(FR se tay: pehle paas wala godown, phir hub, phir doosra shehar sirf agar FR maange).

**Aur neeche (Delhi se Bangalore pahunchega kaise):** Maal Delhi se Bangalore kaise pahunchega, delivery ki baat yahan nahi karenge; delivery scope se bahar rakhte hain, kyunki ye design sirf inventory ka hai.
**Ek aur jawab (Arpan, 11-Dec):** Delivery koi badi cheez nahi jo na ho; scope se bahar isliye ki aam taur pe company delivery ke liye third party / alag delivery partner leti hai, wo unka kaam.

**Asli naam:** delivery / logistics = alag system, inventory design ke scope se bahar.

```mermaid
flowchart TB
    R["Ravi: Bangalore se order"]:::card
    BL[("Bangalore: khaali")]:::bad
    HUB[("Main warehouse Delhi<br/>(hub)")]:::pill
    MUM[("Mumbai: 10")]:::card
    OK["Hub se Bangalore bhejo"]:::good
    FR{{"FR: doosre shehar se?"}}:::pill
    R --> BL
    BL -- "khaali" --> HUB
    HUB --> OK
    HUB -. "hub bhi khaali" .-> FR
    FR -- "haan: Mumbai se bhejo" --> MUM
    FR -. "nahi: out of stock" .-> R
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

## 5. 30-40 lakh log sirf dekh rahe (bahar banner)

Agli sale (Republic Day) se ek din pehle iPhone ka page 30-40 lakh log khol rahe, "sirf X bache". Har page khulne pe DB se saare dabbon ka jod
nikal raha. Order koi nahi, sirf log dekh rahe, phir bhi DB pe bojh. Log bas daam / ginti pata karke chale jaate,
dukaan me bheed aur faltu ka drama. To ek banner pe chhapwa ke bahar taang do, padh ke nikal jao, andar mat aao;
kharidna ho tab andar aao. Ya chhotu ko baar-baar andar bhejne ki jagah chhotu ek baar copy pe sab likh ke de de, aur
copy saamne khol ke bata do. Chhotu aaram se ice cream kha raha, DB pe koi nahi ja raha.

**Asli naam:** banner / copy = cache (Redis): "kitne bache" ka jod cache me, har kuch second taaza. Page pe thodi
purani ginti chalti hai (NFR C), asli jaanch Pay pe DB me (kadam 1).

**Ek aur misaal (Arpan, round):** Koi garam cheez aayi, jaise iPhone launch hua: log bas daam dekhne aate hain (1.5 lakh ka hai) aur chale jaate hain, aur ek dukaan pe bheed badh gayi. To bahar ek dabba rakh do, ya iPhone ko alag dabbe me nikaal do, jisse dukaan me bheed na badhe. Wo dabba = Redis; use beech me kahin rakh lenge (local cache bhi), taaki DB ko baar-baar ye sab na dekhna pade.

**Ek aur kahani (Nattu kaka ki parchi, Bagha):** asli ginti dukaan ke andar. Nattu kaka bahar parchi le ke khade "stock
me 3"; andar Jethalal ke phone pe teeno bik gaye. Jethalal Bagha ko bhejta hai: Nattu kaka parchi phaad ke andar aa jaayein.
Bagha pahunche usse pehle Priya ne parchi dekh ke paise de diye? Faisla hamesha Jethalal ka: Nattu kaka ko pehle se
bola hai ki bechne se pehle ek baar andar poochh le "seth ji, iPhone hai?". Jawab "nahi" -> "sorry, khatam", parchi phaad
do, kisi ka galat iPhone book nahi.
**Asli naam:** parchi = cache (Redis), Bagha = ginti badalte hi cache theek karo (cache invalidation), "andar pooch lo"
= Pay pe asli jaanch DB me (kadam 1 ka atomic update); cache sirf dekhne ke liye.

```mermaid
flowchart TB
    U["30-40 lakh log: sirf dekh rahe"]:::card
    BN(["Bahar banner: sirf X bache<br/>(cache, Redis)"]):::pill
    PAY["Pay dabaya"]:::card
    DB[("Stock DB: asli jaanch")]:::good
    U --> BN
    PAY --> DB
    DB -. "kuch second me taaza jod<br/>ginti badli to turant theek (Bagha)" .-> BN
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

## 6. Return aate hi +1, tooti screen Priya ko bik gayi (jaanch darwaze pe)

Ravi ne iPhone return kiya, courier ne box godown pe chhoda, aate hi ginti +1. 10 minute me wahi iPhone Priya ko bika:
box khula, screen tooti. To jaanch wahin darwaze pe: delivery wale ko bol do jis haalat me gaya usi haalat me phone
chahiye. Phone khol ke dekho kaisa hai; kuch dikkat hai to return wahin reject. Inventory me maan lene ke baad nahi,
warna doosre user ko bik gaya to Priya naraaz. Badi company jhel le, chhoti company ke liye ye bahut badi dikkat. Ghee
ke dabbe jaisa: koi 2-3 ghante baad lautane aaya, seal khuli, thoda ghee nikla hua, to nahi lenge, use kisi ko bech
nahi sakte. Seal pack hai to lenge, nahi to nahi.

**Asli naam:** return pe doorstep quality check. Ginti sirf sellable stock me badhti hai, kharab maal alag slot me
(damaged stock), wo bikta nahi.

**Ek aur jawab (Arpan, round):** Return me toota-foota phone aaya to reject; theek hai to ginti 9 se 10.

```mermaid
flowchart TB
    R["Ravi ka return"]:::card
    QC{{"Darwaze pe jaanch:<br/>jis haalat me gaya, usi me?<br/>(doorstep QC)"}}:::pill
    S[("Bechne layak: +1<br/>(sellable)")]:::good
    D[("Kharab: alag slot,<br/>bikta nahi (damaged)")]:::bad
    R --> QC
    QC -- "theek" --> S
    QC -- "tooti / seal khuli" --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

## 7. 5 se kam (saari inventory dekho, alert kai raaston se, mangwana scope se bahar)

Delhi me iPhone 5 se neeche aa gaye. Iska matlab hamara kaam badh gaya, par grahak ko mat roko. Pehle saari inventory
dekho: Bangalore se order aaya to Bangalore, phir main warehouse. Maal hai to order chalta rahe, 5 hon ya 100 order.
Kitni inventory hai, ye FR me tay hota hai. 2-3 inventory hain to batao "is me khatam, doosri me dekh lo". Ek hi
inventory hai to usme sab jagah iPhone nahi bhar sakte, aur maal bhi chahiye; to 2-3 bache tab hi har jagah siren,
sabko alert. Alert kisi bhi raaste pahunche: email nahi to SMS, WhatsApp, ek email company nahi to doosri. Khatam ho
gaya to out of stock, aur alert "inventory khaali, jahan se deal karte ho wahan se deal karo". iPhone kahan se mangwana
hai, wo manager / purchase team tay karegi; is design ka kaam ginti sahi rakhna aur batana hai. Naya stock jaldi aa
raha ho to order lete raho, 1 mahina lagega to out of stock dikhao.

**Asli naam:** had pe alert = low stock / reorder point alert, alag se = async (order nahi rukta), kai
raaste = email, SMS, WhatsApp + backup provider. Saare godown ka jod = available to promise across warehouses (kitne
godown = FR). Maal mangwana = purchase / procurement system, scope se bahar. Jaldi aane wala maal = backorder, der =
out of stock (restock lead time, FR tay kare).

**Email down:** doosra email server, SMS bhi.
**Asli naam:** multi-channel alert (failover).

```mermaid
flowchart TB
    O["Order aaya: Delhi me 5 se kam"]:::card
    J{{"Saari inventory me hai?<br/>(apna shehar, main warehouse)"}}:::pill
    OK["Order chalta rahe,<br/>grahak nahi rukta"]:::good
    K(["Alag se khabar: low stock<br/>(async, order nahi rukta)"]):::pill
    AL["Alert kai raaston se:<br/>email, SMS, WhatsApp, siren"]:::good
    OS["Sab khaali: out of stock<br/>+ 'jahan se deal karte, wahan se'"]:::bad
    PT["Kahan se mangwana:<br/>purchase team (scope se bahar)"]:::card
    O --> J
    J -- "haan" --> OK
    J -- "nahi" --> OS
    O --> K
    K --> AL
    AL -.-> PT
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

## Wrap (2 minute me poora design)

Ginti Pay pe ghatti hai, ek hi kaam me ("ek kam karo sirf tab jab 1 ho"), SQL me. Sale ki bheed pe stock dabbon me
baanto, khaali dabba ho to agla dabba, out of stock tabhi jab sab khaali. Har badlaav register (ledger) me, raat ko
chhotu milaan kare. Maal pehle apne shehar se, phir main warehouse se, doosra shehar FR tay kare. Sirf dekhne walon ke
liye bahar banner (cache). Return ki jaanch darwaze pe, ginti sirf bechne layak maal ki. Kam stock pe saari inventory dekho, grahak
nahi rukta, alert kai raaston se; maal mangwana purchase team ka kaam.

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    O(["Order / Pay"]):::pill --> S["Server"]:::card
    S --> DB[("DB: 1 kam karo sirf tab jab 1 ho<br/>sale me 5 dabbe")]:::pill
    V(["30-40 lakh dekhne wale"]):::card --> C[("Cache (Redis)")]:::card
    DB --> LG["Ledger + raat ka chhotu milaye"]:::card
    DB --> AL(["5 se kam: alert ·<br/>pehle shehar, phir main warehouse"]):::good
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [INVENTORY_HAND_NOTES.md](INVENTORY_HAND_NOTES.md)

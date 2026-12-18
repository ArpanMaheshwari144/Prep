# Google Docs: Arpan aur Ravi ke "Trip plan" doc ki kahani

Arpan aur Ravi ek hi doc "Trip plan" pe saath likh rahe hain. Doc me hai `Goa jaayenge`. Kaam: dono ek saath likhein
to kisi ka likha gayab na ho, dono ki screen pe ek hi doc dikhe, aur "Saved" dikha to likha hua ude nahi (bas dabba aur
uski copy dono ek saath gire to aakhri kuch second, kadam 5).

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
   +----------------------+
   | User (Arpan / Ravi)  |
   | user ka local cache  |
   +----------------------+
              |  WebSocket (chat wala, likha to push)
              v
   +----------------------+
   |          LB          |
   +----------------------+
              |
              v
   +--------------------------------+
   | Google Docs server (+ replica) |
   | server ka cache, OT andar      |
   +--------------------------------+
              |
              v
   +----------------------+
   | Redis (parchi)       |
   | + replica            |
   +----------------------+
              |  batch me
              v
   +----------------------+   +----------------------+
   | Cassandra (likhai)   |   | Postgres (AWS RDS)   |
   | + replica            |   | user ki jaankari     |
   +----------------------+   +----------------------+

 1   Save pe poora text, Arpan ki line gayab       ->  poora text nahi, op bhejo (insert / delete + jagah)
 1b  "budget 20k" ka op dobara gaya                ->  op id dekh ke chhodo (idempotency); op ke saath version
 1c  Ravi ko dikh hi nahi raha, refresh pe bhi     ->  HTTP ek tarafa; WebSocket push, judte hi chhoote op (replay)
 2   laakhon save, har badlaav DB pe               ->  chhota register, kuch der baad batch me DB (buffer)
 2b  2 saal purana doc, 50 lakh op                 ->  har kuch hazaar op pe photo + baad ke op (snapshot)
 2c  DB kaunsa                                     ->  Cassandra: likhna pelam pel (leaderless), docId + version
 3   "Hum" aur "kal", kal galat jagah              ->  shabdon ko khiska do (OT)
 3b  Ravi ne B hataya, Arpan ne E joda             ->  E ek peeche khiskao, dono ka doc A E C D (OT)
 3c  "jo pehle aaya taala laga de"                 ->  phir sharing ka matlab nahi (locking nahi)
 3d  dono ne bilkul ek jagah (0) likha             ->  userId / timestamp se tie-break, dono ko same
 3e  OT ke alawa raasta                            ->  CRDT: har character ki id, merge kisi bhi order me same
 4   lakhon doc, do server, do shakal              ->  har doc ka ek maalik, ek version (owner server)
 4b  owner server kaun                             ->  docId se ring pe baanto (consistent hashing)
 4c  badlaav doosre server tak kaise               ->  Redis pub/sub saare WebSocket server pe (fan-out)
 4d  ek doc pe 1000 log                            ->  OT sirf editors ka, viewer bas sunte (broadcast)
 5   "Saved" dikhaya, DB se pehle server gira      ->  dabba + copy (Redis replica), copy likhe tab "Saved"
 5b  maalik server gira                            ->  standby owner, state Redis buffer + DB se
 5c  dabba + copy dono gire                        ->  disk pe bhi; phir bhi gire to kuch second chhoot
 5d  "Saved" se pehle Redis gira                   ->  bhejne wala op id se dobara bheje (1b wala niyam)
 5e  poore data center ki bijli gayi               ->  copy doosre shehar (multi-region)
 5f  Redis gira, thodi der kahan                   ->  server ke local me rakho, phir Redis me (temp local buffer)
 6   Ravi hataya, server pe purani permission      ->  sach SQL; sabko awaaz (pub/sub), har op pe haq dekho
 6b  Ravi offline likhta raha                      ->  popup "hata diya", aaj ka haq dekho, purane edits phenko
 7   server 7 ne awaaz suni hi nahi                ->  copy ne note kiya; wapas aake copy / SQL se theek (reconnect)
```

## FR / NFR / Numbers / API (interview me pehle 2 minute)

Google Docs pe chala ke (Arpan, 6-Dec):
```
FR   user doc pe likhe, wo save ho aur doosre ko dikhe
     (Arpan aur Ravi ek doc pe: dono ka save, dono ke badlaav dikhein)
NFR  S  1 lakh log ek saath dhadadhad likhein to bhi chale
     C  sabka likha dikhe; same op do baar aaye to ek baar,
        sach me do baar likha to dono baar
     A  pehle A, phir C: US ka server gira to bhi Arpan India se likhta rahe
     L  turant (100 ms, 10 ms, jo bhi)
     D  "Saved" dikha to ude nahi (100% nahi: "Arpa" wala, kadam 5)
```

Pehle sawaal (notes se): comments, version history, formatting chahiye? ek doc pe kitne likhne wale (aam taur pe 2-3, max ~100)?

Notes se (pehle tay): likhna = AP (net gaya to bhi typing chale, baad me sync); permission = CP (jiska haq hata wo kabhi na likh paaye, kadam 6).

```
Numbers ~10 crore user, ~2.5 crore roz (Arpan)
        har character ek badlaav -> likhai bahut zyada: har character pe DB nahi
        likhai bahut: aandu-paandu DB nahi chalega -> likhai jhelne wala Cassandra (batch me)
        user ki jaankari Postgres (AWS RDS), wo consistent rehni chahiye
```

```
API     (likhai = WebSocket pe op aate-jaate: insert / delete; uske liye API nahi)
        POST  doc                     -> doc save karo (DB me)
        GET   doc/{docId}             -> doc nikaal ke lao (1-2 saal baad bhi koi khole)
        POST  doc/{docId}/permission  -> kisko haq (dena / chheenna); badla to Redis pub/sub
                                         se baaki server ko khabar
```

**API (Arpan, 6-Dec):** User ki nazar se socho: user kuch likhta hai, wo hamare server tak aata hai aur doosron tak jaata hai. Ye kaam WebSocket karta hai, wahan API nahi chahiye. API teen jagah chahiye: permission, doc ko DB me save karna, aur doc nikaal ke laana, kyunki 1-2 saal baad bhi koi doc kholega. Permission badli to Redis pub/sub se baaki ko khabar jaati hai.

**Asli naam:** likhai = WebSocket pe op stream; baaki = REST (doc save / get + permission).

**FR / NFR kahan se:** hawa se nahi aate. Upar ki dikkat chain dekh ke nikale (likhna = kadam 1, 3, 4 · turant = kadam 2 · Saved na ude = kadam 5 · haq = kadam 6).

---

## 1. Ravi ke Save ne Arpan ki line gayab ki (poora text nahi, operation bhejo)

Jo "Save" dabata hai, uska poora text server pe jaake purane ko hata deta hai. Maine upar "Goa jaayenge" likh ke Save
kiya, Ravi ne neeche "budget 20k" likh ke Save kiya, par Ravi ki screen pe purana text tha, to meri line gayab. Dono ka
text dikhao, kisi ko gayab kyun karna. Ye to last write wins wali situation ho gayi, aur Google Docs me last write wins
nahi chalne ka, warna Google Docs ka matlab hi khatam. Poora text bhejenge to overwrite hoga hi, to poora text mat
bhejo, operation bhejo: insert, delete, add. Ravi ne kuch kiya to uska operation aayega "is letter ke baad add kar do",
aur main use "Goa jaayenge" ke baad, ya neeche, ya beech me kahin, wahin laga dunga.

**Asli naam:** last write wins nahi = dono ka badlaav bache, poora text nahi, operation bhej do = operation (op:
insert / delete), is letter ke baad add kar do = op me jagah (position) + kis version pe dekh ke likha (baseVersion). Server se dono ki screen tak op
turant = WebSocket (dono taraf khula taar).

**Maan lo Ravi ka "budget 20k" wala op dobara chala gaya ("mil gaya" kho gaya):** Har op ki apni id: server pehle id dekhe, ye op lag chuka to dobara mat lagao. Doc me "budget 20k budget 20k" nahi.
**Asli naam:** idempotency key (wahi ID dobara aaye to chhodo).

**Misaal:** Jira comment / Atlassian me "abhi kuch change hua" bhi version number se.

**Maan lo Ravi ko dikh hi nahi raha:** HTTP ek tarafa, har baar refresh; WebSocket se turant push; toota to judte hi saare ek saath (WhatsApp jaisa).
**Asli naam:** version check, WebSocket push, reconnect pe missed ops.

**Ek aur misaal (Arpan, 6-Dec round):** Arpan Delhi me hai, Ravi Bangalore me: refresh nahi karna padega, WebSocket (chat wala) lagao, jaise hi likha, push.

```mermaid
flowchart TB
    X["Poora text bheja: Arpan ki line gayab<br/>(last write wins, nahi chalega)"]:::bad
    A["Arpan: Goa jaayenge"]:::card
    R["Ravi: budget 20k"]:::card
    subgraph OP["POORA TEXT NAHI, OPERATION BHEJO"]
        S(["insert / delete / add:<br/>is letter ke baad add kar do"]):::pill
    end
    D["Dono ka text dikhe"]:::good
    A --> S
    R --> S
    S --> D
    X -.-> S
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style OP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. Har chhota badlaav DB pe (chhota register, kuch der baad DB)

Hazaron-laakhon log dhadadhad save kar rahe, aur har chhota badlaav DB pe jaaye to kitna DB write karega, Cassandra ki
bhi haalat kharab ho jaayegi. Main hi Google Docs hoon: log baar-baar hata rahe, badal rahe, check kar rahe. To main apna ek
chhota register bana lunga, unki saari baatein usme likhta rahunga, phir kuch der baad DB me save kar dunga. Har write
pe DB query nahi maarunga, warna DB baith jaayega.

**Asli naam:** chhota register, saari baatein likhta rahunga = buffer (server ki apni memory, Redis kadam 5 me), kuch der baad DB me save = batch write
(Cassandra), har write pe DB query nahi = har character pe DB nahi. Cassandra kyun: op log me sirf aage jodna, padhna
hamesha "is doc ke op, version ke order se"; key `(docId, version)`; likhai bahut tez, machine jodo to data khud bat-ta;
join / transaction ki zarurat nahi, isliye Postgres nahi.

**Ek aur jawab (Arpan, 6-Dec round):** Har op seedha DB me nahi jaayega, duniya ka koi DB itna nahi sambhalega: pehle Redis me parchi pe likho, phir batch me DB me daalo, taaki DB ko saans mile; Redis gira to copy hai, server ka cache hai, replica hai.
**DB kaunsa (Arpan):** Docs me padhna kam, likhna pelam pel, har banda har character pe likh raha. Cassandra me leader
nahi, machine jodo to data apne aap bant jaata. Copy sirf padhai badhati, likhai ke liye tod ke baanto.

**Maan lo trip plan doc 2 saal purana, op log me 50 lakh op; Ravi ne aaj khola to kya server saare op shuru se lagayega:** Ye Banking ke master register wali baat hai: May wale ko 1 May ka balance chahiye to shuru se nahi jodte, master register se uthate hain. Waise hi har kuch hazaar op pe poore doc ki ek photo save kar lo. Ravi doc khole to sabse nayi photo uthao aur sirf uske baad ke thode op lagao. Doc turant khulega.
**Asli naam:** poore doc ki photo = snapshot, photo + baad ke op = snapshot + op log replay.

**Ek aur jawab (Arpan, 6-Dec round):** Ye banking operation jaisa hai. Doc dheere-dheere bada hota ja raha hai, to hum snapshot save karte jaayenge: DB me parat-dar-parat, step by step. Shuru me likha "aaj Manali jaayenge", phir dheere-dheere Chandigarh aaya, aur 6 mahine me poora doc ban gaya; 30 Nov ko doc yahan tha, 25 Dec ke baad yahan pahuncha. Snapshot 15 din pe ek, phir 20 din pe, 50 din pe; ya har mahine ki ek (Jan, Feb, Mar); jahan kaam kam tha wahan Apr-May ki ek, Aug-Sep ki ek, Oct-Nov-Dec ki ek. Jis din bhi koi doc khole, Google saare op ek saath dobara nahi karega; snapshot pehle se pada hai, wahi cheez wahin se de dega, saare op dobara karne ki zaroorat nahi.

**Ek aur misaal (Arpan, 6-Dec round):** meri library me ek aadmi 2 saal se roz aata hai aur kitaab le jaata hai. Library ke afsar aaye aur poochha: "isne total kitni li?" To kya main unke saamne jodne baithunga? Nahi; main note karta gaya: Jan 30, Feb 40, Mar 10, Apr 1, May 4, Jun 15; 6 mahine baad sabka jod kar liya, 100. Jul se Dec 50; to saal ke 150. Agle saal Jan-Jun 50, Jul-Dec 50, yaani 100. 2-3 saal baad koi bhi poochhe, mere paas jod pehle se hai: turant 250.

**Asli naam:** parat = snapshot, sabse nayi photo + uske baad ke thode op (kadam 2b).

```mermaid
flowchart TB
    U["Lakhon log dhadadhad save"]:::card
    S["Main hi Google Docs hoon"]:::card
    subgraph CR["APNA CHHOTA REGISTER<br/>(buffer)"]
        B[("Saari baatein likhta rahunga<br/>(buffer, server ki memory)")]:::pill
    end
    D[("Kuch der baad DB me save<br/>(Cassandra, batch)")]:::good
    X["Har write pe DB query:<br/>DB baith jaayega"]:::bad
    U --> S
    S --> B
    B -- "kuch der baad" --> D
    S -.-> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. Ek hi second me dono ne likha, Ravi ka "kal" galat jagah (shabd khiska do)

Doc me `Goa jaayenge`. Ek hi second me maine shuru me "Hum " joda, aur Ravi ne "Goa" ke baad (jagah 3) " kal" joda.
Server pe mera pehle pahuncha, phir Ravi ka "jagah 3" lagaya to ban gaya `Hum kal Goa jaayenge`, Ravi ka kal galat
jagah. Maine likha "Hum Goa jaayenge", usne likha "Goa kal jaayenge", to poora ban jaayega "Hum Goa kal jaayenge".
Uska kal galat jagah nahi aur hamara Hum bhi galat jagah nahi, humne shabdon ko khiska diya. Main yaad rakhun ki Arpan
ne Goa se pehle Hum likha tha, to wahan Hum likh dun; Ravi ne Goa ke baad kal likha tha, to "Hum Goa kal jaayenge".
Koi dikkat hi nahi.

**Asli naam:** shabdon ko khiska diya = OT (Operational Transformation), yaad rakhun kisne kahan likha = op ki jagah
pichhle op ke hisaab se aage (op jis version pe bana, uske baad lage op ke hisaab se position aage-peeche). Order
server tay karta, jo pehle pahuncha use agla version.

**Ek aur misaal (Arpan, 6-Dec round):** Office me sir ne doc khola, sab usme apne idea likh rahe hain, wahi OT hai. Ek line pe dono likhein to Arpan ka likha hatana nahi hai, warna sharing doc ka matlab hi khatam; hum Google Docs bankar soch rahe hain, user bankar nahi.

**Aur neeche (ek ne hataya, doosre ne usi pal joda, A B C D):** dono ke paas A B C D. Ravi ne B hataya, Arpan ne C se pehle E joda. Dono ke
document bilkul same laga do: B hat jaayega, B ki jagah E aake lag jaayega, dono ke paas A E C D, na kisi ka kuch khoya.
**Asli naam:** wahi OT (Ravi ka delete pehle laga, to Arpan ke E ki jagah ek peeche khiski).
```
             ARPAN (India)                       RAVI (US)

shuru        0  A                                0  A
             1  B                                1  B
             2  C                                2  C
             3  D                                3  D

apna kaam    insert(2, E) = C se pehle E         delete(1) = B hatao

             0  A                                0  A
             1  B                                1  C
             2  E                                2  D
             3  C
             4  D

doosre ka    Ravi ka delete(1) aaya:             Arpan ka insert(2, E) aaya, bina OT:
aaya         0  A                                0  A
             1  E                                1  C
             2  C                                2  E   <- GALAT, E ko C se pehle aana tha
             3  D                                3  D

OT ke saath                                      delete jagah 1 pe hua, insert jagah 2 pe (usse aage),
                                                 to insert ek peeche khiska do = insert(1, E)
                                                 0  A
                                                 1  E
                                                 2  C
                                                 3  D   <- dono ke paas A E C D
```

**Maan lo dono ne 0 pe likha:** tie-break user id + timestamp, dono ko same. **OT ke alawa:** CRDT, har character ki id,
merge commutative, central transform nahi. **Asli naam:** deterministic tie-break, CRDT.

*Asli company:* Figma ne OT nahi liya (unke kaam ke liye zyada complex): har doc ka apna server process, aur do log ek hi cheez badlein to jo server pe aakhri pahuncha wo jeeta, order server tay karta, timestamp nahi; par isse "AB" aur "BC" ka "ABC" nahi banta, isliye Docs jaise text me OT / CRDT hi chahiye (2019). Padh: https://www.figma.com/blog/how-figmas-multiplayer-technology-works/

```mermaid
flowchart TB
    A["Arpan: shuru me Hum"]:::card
    R["Ravi: Goa ke baad kal"]:::card
    subgraph KH["SHABDON KO KHISKA DIYA"]
        S(["Yaad rakhun kisne kahan likha<br/>(OT)"]):::pill
    end
    F["Hum Goa kal jaayenge:<br/>na kal galat jagah, na Hum"]:::good
    A --> S
    R --> S
    S --> F
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

```mermaid
flowchart TB
    S["Shuru, dono ke paas:<br/>A<br/>B<br/>C<br/>D"]:::card
    RD["Ravi: delete(1) = B hatao"]:::card
    AI["Arpan: insert(2, E) = C se pehle E"]:::card
    AS["Arpan ki screen, delete(1) ke baad:<br/>A<br/>E<br/>C<br/>D"]:::good
    RW["Ravi ki screen bina OT, insert(2) ke baad:<br/>A<br/>C<br/>E  galat jagah<br/>D"]:::bad
    subgraph OT["SHABDON KO KHISKA DIYA (OT)"]
        T(["delete jagah 1 pe, insert 2 pe:<br/>insert ek peeche, insert(1, E)"]):::pill
    end
    RR["Ravi ki screen OT ke saath:<br/>A<br/>E<br/>C<br/>D<br/>(dono same)"]:::good
    S --> RD
    S --> AI
    AI --> AS
    RD -.-> RW
    RD --> T
    T --> RR
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style OT fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Maan lo koi bole: jo pehle aaya wo taala laga de, doosra ruke:** phir Google Docs ka matlab hi nahi, wo sharing
document hai. Taala lagaya to doosra bas dekhta rahega, jaise YouTube upload pe hi mana kar de. Tum likho, Docs apne
hisaab se aage-peeche karta.
**Asli naam:** locking (ek likhe, baaki ruke) mil ke likhne me nahi chalta; OT me sab ek saath, order server ka.


## 4. Do server, ek doc ki do shakal (har doc ka ek centralized maalik)

Lakhon doc, 100 server. Main server A se, Ravi server B se. Dono server apne-apne order me OT lagaate, to ek hi doc ki
do alag shakal. To ek centralized system bana do. Do ladke apne-apne server pe likh rahe, main Google Docs hoon: dono
ka likha mere tak aaya, main dono ka sentence padh ke sahi se likh dunga, "Hum Goa kal jaayenge", aur dono ki screen
pe wahi, ek hi version. Par sabka ek nahi hoga, har doc ke liye alag. Main aur Ravi ek doc pe to hum dono ka ek
centralized system; 100 log ek doc pe to un 100 ka ek; 1 lakh log to unka ek. Us centralized system ka koi na koi
maalik hoga, sab uske hisaab se chalega.

**Asli naam:** centralized system, ek hi version = ek jagah order aur OT, har doc ka alag centralized system, uska
maalik = har doc ka ek owner server (LB `docId` dekh ke ring pe owner chunta = consistent hashing, server jude / gire to sirf paas ke doc hilein, ek doc ke saare editor wahin).

*Asli company:* Cloudflare ne har Git repo ka apna ek maalik rakha (Durable Object, andar apna SQLite), jo ek waqt me ek hi likhai leta; ek branch pe do push ek saath aaye to ek jeeta, doosra saaf mana, alag lock service ki zaroorat nahi (2026). Padh: https://blog.cloudflare.com/scaling-artifacts-to-40-million-repos/

**Aur neeche (owner server kaun):** LB ne Arpan ko server 1 aur Ravi ko server 3 bheja to dikkat; ek doc ek server pe hona chahiye, doc id se ring pe baanto.
**Asli naam:** docId pe consistent hashing.

**Ek aur jawab (Arpan, 6-Dec round: Arpan India se, Ravi US se):** Maalik se mujhe itna lena-dena nahi; lena-dena bas isliye hai ki sab kaam maalik hi kar raha hai, par end me user ko sahi information dikhani hai. Arpan duniya ke kisi kone me hai, Ravi kisi aur kone me (India ho ya Pakistan, server 1 ho ya server Z); dono ko end me apna likha dikhna chahiye: Arpan ne ABC likha, Ravi ne DEF -> ABCDEF. Yahan edge server aate hain. Maan lo maalik US ka data center hai: Arpan ka op pehle uske edge server pe gaya, edge se US ke centre pe, wahan OT hua, phir wapas edge pe, aur Arpan ko; Ravi New York me ho ya Alaska me, same. Dono apne-apne centre pe OT karein to teri baat sahi, main ittefaq rakhta hoon; par agar dono centre hon (India ka, US ka) to wo aapas me baat bhi karenge: op merge honge, OT hoga, aur dono ko dikhega. Hum Google Docs ka server copy nahi kar rahe, design kar rahe hain; main tark de raha hoon ki "hum aise karenge". Isliye main dab nahi raha, mera jawab galat nahi hai.

**Asli naam:** edge = paas wala server (sirf jodne ki jagah), centre = owner; do centre ka milaan bhaari, isliye maalik jagah se nahi DOC se chuno (upar wala docId), phir milaan ki zaroorat nahi.

Aur neeche (Arpan Mumbai server pe, Ravi Delhi server pe, centralized kaise): pehle saare op apne paas jama karo (Redis,
abhi DB nahi). Arpan ne jagah 0 pe "ARPAN" likha, Ravi ne jagah 2 pe "RAVI". Dono op ek jagah aaye: pehle ARPAN, phir
Ravi jagah 2 pe, jahan "P" hai. Arpan ka kaat ke Ravi ka likhna, ya "AR" + "RAVI" likh ke "PAN" kho dena, dono galat. To
"P" ko khiska do, beech me poora "RAVI": "AR RAVI PAN". Jaise main Madhya Pradesh me beech me baitha, Ravi Delhi se, Arpan
Mumbai se; dono ka mere paas aaya, merge karke dono ko ek jaisa dikha diya. Upar se har likhne wale ki rang wali line
(cursor) bhi dikhti.
**Asli naam:** owner server pe OT (position khiskana), live cursor (presence).

**Ek aur jawab (Arpan, 6-Dec round: Arpan server 1 pe, Ravi server 7 pe, OT kaun kare?):** Wo kahin bhi kuch bhi likh sakte hain. Arpan ne ABC likha, Ravi ne usi waqt X. Ab Google Doc na server 1 ki sunega, na server 7 ki; hum apna operation lagayenge: ye saari request ek central server ke paas aayengi. Dono op centre me gaye: X position 0 pe insert -> XABC; phir Arpan ne C mitaya -> dono ko XAB.

**Aur neeche (Arpan, 6-Dec round: lakhon doc, sabka ek hi centre?):** Nahi, ek hi centre server nahi hoga; Google ke paas anek server hain. Arpan, Ravi, Priya hain; company ke 100 log hain; aur bhi log hain. Arpan-Ravi-Priya ka likha company ke 100 logon wale server pe kyun bhejoge? Unka alag dabba, alag maalik; un 100 ka alag maalik; baaki ka alag. 5 log India me, 5 US me, 5 EU me likh rahe hain; sabka ek hi server karoge to pata kaise padega kaun kya likh raha hai. Isliye bahut saare centre server chahiye, alag-alag operation maintain karne ke liye.

**Ek aur misaal (Arpan, 6-Dec round):** Google sabko ek tarazu pe nahi tol sakta. India ek dabba hai, usme bhi alag-alag dabbe hain, aur ek hisse ke bhi kai hisse; jaise Zomato me Whitefield ke andar bhi kai hisse hain, aur Uber H3 me ek shehar ke andar bahut saare hexagon.

**Asli naam:** centre = owner server (ek doc, ek maalik; kadam 4), alag-alag maalik = doc ke hisaab se baantna (kadam 4b).

**Maan lo 1000 log ek doc pe:** OT sirf editors ka, 900 viewer ho to bhi dikkat nahi. **Asli naam:** editors pe transform,
viewers ko fan-out.

**Aur neeche (badlaav doosre server tak kaise):** 50 lakh connection ek server nahi jhelta, LB ke peeche kai server. Main server 1 pe likh raha, Ravi server 2 pe padh raha, to server 1 badlaav Redis pub/sub pe daale, wo saare server pe bhej de.
**Asli naam:** WebSocket servers + Redis pub/sub fan-out.

```mermaid
flowchart TB
    A["Arpan (server A)"]:::card
    R["Ravi (server B)"]:::card
    subgraph CS["HAR DOC KA EK CENTRALIZED SYSTEM"]
        O(["Maalik: dono ka padh ke<br/>sahi se likhe (owner server)"]):::pill
    end
    V["Dono ki screen pe ek hi version"]:::good
    A --> O
    R --> O
    O --> V
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CS fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. "Saved" dikha, server gira, para uda (dabba aur uski copy)

Owner server ne 5 second ke badlaav register (apni memory) me jama kiye, mujhe "Saved" dikha diya. DB me likhne se
pehle server gira, aur mera poora para uda. To use ek chhoti memory me likh do. Chal maan le mere paas ek dabba hai, us
dabbe me saari information store kar raha. Kal wo dabba mar jaaye ya gir jaaye, to us dabbe ki ek aur copy bana dunga.
Ya main dabbe ko bolunga: ye meri information tu bhi store kar le. Kal mujhe kuch ho jaaye to tu hai, tujhe kuch ho
jaaye to main hoon.

**Aur neeche (maalik server gira, Arpan):** Maalik server gira to kaam rukega, isliye uski copy saath: main chhutti pe
jaun ya tabiyat kharab ho to thode din tu sambhal lena, tu meri copy hai. Aur doc DB me hai, naya server wahan se utha lega.
**Asli naam (maalik gira):** standby owner, state Redis buffer + DB se.

**Asli naam:** ek dabba, saari information store = Redis buffer, us dabbe ki ek aur copy = Redis ki copy (replica),
"Saved" tab jab copy ne bhi likh liya; mujhe kuch ho to tu hai = owner gira to naya owner usi copy se uthaaye. DB
(Cassandra) me batch waise hi.

**Maan lo dabba aur copy dono gir gaye, batch abhi DB me nahi gaya:** dabba memory ke saath apni disk pe bhi likhe, gire
to disk se wapas (Kafka jaisa, line disk pe). Phir bhi sab gira to kuch second ki lines chhoot sakti hain, user dobara
likh lega. Aisa sochenge to design hi nahi banega: poori consistency chahiye to 2 kyun, 500 copy rakho, aur 500 ka
paisa bhi do.
**Asli naam:** disk pe bhi = dabba (Redis) memory ke saath disk pe bhi likhe, kuch second chhoot = chhota data loss window, durability vs cost trade-off.

**Aur neeche ("Saved" se pehle Redis gira):** Saved se pehle Redis gira to bhi kho nahi jaata, bhejne wale ke paas op id hai, Redis aaye to wahi dobara bhej dega; dobara aaya to 1b wala niyam.
**Asli naam:** bina ack ke op dobara bhejo, op id se idempotency.

**Ek aur jawab (Arpan, 6-Dec round: "Saved" dikha, op centre pe tha, server gira):** Ye WhatsApp jaisa hai. Maine WhatsApp pe bheja aur server gir gaya, to kya message kho jaayega? Nahi. Kyun? Design me shuru me hi bola tha: user ka local cache, server ka cache. Aajkal app me itne cache hote hain; aaj koi bole data kho gaya, to main sehmat nahi. Arpan kuch likh raha to kya hum DB ya Redis ka wait karenge? Nahi; chupchaap ek parchi pe note kar lo, Arpan ko pata bhi nahi lagega. Ab server gire, bhatke, kuch bhi ho, parchi me sab likha hai; server wapas aaye to parchi se Redis, phir DB, khatam kahani. Par 100% guarantee koi nahi dega: "Arpan" likh raha hoon, "n" abhi parchi pe nahi aaya aur server gira, to "Arpa" reh jaayega, aisa hota bhi hai. Isliye consistency matter karti hai, par itni nahi; 100% ke liye 10 parchi lagani padengi, system bahut bada ho jaayega, sambhalna mushkil hoga. NFR me: consistency ki poori koshish, 100% nahi.

**Asli naam:** phone ki parchi = client ke pending ops (server ka haan aane tak), op id ke saath dobara; ek aur raasta, pehle wala = Redis + copy, op id se dobara (kadam 5, 5d).
**Isi pe ek aur raasta (thodi der local me):** Ya Redis gira to thodi der server ke local cache me rakh lo, phir Redis me daal do.
**Asli naam:** temporary local buffer.

```mermaid
flowchart TB
    O["Maalik gira: Saved dikha tha"]:::bad
    subgraph DC["EK DABBA + USKI COPY<br/>(Redis buffer + replica)"]
        B[("Dabba: saari information<br/>(Redis buffer)")]:::card
        C[("Copy: tu bhi store kar le,<br/>Saved iske baad (replica)")]:::pill
    end
    D[("DB (Cassandra, batch)")]:::card
    N["Mujhe kuch ho to tu hai:<br/>naya maalik copy se"]:::good
    O --> B
    B --> C
    B -- "batch" --> D
    N -.-> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style DC fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

**Maan lo poore data center ki bijli gayi, dabba aur copy dono ek hi jagah the:** ek jagah mat rakho. Arpan ka data
Mumbai me, copy Delhi ke data center me; Mumbai gaya to Delhi se.
**Asli naam:** multi-region replica (alag data center me copy).

## 6. Ravi hata, phir bhi 2 minute likhta raha (memory me note + tez bhaagne wala bachcha)

Main doc ka maalik, maine Ravi ko hata diya. Par Ravi ke server ke paas permission ki purani copy, "Ravi = editor", to
hatne ke baad bhi Ravi 2 minute likhta raha. To main apni memory me chhota note daal dunga: ye banda editor nahi, iska
koi bhi operation aaye, accept nahi karunga. Par Ravi alag server pe hai, to main ek parchi rakhunga "Ravi ab editor
nahi", aur wo parchi ek tez bhaagne wale bachche ko dunga: jahan bhi Ravi ki permission hai wahan sab ja aur bata de
"Ravi ab editor nahi". Ek centralized authority hai jo sab likh rahi. Usne mana kiya to chhota banda building ke bahar
khada hoke chilla de "suno, Ravi editor nahi", to Ravi jis bhi server pe ho, wahan se uska editor note hat chuka hoga.
Bahut se answer ho sakte, ek sahi answer nahi: Redis pub/sub bolo ya building ke bahar koi chilla de.

**Asli naam:** centralized authority = permission ka asli sach (SQL: kaun, kis doc pe, kya kar sakta), memory me note =
server pe permission cache + har op pe check (har character pe SQL nahi), iska operation accept nahi = op reject, tez bhaagne wala bachcha / building ke bahar chilla de = pub/sub invalidation (Redis pub/sub).

**Ek aur misaal (Arpan, 6-Dec round):** ek badi building hai, har floor pe log baithe hain. CEO building me aake ye nahi kahega "Ravi ko nikaal diya"; wo ek ladke ko bolega "chupchaap bol de, Ravi ko nikaala, ab building me na dikhe". Ladka har floor pe nahi jaayega, building bahut badi hai; uske paas do hi kaam hain: bahar khade hoke chilla de (thoda ajeeb lagega), ya neeche reception pe didi ko bole: "didi, Ravi ko nikaal diya, wo kahan baitha dekh lo, use hata do." Didi ko pata hai, wo jaake bol dengi "Ravi, tumhara khatam, yahan se niklo."

**Ek aur jawab (Arpan, 6-Dec round):** Ravi ka haq chheena: sach DB me hai, aur har server pe kaun baitha hai uski mapping hai; badi building me CEO ladke ko bolta hai, ladka har floor nahi ghoomta, reception wali didi ko bolta hai, didi Ravi ko bata deti hai, aur Ravi ka sab null.

**Maan lo Ravi hatne ke waqt offline tha:** laptop pe likhta raha, aadhe ghante baad net aaya aur saare edits ek saath aaye. Net aate hi
Ravi ko popup "tumhe owner ne hata diya". Server pe edit seedha nahi lagta, har edit pe dekho bhejne wale ke paas abhi edit ka haq hai ya nahi;
tha to merge, nahi to saare edits phenk do. Alag rakhna ho (Ravi baad me wapas mile) to wo FR ki baat, interviewer se poochh ke.
**Asli naam:** popup = permission revoked event, har edit pe haq = har op pe server-side permission check, phenk do = op reject, alag rakhna = rejected ops ka log (FR pe).


```mermaid
flowchart TB
    M["Arpan: Ravi ko hatao"]:::card
    subgraph CA["CENTRALIZED AUTHORITY"]
        Q[("Sab likh rahi: Ravi editor nahi<br/>(SQL)")]:::pill
    end
    P(["Tez bhaagne wala bachcha:<br/>building ke bahar chilla de<br/>(pub/sub)"]):::pill
    S1["Ravi ka server: note hata,<br/>op accept nahi"]:::bad
    S2["Baaki server: note hata"]:::good
    M --> Q
    Q --> P
    P --> S1
    P --> S2
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CA fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. Server 7 ne awaaz suni hi nahi (server ki copy note kar leti)

Ladka chillaya "Ravi editor nahi", par server 7 us pal restart / net se bahar tha, awaaz suni hi nahi. Pub/sub dobara
nahi chillata. Server 7 ki memory me abhi bhi "Ravi = editor", aur Ravi wahin se likh raha. Par server akela nahi,
uski copy saath khadi hai. Server bola tha: "main thodi der bahar ja raha, kuch bhi ho to note karke likh lena, wapas
aake tujhse dekh lunga, tu meri copy hai." Ladka chillaya "Ravi editor nahi", copy ne likh liya. Server wapas aaya:
"kya hua?" "Bas ek awaaz thi, Ravi editor nahi." Achha, to Ravi ki permission kaat do, khatam kahani.

**Asli naam:** server ki copy jo peeche note kare = standby / replica server bhi pub/sub sunta (pub/sub ek hi baar bolta, chhoote to khoya), wapas aake copy se
dekh lunga = reconnect pe chhoote hue badlaav copy (ya SQL) se le ke note theek, phir hi Ravi ka op maano.

```mermaid
flowchart TB
    P["Bachcha chillaya: Ravi editor nahi"]:::card
    S7["Server 7 bahar tha,<br/>awaaz nahi suni"]:::bad
    subgraph CP["SERVER KI COPY SAATH KHADI<br/>(standby / replica server)"]
        C(["Note karke likh liya:<br/>Ravi editor nahi (standby)"]):::pill
    end
    W["Wapas aaya: kya hua?<br/>Ravi ki permission kaat do"]:::good
    P --> C
    S7 --> W
    C --> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style CP fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    U(["Arpan / Ravi"]):::pill -- "WebSocket" --> O["Doc ka owner server<br/>ek doc = ek maalik, ek version"]:::pill
    O --> OT["Har badlaav = op,<br/>OT se sabka doc SAME"]:::card
    OT --> R[("Redis buffer + copy")]:::card
    R -- "batch" --> DB[("DB + snapshot")]:::card
    P["Permission badli"]:::card -- "pub/sub" --> O
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [DOCS_HAND_NOTES.md](DOCS_HAND_NOTES.md)

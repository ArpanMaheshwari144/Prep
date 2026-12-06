# Google Docs: hand notes (Arpan aur Ravi, "Trip plan" doc)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan aur Ravi ek hi doc "Trip plan" pe saath likh rahe hain. Doc me hai `Goa jaayenge`.

████████████████████████████████████████████████

## Ek nazar: dhaancha + dikkat chain

Round me sabse pehle ye, phir FR / NFR isi se.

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
 3e  OT ke alawa raasta                            ->  CRDT: har akshar ki id, merge kisi bhi kram me same
 4   lakhon doc, do server, do shakal              ->  har doc ka ek maalik, ek version (owner server)
 4b  owner server kaun                             ->  docId se ring pe baanto (consistent hashing)
 4c  badlaav doosre server tak kaise               ->  Redis pub/sub saare WebSocket server pe (fan-out)
 4d  ek doc pe 1000 log                            ->  OT sirf editors ka, viewer bas sunte (broadcast)
 5   "Saved" dikhaya, DB se pehle server gira      ->  dabba + copy (Redis replica), copy likhe tab "Saved" (WAIT)
 5b  maalik server gira                            ->  standby owner, state Redis buffer + DB se
 5c  dabba + copy dono gire                        ->  disk pe bhi (Redis AOF); phir bhi gire to kuch second chhoot
 5d  "Saved" se pehle Redis gira                   ->  bhejne wala op id se dobara bheje (1b wala niyam)
 5e  poore data center ki bijli gayi               ->  copy doosre shehar (multi-region)
 5f  Redis gira, thodi der kahan                   ->  server ke local me rakho, phir Redis me (temp local buffer)
 6   Ravi hataya, server pe purani permission      ->  sach SQL; sabko awaaz (pub/sub), har op pe haq dekho
 6b  Ravi offline likhta raha                      ->  popup "hata diya", aaj ka haq dekho, purane edits phenko
 7   server 7 ne awaaz suni hi nahi                ->  copy ne note kiya; wapas aake copy / SQL se theek (reconnect)
```

████████████████████████████████████████████████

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
        har akshar ek badlaav -> likhai bahut zyada: har akshar pe DB nahi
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

*Technical me:* likhai = WebSocket pe op stream; baaki = REST (doc save / get + permission).

**FR / NFR kahan se:** hawa se nahi aate. Upar ki dikkat chain dekh ke nikale (likhna = kadam 1, 3, 4 · turant = kadam 2 · Saved na ude = kadam 5 · haq = kadam 6).

**Arpan (round, naam pe):** "naam ke peeche mat bhaago, kahani se tolo; rata hua naam pakad ke atkunga to naya kuch bol hi nahi paunga."

&nbsp;


████████████████████████████████████████████████

**1. Jo "Save" dabata hai, uska poora text server pe jaake purane ko hata deta hai. Arpan ne upar "Goa jaayenge" likh ke Save kiya, Ravi ne neeche "budget 20k" likh ke Save kiya. Ravi ki screen pe purana text tha, to Arpan ki line gayab.**

**▸ Arpan ka jawab**

Dono ka text dikhao, kisi ko gayab kyun karna. Ye to last write wins wali situation ho rahi, Google Docs me last write wins nahi chalne ka, warna Google Docs ka matlab hi khatam.

Poora text nahi bhej sakte, poora bhejenge to overwrite ho jaayega. Operation bhej do: insert, delete, add. Maine likha "Goa jaayenge", Ravi ne kuch kiya to uska operation bhejenge: is letter ke baad add kar do.

Main Ravi ka operation laaunga: isne ye likha to "Goa jaayenge" ke baad budget likh dunga, ya neeche, ya beech me kahin. Google andar se kaise karta, wahan jaana bhi nahi chahta, main khud kaise karunga wo dekh raha.

*Technical me:* "last write wins nahi" = dono ka badlaav bache, "poora text nahi, operation bhej do: insert, delete" = operation (op) bhejna, "is letter ke baad add kar do" = op me jagah (position).

**▸ Maan lo Ravi ka "budget 20k" wala op dobara chala gaya ("mil gaya" kho gaya).**

**Arpan:** Har op ki apni id: server pehle id dekhe, ye op lag chuka to dobara mat lagao. Doc me "budget 20k budget 20k" nahi.

*Technical me:* idempotency key (wahi ID dobara aaye to chhodo).

**Arpan (misaal):** Har operation version number ke saath jaata, jaise Atlassian me: save karne jaate to mana kar deta "abhi yahan kuch change hua hai"; Jira comment me bhi kai baar comment save nahi hota, wo bhi version number se hota hai.

**▸ Maan lo Ravi ko Arpan ka likha dikh hi nahi raha, refresh pe bhi nahi**

**Arpan:** Hum HTTP use kar rahe the, HTTP ek tarafa hai, server Ravi ko khud nahi bhejega, har baar refresh karna padega. Peeche WebSocket laga dunga: change hua, turant push, two-way. WebSocket toota to jaise hi connection judega wo apne aap dekh lega aur turant push kar dega, same as WhatsApp: offline hue, online aaye to saare message ek saath.

*Technical me:* version number = har op ke saath version (Jira / Confluence me purane version pe mana; Docs me mana nahi, server transform karta, kadam 3), "HTTP ek tarafa" = request-response, "WebSocket two-way push", "judte hi chhoote ek saath" = reconnect pe missed ops replay (last version se aage).

**Ek aur misaal (Arpan, 6-Dec round):** Arpan Delhi me hai, Ravi Bangalore me: refresh nahi karna padega, WebSocket (chat wala) lagao, jaise hi likha, push.


████████████████████████████████████████████████

**2. Hazaron-laakhon log dhadadhad save kar rahe, har chhota badlaav DB pe jaaye to?**

**▸ Arpan ka jawab**

Sab save DB pe jaayenge kya, kitna DB write karega, Cassandra ki bhi haalat ho jaayegi. Main hi Google Docs hoon: wo baar-baar hata rahe, badal rahe, check kar rahe. To main apna ek chhota register bana lunga, unki saari baatein likhta rahunga, phir kuch der baad DB me save kar dunga. Har write pe DB query nahi maarunga, warna DB baith jaayega.

*Technical me:* "chhota register, saari baatein likhta rahunga" = buffer (server ki apni memory; gira to udega, isliye kadam 5 me Redis + copy), "kuch der baad DB me save" = batch write (Cassandra), "har write pe DB query nahi" = har akshar pe DB nahi.

**Ek aur jawab (Arpan, 6-Dec round):** Har op seedha DB me nahi jaayega, duniya ka koi DB itna nahi sambhalega: pehle Redis me parchi pe likho, phir batch me DB me daalo, taaki DB ko saans mile; Redis gira to copy hai, server ka cache hai, replica hai.

**▸ Maan lo trip plan doc 2 saal purana, op log me 50 lakh op; Ravi ne aaj khola to kya server saare op shuru se lagayega.**

**Arpan:** Ye Banking ke master register wali baat hai: May wale ko 1 May ka balance chahiye to shuru se nahi jodte, master register se uthate hain. Waise hi har kuch hazaar op pe poore doc ki ek photo save kar lo. Ravi doc khole to sabse nayi photo uthao aur sirf uske baad ke thode op lagao. Doc turant khulega.

*Technical me:* poore doc ki photo = snapshot, photo + baad ke op = snapshot + op log replay.

**Ek aur jawab (Arpan, 6-Dec round):** Ye banking operation jaisa hai. Doc dheere-dheere bada hota ja raha hai, to hum snapshot save karte jaayenge: DB me parat-dar-parat, step by step. Shuru me likha "aaj Manali jaayenge", phir dheere-dheere Chandigarh aaya, aur 6 mahine me poora doc ban gaya; 31 Nov ko doc yahan tha, 25 Dec ke baad yahan pahuncha. Snapshot 15 din pe ek, phir 20 din pe, 50 din pe; ya har mahine ki ek (Jan, Feb, Mar); jahan kaam kam tha wahan Apr-May ki ek, Aug-Sep ki ek, Oct-Nov-Dec ki ek. Jis din bhi koi doc khole, Google saare op ek saath dobara nahi karega; snapshot pehle se pada hai, wahi chiz wahin se de dega, saare op dobara karne ki zaroorat nahi.

**Ek aur misaal (Arpan, 6-Dec round):** meri library me ek aadmi 2 saal se roz aata hai aur kitaab le jaata hai. Library ke afsar aaye aur poochha: "isne total kitni li?" To kya main unke saamne jodne baithunga? Nahi; main note karta gaya: Jan 30, Feb 40, Mar 10, Apr 1, May 4; 6 mahine baad sabka jod kar liya, 60. Aug se Dec 50; to saal ke 110. Agle saal Jan-Jun 50, Jul-Dec 50, yaani 100. 2-3 saal baad koi bhi poochhe, mere paas jod pehle se hai: turant 210.

*Technical me:* parat = snapshot, sabse nayi photo + uske baad ke thode op (kadam 2b; wahan ka "master register" wala jawab bhi Arpan ka).

**DB kaunsa:**

**Arpan:** Cassandra, kyunki Docs me padhna kam, likhna pelam pel, har banda har akshar pe likh raha. Cassandra me leader nahi, machine jodo to data apne aap bat jaata. Ek doc ke badlaav doc id ke neeche time ke kram me. Copy sirf padhai badhati, likhai ke liye tod ke baanto.

*Technical me:* partition key docId, clustering version, likhai bhaari, leaderless.


████████████████████████████████████████████████

**3. Doc me `Goa jaayenge`. Ek hi second me Arpan ne shuru me "Hum " joda, Ravi ne "Goa" ke baad (jagah 3) " kal" joda. Server pe Arpan ka pehle pahuncha, Ravi ka "jagah 3" lagaya to ban gaya `Hum kal Goa jaayenge`, Ravi ka kal galat jagah.**

**▸ Arpan ka jawab**

Maine likha "Hum Goa jaayenge", usne likha "Goa kal jaayenge", to poora ban jaayega "Hum Goa kal jaayenge". Uska kal galat jagah nahi aur hamara Hum bhi galat jagah nahi. Humne shabdon ko khiska diya. Main yaad rakhun ki Arpan ne Goa se pehle Hum likha tha, to wahan Hum likh dun; Ravi ne Goa ke baad kal likha tha, to "Hum Goa kal jaayenge". Koi dikkat hi nahi.

*Technical me:* "shabdon ko khiska diya" = OT (Operational Transformation), "yaad rakhun kisne kahan likha" = op ki jagah pichhle op ke hisaab se aage.

**Ek aur misaal (Arpan, 6-Dec round):** Office me sir ne doc khola, sab usme apne idea likh rahe hain, wahi OT hai. Ek line pe dono likhein to Arpan ka likha hatana nahi hai, warna sharing doc ka matlab hi khatam; hum Google Docs bankar soch rahe hain, user bankar nahi.

**▸ Neeche gaye (ek ne hataya, doosre ne usi pal joda): Arpan ke paas A B C D, Ravi ke paas bhi A B C D. Usi pal Ravi ne B hataya aur Arpan ne C se pehle naya hissa E joda.**

**Arpan:** Ravi ne B hataya, iska matlab Arpan ke paas bhi B hatega; Arpan ne E joda, to Ravi ke paas bhi aayega. Main hota to: achha, dono same document pe; ek ne B hataya, ek ne C ke upar E joda. To dono ke document bilkul same laga do: A E C D. Na kisi ka kuch khoya, na kisi ka. B to hat jaayega, aur B ki jagah E aake lag jaayega. Ravi ke document me A E C D, Arpan ke document me bhi A E C D, dono me same, koi dikkat wali baat nahi, aasaan hai.

*Technical me:* wahi OT: Ravi ka "B hatao" pehle laga, to Arpan ke E ki jagah ek peeche khisak gayi, dono jagah A E C D.
```
             ARPAN (US)                          RAVI (India)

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

**▸ Maan lo server ka ek banda bole: seedha hal hai, jo pehle likhne aaya wo doc pe taala laga de, doosra tab tak ruka rahe.**

**Arpan:** Phir Google Docs ka matlab hi nahi rahega; Google Docs ka matlab hi sharing document hai. Ek pe taala laga doge to saara matlab mitti paleet.

Wahi baat hogi ki YouTube pe video upload karne gaya aur YouTube ne pehle hi mana kar diya. Taala laga ke baith jaoge to doosra banda bas dekhta rahega, jo galat hai.

Google Docs me taala jaisa koi feature ho sakta hai, par usme hum nahi jaate, wo design ka part nahi. Tum likho, Google Docs apne hisaab se use aage-peeche karta hai.

*Technical me:* taala = locking (ek likhe, baaki ruke), mil ke likhne wale doc me nahi chalta; OT me sab ek saath likhte, kram server tay karta.

**▸ Maan lo dono ne bilkul ek hi jagah (0 pe) likha**

**Arpan:** Dono ko ek hi dikhega, "XY Hello" ya "YX Hello", deterministic tie-break: user id aur timestamp pe, dono ko same.

**▸ Maan lo pooche OT ke alawa raasta**

**Arpan:** CRDT doosra raasta: har character ki unique id aur position, merge kisi bhi kram me same (commutative), beech me central transform nahi. Implement nahi karna, bas samajhna aur bolna: CRDT bhi hai, OT bhi; humne OT explain kiya, CRDT aisa hi hai par thoda alag.

*Technical me:* same jagah = tie-break (userId / timestamp), CRDT = har akshar ki id, merge commutative, server pe transform nahi (offline ke liye achha).


████████████████████████████████████████████████

**4. Lakhon doc, 100 server. Arpan server A se, Ravi server B se. Dono server apne kram me OT lagaate, ek hi doc ki do alag shakal.**

**▸ Arpan ka jawab**

Ek centralized system bana do. Do ladke apne-apne server pe likh rahe, main Google Docs hoon: dono ka mere tak aaya, main dono ka sentence padh ke sahi se likh dunga, "Hum Goa kal jaayenge", aur dono ki screen pe wahi, ek hi version.
Par sabka ek nahi hoga: har doc ke liye alag. Main aur Ravi ek doc pe to hum dono ka ek centralized system. 100 log ek doc pe to un 100 ka ek, 1 lakh log to unka ek. Us centralized system ka koi na koi maalik hoga, uske hisaab se chalega.

Arpan (aur neeche: Arpan Mumbai server pe, Ravi Delhi server pe, centralized kaise): Pehle saare operation apne paas jama kar lunga, Redis me ya kahin bhi, abhi DB me nahi (DB baith jaayega).

Arpan ne index 0 pe "ARPAN" likha, Ravi ne index 2 pe "RAVI". Dono operation Google Docs ke andar ek jagah aayenge, wahan dekha jaayega: pehle ARPAN, phir Ravi index 2 pe, wahan "P" hai.

Noob sochega Arpan ka kaat ke Ravi ka overwrite kar do, ya "AR" + "RAVI" likh ke "PAN" kho do; dono galat, phir sharing doc ka matlab hi khatam. To "P" ko khiska do, beech me poora "RAVI" daal do: "AR RAVI PAN".

Jaise main Madhya Pradesh me beech me baitha hoon, Ravi Delhi se, Arpan Mumbai se likh rahe: dono ka mere paas aaya, merge karke poora sentence dono ko ek jaisa dikha dunga.

Upar se aajkal Docs me har likhne wale ki rang wali vertical line (cursor) dikhti hai, Jira me bhi.

*Technical me:* "centralized system, ek hi version" = ek jagah kram aur OT, "har doc ka alag centralized system, uska maalik" = har doc ka ek owner server.

**Ek aur jawab (Arpan, 6-Dec round: Arpan server 1 pe, Ravi server 7 pe, OT kaun kare?):** Wo kahin bhi kuch bhi likh sakte hain. Arpan ne ABC likha, Ravi ne usi waqt X. Ab Google Doc na server 1 ki sunega, na server 7 ki; hum apna operation lagayenge: ye saari request ek central server ke paas aayengi. Google Docs ki andar ki bhasha me use kya bolte hain, usse hume lena-dena nahi; naam pata ho to notes me jod denge. Ho sakta hai Google Ravi ka op Arpan ke server pe push kare, ya Arpan ka Ravi ke server pe; andar ka design unka hai, main Google ke andar nahi gaya. Dono op centre me gaye: X position 0 pe insert -> XABC; phir Arpan ne C mitaya -> dono ko XAB.

**Aur neeche (Arpan, 6-Dec round: lakhon doc, sabka ek hi centre?):** Nahi, ek hi centre server nahi hoga; Google ke paas anek server hain. Arpan, Ravi, Priya hain; company ke 100 log hain; aur bhi log hain. Arpan-Ravi-Priya ka likha company ke 100 logon wale server pe kyun bhejoge? Unka alag dabba, alag maalik; un 100 ka alag maalik; baaki ka alag. 5 log India me, 5 US me, 5 EU me likh rahe hain; sabka ek hi server karoge to pata kaise padega kaun kya likh raha hai. Isliye bahut saare centre server chahiye, alag-alag operation maintain karne ke liye.

**Ek aur misaal (Arpan, 6-Dec round):** Google sabko ek tarazu pe nahi tol sakta. India ek dabba hai, usme bhi alag-alag dabbe hain, aur ek hisse ke bhi kai hisse; jaise Zomato me Whitefield ke andar bhi kai hisse hain, aur Uber H3 me ek shehar ke andar bahut saare hexagon.

*Technical me:* centre = owner server (ek doc, ek maalik; kadam 4), alag-alag maalik = doc ke hisaab se baantna (kadam 4b).

**▸ Neeche gaye: owner server kaun**

**Arpan:** LB ne Arpan ko server 1 aur Ravi ko server 3 bheja to dikkat; ek doc ek server pe hona chahiye, doc id se ring pe baanto.

*Technical me:* docId pe consistent hashing.

**Ek aur jawab (Arpan, 6-Dec round: Arpan India se, Ravi US se):** Maalik se mujhe itna lena-dena nahi; lena-dena bas isliye hai ki sab kaam maalik hi kar raha hai, par end me user ko sahi information dikhani hai. Arpan duniya ke kisi kone me hai, Ravi kisi aur kone me (India ho ya Pakistan, server 1 ho ya server Z); dono ko end me apna likha dikhna chahiye: Arpan ne ABC likha, Ravi ne DEF -> ABCDEF. Mujhe itna pata hai ki Google ke data center zyadatar US me hain, to zyadatar op US me hote honge, par saare US me hi hote hain, ye bhi nahi keh sakta; yahan edge server aate hain. Maan lo maalik US ka data center hai: Arpan ka op pehle uske edge server pe gaya, edge se US ke centre pe, wahan OT hua, phir wapas edge pe, aur Arpan ko; Ravi New York me ho ya Alaska me, same. Agar dono centre hon (India ka, US ka) to wo aapas me baat bhi karenge: op merge honge, OT hoga, aur dono ko dikhega. Google andar kahan aur kaise OT karta hai, na tujhe pata na mujhe; hum Google Docs ka server copy nahi kar rahe, design kar rahe hain; main tark de raha hoon ki "hum aise karenge". Isliye main dab nahi raha, mera jawab galat nahi hai.

*Technical me:* edge = paas wala server (sirf jodne ki jagah), centre = owner; do centre ka milaan bhaari, isliye maalik jagah se nahi DOC se chuno (upar wala docId), phir milaan ki zaroorat nahi.

**▸ Neeche gaye: badlaav doosre server tak kaise**

**Arpan:** 50 lakh connection ek server nahi jhelta, LB ke peeche kai server. Main server 1 pe likh raha, Ravi server 2 pe padh raha, to server 1 badlaav Redis pub/sub pe daale, wo saare server pe bhej de.

*Technical me:* WebSocket servers + Redis pub/sub fan-out.

**▸ Maan lo ek doc pe 1000 log aa gaye**

**Arpan:** Editor owner pe hai, OT sirf likhne walon ka hai; viewer koi bhi ho, 900 viewer hain to bhi koi dikkat nahi.

*Technical me:* OT / transform sirf editors ke ops pe, viewers sirf broadcast sunte (fan-out), owner pe bojh likhne walon se.


████████████████████████████████████████████████

**5. Owner server ne 5 second ke badlaav register (apni memory) me jama kiye, Arpan ko "Saved" dikha diya. DB me likhne se pehle server gira, Arpan ka poora para uda.**

**▸ Arpan ka jawab**

Use ek chhoti memory me likh de. Chal maan le mere paas ek dabba hai, us dabbe me saari information store kar raha. Kal wo dabba mar jaaye ya gir jaaye, to us dabbe ki ek aur copy bana dunga. Ya main dabbe ko bolunga: ye meri information tu bhi store kar le. Kal mujhe kuch ho jaaye to tu hai, tujhe kuch ho jaaye to main hoon.

*Technical me:* "ek dabba, saari information store" = Redis buffer, "us dabbe ki ek aur copy" = Redis ki copy (replica), "Saved" tab jab copy ne bhi likh liya (Redis copy apne aap thodi der baad likhti; "copy ne bhi likh liya" pakka karne ke liye WAIT); "mujhe kuch ho to tu hai" = owner gira to naya owner usi copy se uthaaye. DB (Cassandra) me batch waise hi.

**▸ Neeche gaye: maalik server gira**

**Arpan:** Maalik server gira to kaam rukega, isliye uski copy saath: main chhutti pe jaun ya tabiyat kharab ho to thode din tu sambhal lena, tu meri copy hai. Aur doc DB me hai, naya server wahan se utha lega.

*Technical me:* standby owner, state Redis buffer + DB se.

**▸ Maan lo dabba aur uski copy dono gir gaye, system restart, batch abhi DB me nahi gaya tha?**

**Arpan:** Dabba apni disk pe bhi likh de, memory me bhi aur disk pe bhi; gire to disk se wapas aa jaayega, jaise Kafka me line disk pe rehti. Phir bhi sab gira diya to haan, kuch second ki lines chhoot sakti hain, user dobara likh lega. Aisa sochenge to design hi nahi banega: poori consistency chahiye to 2 kyun, 500 copy rakho, aur 500 ka paisa bhi do. Interviewer dekhna chahta hai main sochta kaise hoon, har copy girana design nahi.

*Technical me:* "disk pe bhi likh de" = Redis AOF (persistence), "kuch second chhoot sakti" = chhota data loss window, trade-off: zyada durability = zyada copy / zyada paisa.

**▸ Neeche gaye: "Saved" se pehle Redis gira**

**Arpan:** Saved se pehle Redis gira to bhi kho nahi jaata, bhejne wale ke paas op id hai, Redis aaye to wahi dobara bhej dega; dobara aaya to 1b wala niyam.

*Technical me:* bina ack ke op dobara bhejo, op id se idempotency.

**Ek aur jawab (Arpan, 6-Dec round: "Saved" dikha, op centre pe tha, server gira):** Ye WhatsApp jaisa hai. Maine WhatsApp pe bheja aur server gir gaya, to kya message kho jaayega? Nahi. Kyun? Design me shuru me hi bola tha: user ka local cache, server ka cache. Aajkal app me itne cache hote hain; aaj koi bole data kho gaya, to main sehmat nahi. Arpan kuch likh raha to kya hum DB ya Redis ka wait karenge? Nahi; chupchaap ek parchi pe note kar lo, Arpan ko pata bhi nahi lagega. Ab server gire, bhatke, kuch bhi ho, parchi me sab likha hai; server wapas aaye to parchi se Redis, phir DB, khatam kahani. Par 100% guarantee koi nahi dega: "Arpan" likh raha hoon, "n" abhi parchi pe nahi aaya aur server gira, to "Arpa" reh jaayega, aisa hota bhi hai. Isliye consistency matter karti hai, par itni nahi; 100% ke liye 10 parchi lagani padengi, system bahut bada ho jaayega, sambhalna mushkil hoga. NFR me: consistency ki poori koshish, 100% nahi.

*Technical me:* phone ki parchi = client ke pending ops (server ka haan aane tak), op id ke saath dobara; ek aur raasta, pehle wala = Redis + copy, op id se dobara (kadam 5, 5d).

**▸ Maan lo poore data center ki bijli gayi, Redis aur uski copy dono ek hi jagah the, dono gaye.**

**Arpan:** Ek jagah mat rakho. Main Google ka CEO hota to sochta: Mumbai ke data center me kabhi bijli ja sakti, to Arpan ka data Mumbai me, aur uski ek copy Delhi ke data center me. Mumbai gaya to copy Delhi se aa jaayegi, data safe. (Ye infra ka sawaal hai, aisa kam hi hota.)

*Technical me:* "copy doosre shehar me" = multi-region replica (alag data center me copy).

**▸ Arpan ka doosra jawab (thodi der local me)**

**Arpan:** Ya Redis gira to thodi der server ke local cache me rakh lo, phir Redis me daal do.

*Technical me:* temporary local buffer.


████████████████████████████████████████████████

**6. Arpan doc ka maalik, usne Ravi ko hata diya. Par Ravi ke server ke paas permission ki purani copy, "Ravi = editor". Hatne ke baad bhi Ravi 2 minute likhta raha.**

**▸ Arpan ka jawab**

Main apni memory me chhota note daal dunga: ye banda editor nahi, iska koi bhi operation aaye, accept nahi karunga.

Ravi alag server pe hai, to main ek parchi rakhunga "Ravi ab editor nahi", aur wo parchi ek tez bhaagne wale bachche ko dunga: jahan bhi Ravi ki permission hai wahan sab ja aur bata de "Ravi ab editor nahi".

Ek centralized authority hai jo sab likh rahi.

Us centralized authority ne (main bande ne) mana kar diya ki Ravi ab edit nahi, to chhota banda building ke bahar khada hoke chilla de "suno, Ravi editor nahi", to Ravi jis bhi server pe ho wahan se uska editor note hat chuka hoga.

Bahut se answer ho sakte, ek sahi answer nahi: Redis pub/sub bolo ya building ke bahar koi chilla de.

*Technical me:* parchi = Ravi editor nahi ki khabar (pub/sub) · "centralized authority" = permission ka asli sach (SQL), "iska operation accept nahi" = server pe permission check, "tez bhaagne wala bachcha, building ke bahar chilla de" = pub/sub invalidation.

**Ek aur misaal (Arpan, 6-Dec round):** ek badi building hai, har floor pe log baithe hain. CEO building me aake ye nahi kahega "Ravi ko nikaal diya"; wo ek ladke ko bolega "chupchaap bol de, Ravi ko nikaala, ab building me na dikhe". Ladka har floor pe nahi jaayega, building bahut badi hai; uske paas do hi kaam hain: bahar khade hoke chilla de (thoda ajeeb lagega), ya neeche reception pe didi ko bole: "didi, Ravi ko nikaal diya, wo kahan baitha dekh lo, use hata do." Didi ko pata hai, wo jaake bol dengi "Ravi, tumhara khatam, yahan se niklo."

**Ek aur jawab (Arpan, 6-Dec round):** Ravi ka haq chheena: sach DB me hai, aur har server pe kaun baitha hai uski mapping hai; badi building me CEO ladke ko bolta hai, ladka har floor nahi ghoomta, reception wali didi ko bolta hai, didi Ravi ko bata deti hai, aur Ravi ka sab null.

**▸ Maan lo Ravi hatne ke waqt offline tha, laptop pe likhta raha, aadhe ghante baad net aaya aur saare edits ek saath server pe aaye.**

**Arpan:** Net aate hi Ravi ko popup dikha do "tumhe owner ne hata diya, ab ye doc edit nahi kar sakte". Server pe edit seedha nahi lagta, har edit pe pehle dekho ye kaun bhej raha aur kya abhi uske paas edit ka haq hai. Haq tha to merge, nahi tha to uske saare edits phenk do. Chahe to kahin alag rakh lo (baad me Ravi wapas mile to), par wo FR ki baat hai, interviewer se poochh ke tay karo; yahan phenk rahe.

*Technical me:* popup = client ko permission revoked ka event, "har edit pe haq dekho" = har op pe server-side permission check (aaj ka haq, purana nahi), phenk do = op reject; alag rakhna = FR pe (rejected ops ka log / draft copy).


████████████████████████████████████████████████

**7. Ladka chillaya "Ravi editor nahi", par server 7 us pal restart / net se bahar tha, awaaz suni hi nahi. Pub/sub dobara nahi chillata. Server 7 ki memory me abhi bhi "Ravi = editor", aur Ravi wahin se likh raha.**

**▸ Arpan ka jawab**

Server akela nahi, uski copy saath khadi hai. Main thodi der bahar ja raha: "kuch bhi ho to note karke likh lena, wapas aake tujhse dekh lunga, tu meri copy hai." Ladka chillaya "Ravi editor nahi", copy ne likh liya. Main wapas aaya: "kya hua?" "Bas ek awaaz thi, Ravi editor nahi." Achha, to Ravi ki permission kaat do, khatam kahani.

*Technical me:* ladka = pub/sub · "server ki copy jo peeche note kare" = standby / replica server bhi pub/sub sunta, "wapas aake copy se dekh lunga" = reconnect pe chhoote hue badlaav copy (ya SQL) se le ke note theek, phir hi Ravi ka op maano.

&nbsp;

Poora design = [11_google_docs_collab.md](11_google_docs_collab.md)

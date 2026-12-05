# File upload: YouTube jaisa "peeche chal raha" ki kahani

Ek aam file-sharing app. Arpan 2 GB ki video, 10 GB ki file ya "Goa trip" folder daalta hai, aur Ravi ke saath
share karta hai. Kaam: user ko rukna na pade, badi file bhi bina hamare server ko dabaye pahunche, file kabhi na
khoye, aur ek ki file doosra kabhi na dekh paaye.

Har kadam = **kahani** (dikkat aur hal, bolne wali bhasha) -> **Asli naam** (interview me yahi shabd) -> tasveer
(kahani ka shabd, bracket me asli naam).

---

## Pehle poochho: kaunsa product? (yahi is design ki chaabi)

Har file upload app alag hai: koi scan karta, koi nahi, koi 10 GB ya folder leta hi nahi. Income tax ki site pe
chhoti PDF hai, folder nahi, par scan zaroori. Drive jaisi app me badi file bhi hai aur folder bhi. To design ek
kahani nahi, **tukde** hain: ek core jo har jagah lagta hai, aur "agar" wale tukde, jo product maange tabhi jodo.

```
CORE (har jagah)      1 peeche line + status · 2 seedha S3 · 3 receptionist ka token · 4 S3 khud bataye · 6 kiski hai + seedha download · 7 link ki umar
AGAR badi file        2 tukde (multipart) + adhoore ki safai
AGAR folder           5 tree hamare DB me
AGAR bahar ki file    1 me jaanch + 8 scan ki alag line, scan tak link band
```

Seedha S3 bhi core hai, kyunki 3, 4, 6 usi pe tike. Interview me FR pe hi poochh lo: file kitni badi, folder chahiye,
scan chahiye? Jo "haan" aaye wahi tukda bolo.

---

**Ek nazar: dhaancha + dikkat chain (round me sabse pehle ye, phir FR / NFR isi se):**
```
            +-----------+
            |   Phone   |
            +-----------+
              |      \  tukde seedha (presigned URL, multipart)
     JWT +    |       \
     naam /   v        v
     size  +------------------+     "Ravi ne rakh diya"        +----------------------+
           |  LB + server     | <----------------------------- | S3                   |
           |  (kai copy)      |  (locker ka banda = S3 event)  | temp jagah -> CLEAN  |
           |  chhota check,   |                                | pe asli jagah        |
           |  token de        |                                +----------------------+
           +------------------+                                           ^
              |            |                                              |
              v            v                                              |
        +-----------+  +--------------------+                             |
        | Postgres  |  | Kafka -> worker    | ----------- scan -----------+
        | (RDS)     |  | (scan, CLEAN tak   |
        | metadata, |  |  link band)        |
        | status,   |  +--------------------+
        | hash, har |
        | user ki   |     download: server haq dekhe -> chhoti umar ka link -> S3 se seedha phone pe
        | parchi    |     sync job: DB vs S3 milao, bina parchi wali file S3 se hatao
        +-----------+

 1   server khud sab kare, 10 min spinner  ->  chai pi aao: line (Kafka + worker), status DB; magic bytes + scan
 1b  bheed badhi, kahan tootega            ->  LB + server; DB pe cache + index pehle, shard aakhri (mehnga)
 2   2 TB hamare server se, net gaya       ->  seedha S3, tukdon me, sirf baaki dobara; safai (multipart, lifecycle)
 3   S3 kaise maane ye hamara user         ->  receptionist JWT dekh ke token de (presigned URL); size had
 3b  10 GB upload, token beech me khatam   ->  har tukde ka apna token (presigned per part)
 3c  scan upload ke baad hi? pehle kyun nahi ->  token se pehle chhota check (naam / type / size / quota); asli scan S3 ki temp jagah pe, CLEAN pe asli
 4   file S3 me aayi, server ko pata nahi  ->  S3 bataye "aa gayi" -> DB status + Kafka me scan (event notification)
 4b  UPLOADED likha, scan se pehle gira    ->  UPLOADED ke saath vasiyat (outbox = DB table, + relay)
 4c  S3 ne "aa gayi" do baar / ulta        ->  parchi + apna thappa (idempotency, sequencer / version)
 4d  user har 2-3 sec status poochhe       ->  status Redis me, validate pe update + TTL (write-through); read replica
 4e  worker gira, VALIDATING pe atki       ->  UPLOADING purana to hatao, VALIDATING dobara try (sweeper, retry job)
 4f  DB kaunsa                             ->  file S3 me; metadata + status SQL (RDS Postgres), NoSQL ki zaroorat nahi
 5   folder rename = 500 copy + delete     ->  tree jaisa, sirf parent badlo (parent_id)
 5b  folder delete, S3 me 500 photo        ->  DB me turant (soft delete), S3 baad me: event ya sync job (orphan cleanup)
 5c  folder ki jaanch, ek file fail        ->  ek child fail = poora folder fail (sab child ka AND)
 5d  ek saath 10 file aayi                 ->  copy badha ke baanto (kai worker), har file ka status (resume)
 6   1043 likha, Priya ka statement khula  ->  "Priya ko saath la", truck seedha ghar (owner check, S3 direct download)
 6b  CDN dabbe me Priya ka statement       ->  bina token CDN na de (CDN signed URL)
 6c  sirf link ki umar chhoti kaafi?       ->  nahi, pehle haq dekho tabhi token (authorization > expiry)
 7   link 200 logon ke WhatsApp group me   ->  umar chhoti: statement 1-2 min, baaki 5-6 (presigned expiry)
 7b  private file koi baant na de          ->  app pehle bata de "private hai" (share warning) + umar backup
 8   scan me 10 min baaki / virus nikla    ->  scan ki alag tez line (topic); CLEAN tak link band, virus = quarantine
 8b  bahar wala scanner 1 ghante se chup   ->  ruk ke dobara, phir insaan ko alert (retry + backoff, DLQ); link band
 8c  ek aur raasta: scanner pe nazar       ->  har 5-10 sec health check, 3 fail = dead, doosra scanner + alert
 8d  complete kabhi aaya hi nahi           ->  pehle temp jagah, pass pe asli; bekaar files lifecycle / sweeper hataye
 9   ek hi file lakhon baar, bill double   ->  file ke maal se number, register me ho to upload nahi (content hash, dedup)
 9b  S3 khud dedup kyun nahi karta         ->  S3 ka bill GB pe, uska fayda; dedup hamari zimmedari
 9c  Priya wahi meme, list me nahi dikha   ->  upload mat roko, uske naam row, purani file pe bhejo (cross-user dedup)
 9d  Ravi ne delete, Priya ka toota        ->  sirf Ravi ki row hatao, aakhri hataye tab S3 se (reference counting)
 9e  saare delete, file S3 me padi        ->  har kuch din sync job: DB vs S3 milao, bina parchi wali hatao (orphan cleanup)
```

**FR / NFR kahan se:** hawa se nahi aate. Upar ki dikkat chain dekh ke nikale; har FR / NFR line ke aage likha hai wo kis kadam ki dikkat se aayi.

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

File upload pe chala ke (Arpan, 5-Dec):
```
FR   file / folder upload (badi bhi) · status dekhna (upload chal raha / jaanch / taiyaar) · apni file download
     virus scan FR nahi: wo hamara kaam, peeche chalta
NFR  S  lakhon log ek saath upload karein to bhi chale
     C  ek file do baar na jaaye (wahi meme = S3 me ek hi copy)
     A  jaahir (upload band = app kisi kaam ka nahi)
     L  10 GB pe 2 ms nahi; bas status jaldi dikhe
     D  file khoye nahi (beech me net gaya to sirf baaki hissa)
```

Pehle sawaal (Arpan): folder chahiye? virus scan? file kitne GB tak (500-1000 GB to S3 ka bill bhi)?

```
Numbers 50 million user, 25 million roz, file 5-20 GB -> ye data hamare server / DB se nahi, seedha S3
        1000 log x 2 GB ek saath = 2 TB -> hamare server se guzarna hi nahi chahiye (kadam 2)
        status log baar-baar dekhte -> padhna zyada, likhna kam
```

---

## Round: Arpan ke shabd + API (dhaancha upar Ek nazar me)

**Round me Arpan (5-Dec):** Pehle scope: folder chahiye, virus scan chahiye, file kitne GB tak; 500-1000 GB to S3 ka bill bhi bhaari. FR user ki taraf se: file / folder upload, status dekhna. 50 million user, 25 million roz, 5-20 GB ki file: itna data apne DB me nahi, AWS ka S3 bucket; hum sirf metadata rakhenge (kiski file, PDF / exe / HTML, status, hash) ek SQL DB me, Postgres (AWS RDS). User pehle sign in kare, JWT; seedha S3 me koi nahi ghus sakta, bank me seedha manager ke cabin me nahi jaate. Server presigned URL de, file S3 me jaaye. User baitha nahi rahega: beech me Kafka, worker peeche kaam karein, user ko YouTube jaisa progress bar, "chai pi aao". 50 GB ki file ek saath nahi: multipart, 2-2 GB ke tukde; 35 GB pe net gaya to sirf aage ka. Scan: galat, secret ya copyright wali file ho to mana. Server ki kai copy. India ka app, CDN ki baat nahi.

*Technical me:* scope pehle (kadam "Pehle poochho") · file S3, metadata SQL (kadam 4f) · JWT + presigned URL (kadam 3) · Kafka + worker + status (kadam 1) · multipart (kadam 2) · scan (kadam 8) · LB + kai server (kadam 1b).

**▸ Maan lo phone ne token leke file seedha S3 me rakh di; server ko kaise pata ki poori aa gayi**

**Arpan:** Locker room (S3) me ek banda khada kar do, Ravi ke saath bhej do. Usne dekha locker khula, Ravi ne saamaan rakh diya, Ravi chala gaya. Wahan se awaaz maari: "madam ji, Ravi ne saamaan rakh diya, kaam shuru karo." Madam ne DB me status badla, file scan pe laga di.

*Technical me:* locker ka banda = S3 event notification -> DB status + Kafka me scan (kadam 4).

**▸ Maan lo scan me 10 minute baaki, Ravi ne dost ko link bhej diya; virus nikla to?**

**Arpan:** Bank me 20,000 jama karwaye: paise de diye, par khaate me tab dikhte jab peeche ka kaam poora ho, phir message aata. Waise hi link tab do jab saara kaam ho jaaye: scan ho gaya, DB me aa gaya, file theek; tab download karke kisi ko bhi bheje.

*Technical me:* status CLEAN tak download band (kadam 8).

**▸ Maan lo wahi meme 10 lakh log daal dein, S3 me 10 lakh copy, bill GB pe**

**Arpan:** 20 million copy ek hi meme ki rakhna bekaar. Ek copy rakho, sabko dikhao "upload ho gaya", sabki DB me parchi usi ek link ki taraf. User ko kya lena, use apna meme chahiye; Ravi, Amit, Priya jo bhi download kare, wahi ek copy de do.

*Technical me:* content hash + har user ki row jo ek S3 file ki taraf (cross-user dedup, kadam 9c).

**▸ Maan lo Ravi ne apna meme delete kiya**

**Arpan:** Sirf Ravi ki parchi DB se hatao, Ravi ko ab nahi dikhega. Priya, Preeti, Amit, Jaya, sabki pasand Nirma: unke liye file wahin rahe.

*Technical me:* sirf us user ki row (kadam 9d).

**▸ Maan lo saare 10 lakh ne delete kar diya, file S3 me padi, bill lag raha**

**Arpan:** S3 khud kuch nahi jaanta, wo bas dabba hai, use batana padta. Har 7-10-25 din me ek sync job (cron job): DB ki list dekho, S3 se milao; jis file ki DB me koi parchi nahi, S3 se hatao. Mall jaisa: 3-4 log ko list deke bhejo, maal milao, jo nahi hona chahiye wo hatao.

*Technical me:* sync job = orphan cleanup (ek aur raasta; pehle wala = reference counting, kadam 9d).

**▸ Arpan ka sawaal (5-Dec): scan upload ke baad hi? pehle thoda scan nahi kar sakte, third party pehle bata de?**

Saath me nikla: (1) token dene se pehle chhota check: phone naam / type / size batata, server wahi dekh ke turant mana kar de (had se badi, exe allowed nahi, quota khatam); sasta, par phone jhooth bol sakta, isliye akela kaafi nahi. (2) asli scan ke liye file S3 ki temporary jagah me; CLEAN aaya to asli jagah + link khule, virus nikla to wahin se hatao. Ye Arpan ka hi purana jawab (kadam 8: "pehle temporary jagah, pass ho tab asli"). Bahar ke scanner pe upload se PEHLE bhejna = 10 GB pehle uske server se guzre, wahi 2 TB wali dikkat.

*Technical me:* pre-upload validation (metadata / quota) + quarantine prefix, CLEAN pe promote.

```
API     POST   /files                -> fileId + presigned URL (tukdon ke); pehle naam / type / size check
        GET    /files/{id}/status    -> UPLOADING / SCANNING / CLEAN
        GET    /files/{id}/download  -> link sirf CLEAN pe, sirf maalik ko
        DELETE /files/{id}           -> sirf apni parchi hatao
```

---

## 1. [core] Server khud sab kar raha, Arpan 10 minute spinner dekh raha (peeche bhejo)

Arpan ne 2 GB ki video daali. Server file leta, virus scan karta, thumbnail banata, save karta, aur ye sab hone ke
baad "done" bolta. Arpan 10 minute spinner dekh raha, aur 1000 log aaye to jo sirf apni list khol rahe wo bhi atke.
YouTube kuch rokta nahi, bol deta "upload chal raha, chai pi aao". Matlab peeche kuch chal raha. Stadium jaisa: line
me lag jao, baaki main peeche karta rahunga. File lo, line me daalo, worker / consumer peeche kaam kare. Status apne DB me rakho,
user UI pe dekh le.

Aur jaanch: koi PDF bol ke exe na chadha de. To virus scan (bahar ki company ka) aur file ka chhota tukda dekh lo ki
sach me PDF / CSV hai.

**Asli naam:** line = Kafka + worker / consumer (async; Kafka me file nahi jaati, sirf file ki id / S3 ka pata, file S3 me), status = DB me file ki row ka status, chhota tukda = magic bytes,
scan = third party virus scan.

**Maan lo bheed badhi:** LB + zyada server, DB pe cache aur index pehle; shard last option, uski bahut cost.
**Asli naam:** horizontal scale, cache + index, shard aakhri.

```mermaid
flowchart TB
    A["Arpan: upload,<br/>10 minute spinner"]:::bad
    U["Server: file lo,<br/>upload chal raha, chai pi aao"]:::card
    subgraph SL["STADIUM JAISA: LINE ME LAG JAO"]
        K[("Line (Kafka)")]:::pill
        W(["Worker / consumer peeche: virus scan +<br/>chhota tukda dekho (magic bytes)"]):::pill
    end
    DB[("Status apne DB me,<br/>user UI pe dekh le")]:::good
    A --> U
    U --> K
    K --> W
    W --> DB
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 2. [core + agar badi file] 2 TB hamare server se guzar raha (seedha bada dabba + tukde)

Shaam ko 1000 log ek saath 2 GB daalte hain, 2 TB hamare server se guzar raha, network bhar gaya. Badi file apne
server se guzaro hi mat, seedha bade dabbe me daalo.

**Maan lo 10 GB ki file, 8 GB pe net gaya:** file ko tukdon me todo. 8 GB ke tukde pahunch chuke, sirf baaki 2 GB
dobara. Aur client ne dobara upload kiya hi nahi, to adhoore tukde S3 me pade rahenge aur paisa lagega. To thodi der baad S3 ki safai
unhe hata de.

**Asli naam:** bada dabba = S3, tukde = multipart upload (resume, sirf toota tukda dobara), safai = lifecycle rule
(adhoora multipart upload kuch din baad hatao).

```mermaid
flowchart TB
    X["1000 log x 2 GB:<br/>hamare server se 2 TB"]:::bad
    A["Arpan ka phone"]:::card
    subgraph BD["SEEDHA BADE DABBE ME<br/>(S3)"]
        S3[("S3: 10 GB ke tukde,<br/>8 GB pe net gaya to baaki 2 GB")]:::pill
    end
    C["Adhoore tukde: thodi der baad<br/>S3 ki safai (lifecycle)"]:::card
    X -.-> A
    A -- "apne server se nahi" --> S3
    S3 --> C
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BD fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 3. [core] S3 kaise maane ye hamara user hai (receptionist ka token)

Phone seedha S3 me daal raha, par S3 ko kaise pata ki ye hamara user hai? App me AWS ki chaabi rakhi to koi bhi
nikaal le. Bank jaisa: koi seedha manager ke cabin me nahi ghusta (cabin = S3). Pehle receptionist (hamara server)
JWT dekh ke tasalli kare, phir ladke ke haath me token de (token = presigned URL, sirf is file ke liye, thodi der
ka): "ye le, jab teri baari aaye to file de dena". 10 GB ka bora receptionist khud nahi uthata (file hamare server se
nahi guzarti, phone seedha S3 me daalta hai).

**Maan lo koi 10 GB ki faltu file daal raha:** size ki had lagao, ya badi faltu file pe paisa lo.

**Asli naam:** receptionist ka token = presigned URL (hamara server JWT dekh ke banata, chaabi phone ko kabhi nahi), had = size limit /
quota.

**Maan lo 10 GB ki file, upload 40 minute chal raha, aur receptionist ka token thodi der ka tha, beech me hi khatam ho gaya:** Token poori file ka ek nahi, har tukde ka apna. Kadam 2 me file tukdon me ja rahi hai, to har tukda bhejne se pehle receptionist se us tukde ka chhota token le lo. Beech me net gaya ya token ki umar khatam hui, to koi baat nahi: jo tukde pahunch gaye wo S3 me pade hain, bas baaki tukdon ke liye naya token maango aur wahin se aage badho. Is tarah token chhota bhi rehta hai (leak hua to nuksaan kam) aur bada upload bhi poora ho jaata hai.
**Asli naam:** har tukde ka token = har part ka alag presigned URL (multipart upload), resume pe naya token = sirf baaki parts ke liye naye URL.

```mermaid
flowchart TB
    A["Arpan ka phone<br/>(app me AWS chaabi nahi)"]:::card
    subgraph BK["BANK JAISA"]
        R(["Receptionist: JWT dekh ke tasalli<br/>(hamara server)"]):::pill
        T["Ladke ke haath token: sirf is file,<br/>thodi der (presigned URL)"]:::card
    end
    M[("Manager ka cabin<br/>(S3)")]:::good
    A --> R
    R --> T
    T -- "baari aaye to file de dena" --> M
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style BK fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 4. [core] File S3 me aa gayi, server ko pata hi nahi (S3 khud bataye)

File hamare server ke paas se guzri hi nahi, to server ko pata nahi chala ki upload kab poora hua. DB me "UPLOADING"
pada hai, scan shuru hi nahi hua. S3 ko bol do: "jab file aa jaaye, mujhe bata dena". Hum DB me mark kar denge aur
ladke ko bata denge. Poori nahi hui to wo dobara try karega.

**Asli naam:** S3 event notification (SQS ke raaste) -> hamara server DB me status UPLOADED + Kafka me scan ka kaam.

Ek aur misaal (Arpan, 5-Dec): locker room me ek banda khada, saamaan rakhte hi awaaz maare "madam ji, Ravi ne rakh diya".

**Maan lo DB me UPLOADED likha, Kafka me scan daalne se pehle server gira:** file atki, scan kabhi nahi. Wahi vasiyat:
UPLOADED ke saath hi "iska scan karwana hai" likh do, baad me koi utha ke Kafka me daal dega.
**Asli naam:** outbox (hamare DB ki table; status + scan ka kaam ek DB transaction me, server gire to bhi row bachi) + relay.

**Maan lo S3 ne "file aa gayi" do baar bataya, ya ulte kram me:** parchi rakho, is file ka kaam ho gaya to dobara aaya
chhod do; ulta aaya to dekho kaunsa naya, purana chhod do. (Resume v1 phir v2, event ulte: apna thappa lagao, pehli = current, doosri = updated; naam se nahi, thappe se; purana thappa baad me aaya to phenko.) S3 ka event kabhi do baar ya ulte
kram me aa sakta (AWS docs).
**Asli naam:** idempotency (file id + version pe ek hi baar), S3 event ka `sequencer` ya hamara version number = thappa (usi file ke liye, bada = baad wala).

**Maan lo user har 2-3 sec status poochhe:** status cache me, validate hote hi cache update (ya TTL). **Maan lo worker gira,
file VALIDATING pe atki:** sweeper job har minute, UPLOADING bahut der se nahi badla to adhoori hatao (VALIDATING atki = retry, neeche); S3 lifecycle rule adhoori files saaf.
**Asli naam:** status cache (write-through), sweeper job, S3 lifecycle rule.

**DB kaunsa:** file S3 me, DB me sirf metadata (naam, type, waqt, size, status); seedhi row, NoSQL ka point nahi -> SQL (RDS Postgres).
**Asli naam:** S3 + RDS Postgres (metadata / status).

**Aur neeche (status poochhne wale bahut):** Padhna zyada hai to DB ki read replica bhi laga sakte, Redis ke saath.
**Asli naam:** Redis + read replica.
**Isi pe ek aur raasta (atki files dobara try):** Status DB me hai, yahi uska fayda. Ek worker VALIDATING pe atki files nikaale, dekhe kaunsi fail hui, aur unhe dobara try kare, file hamesha atki na rahe.
**Asli naam:** atke VALIDATING (purana updated_at) pe retry job.

```mermaid
flowchart TB
    S3[("File S3 me aa gayi")]:::card
    subgraph SB["S3 KO BOL DO: AA JAAYE TO BATA DENA"]
        E(["S3 event"]):::pill
    end
    V[("DB: UPLOADED + vasiyat 'iska scan karwana hai'<br/>(outbox = DB ki table, ek transaction)")]:::pill
    R["Baad me koi utha ke<br/>Kafka me daal dega (relay)"]:::card
    P{"Parchi: do baar ya ulta aaya?<br/>ho gaya to chhodo<br/>(idempotency)"}:::card
    W["Scan shuru"]:::good
    S3 --> E
    E --> P
    P --> V
    V --> R
    R --> W
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style SB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 5. [agar folder] "Goa trip" folder, naam badla to 500 copy (tree hamare DB me)

Arpan ne "Goa trip" folder daala: Day1, Day2, kul 500 photo. S3 me folder hote hi nahi, bas lambe naam wali files.
Naam path me likha to rename = 500 copy + 500 delete. Isliye folder ka hisaab alag, apne server me: ek parent, baaki
uske child, tree jaisa (DSA wala tree: root, phir level 1, level 2). Naam badalna = sirf parent ka naam badlo, saare
bachche usi ke neeche. Parent bulaya to saari files saath; delete kiya to poora. S3 sirf files rakhe.

**Asli naam:** tree = DB me folders table (id, parent_id, name), file ki row me folder_id; S3 key file ki id se, naam se
nahi. Rename = ek row update.

**Maan lo folder delete kiya, DB me 500 file "deleted", par S3 me 500 photo padi, jagah aur paisa:** S3 se hatana
user ka kaam nahi. User ke saamne DB me turant hata do, S3 ka kaam peeche: ya delete pe ek event jaaye jo S3 se hata de,
ya baad me sync job DB aur S3 milaaye, jo DB me nahi wo S3 se hatao.
**Asli naam:** soft delete (DB me turant) + async delete (queue + worker) ya orphan cleanup / reconciliation job.

**Maan lo folder ki ek file fail:** parent + child tracking id; ek child fail to poora folder fail, sab pass to pass.

**Maan lo 10 file ek saath:** kai copy (worker) baant ke scan, dheere-dheere S3 ko; net gaya to status se kahan tak.
**Asli naam:** folder status = sab child ka AND, parallel workers, resume.

```mermaid
flowchart TB
    X["S3 me folder nahi: naam path me<br/>to rename = 500 copy + 500 delete"]:::bad
    subgraph TR["FOLDER KA TREE (APNE SERVER ME, DB)"]
        G(["Goa trip<br/>(parent)"]):::pill
        D1["Day1<br/>(child)"]:::card
        D2["Day2<br/>(child)"]:::card
    end
    F1["img1.jpg -> S3 key (id se)"]:::card
    F2["img2.jpg -> S3 key (id se)"]:::card
    OK["Naam badla = sirf parent ka naam"]:::good
    X -.-> G
    G --> D1
    G --> D2
    D1 --> F1
    D2 --> F2
    G --> OK
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TR fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 6. [core] Ravi ne 1043 likha, Priya ka statement khula (kiski hai? + truck seedha ghar)

Arpan ne Ravi ko `app.com/files/1042` bheja. Ravi ne 1043 likha aur Priya ka bank statement khul gaya, aur download
bhi hamare server se ja raha. Ravi asli member hai (JWT sahi), par Priya ki statement maange to "Priya ko saath la".
Server DB me dekhe file kiski hai, kisse share hui, tabhi link de, warna mana. Link me chhed-chhaad ki to link bekaar.
Aur download truck seedha ghar (S3 se seedha user ke phone pe), hamare bank me nahi aata (hamare server se data nahi
guzarta).

**Asli naam:** kiski hai = owner / share check (authorization, JWT sirf pehchaan batata, ijaazat DB batata), link bekaar = presigned download
URL (signature, badla to bekaar), truck seedha ghar = S3 se direct download.

**Maan lo download tez karne ko beech me CDN laga diya (Jaipur ka dabba), Priya ka statement wahan pada hai aur Ravi CDN wala URL khole:**
faisla phir bhi hamara server karega. S3 aur CDN sirf rakhte aur dete hain. Kamre ke bahar main khada hoon: file lene aaye to
pehle ID dikha, server dekhe file kiski hai, tabhi token de. Bina token ke CDN file nahi deta.
**Asli naam:** CDN pe bhi signed URL / signed cookie (hamara server sign kare, CDN signature jaanche, CloudFront signed URL).

**Aur neeche (sirf link ki umar chhoti karna kaafi nahi):** Sirf link ki umar chhoti karne se fayda nahi, Ravi ne thodi der bhi dekh li to cheez uske paas chali gayi; isliye pehle haq dekho, tabhi token.
**Asli naam:** expiry sirf leak ka nuksaan ghatata, asli rok = authorization.

```mermaid
flowchart TB
    R["Ravi: 1043 maanga<br/>(Priya ka statement)"]:::bad
    A["Arpan: apni file 1042"]:::card
    subgraph KH["KISKI HAI? KISSE SHARE HUI?"]
        U(["Server DB me dekhe"]):::pill
    end
    X["Priya ko saath la: mana"]:::bad
    L["Link: chhed-chhaad ki to bekaar<br/>(presigned download URL)"]:::card
    T["Truck seedha ghar:<br/>S3 se phone pe"]:::good
    R --> U
    A --> U
    U -- "Priya ki, Ravi ki nahi" --> X
    U -- "apni file" --> L
    L --> T
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style KH fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 7. [core] Ravi ne link 200 logon ke WhatsApp group me daala (link ki umar)

Ravi ne apna link 200 logon ke WhatsApp group me daal diya. To link ki umar chhoti rakho, file ke hisaab se: bank
statement jaisi 1-2 minute, baaki 5-6 minute. Umar hamara faisla, S3 ka nahi. User khud baante to wo uski
zimmedari, system pe har cheez nahi thop sakte.

**Asli naam:** umar = presigned URL expiry (file ki sensitivity pe: bank statement jaisi 1-2 minute, baaki 5-6 minute). Umar hamara faisla, S3 ka nahi.

**Aur neeche (app pehle hi bata de):** Private file ho to app bol de "ye private hai, link share mat karna"; phir bhi baante to chhoti umar sambhal legi.
**Asli naam:** share warning (UI) + expiry backup.

```mermaid
flowchart TB
    R["Ravi: link 200 logon ke<br/>WhatsApp group me"]:::bad
    subgraph LU["LINK KI UMAR CHHOTI (hamara faisla)"]
        B(["Bank statement: 1-2 minute"]):::pill
        O(["Baaki: 5-6 minute"]):::pill
    end
    X["Umar ke baad link bekaar"]:::good
    R --> B
    R --> O
    B --> X
    O --> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style LU fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 8. [agar bahar ki file] Scan baaki, Ravi ko download chahiye; virus nikla to (alag line + lo hi mat)

File S3 me aa gayi, scan me 10 minute baaki, aur Ravi download maang raha. Scan ki alag tez line, jaise SMS me OTP ki
(doctor line me nahi lagta): scan baaki kaam ke peeche nahi rukta. Scan poora hone tak link hi nahi; ho gaya to user
ko bata do. Paise ginne jaisa: andaze se "10,000" bata diya aur asal me 25,000 nikle to galat khabar phail gayi; pehle poora gino,
phir batao. Upload hote hi link manager ko chala gaya to bhi manager ko "file jaanch me hai, thoda ruko" dikhe, file nahi.

**Maan lo scan me virus nikla:** file lo hi mat, hata do aur user ko batao. Hum antivirus nahi, file system hain; mall aur airport ki security
jaisa, hum utna jaanchte jitna system ko chahiye (magic bytes + virus scan, poora antivirus nahi). Zaroori ho to
bahar wala (third party) pehle jaanche, phir hamare paas.

**Asli naam:** alag line = scan ka alag Kafka topic (Kafka me priority nahi hoti, isliye zaroori kaam ki alag line), link nahi = status CLEAN tak download band,
lo hi mat = INFECTED -> file hatao (quarantine / delete) + user ko batao.

**Maan lo bahar wala scanner 1 ghante se jawab hi nahi de raha, Ravi ki file "scan baaki" pe atki:** Ye wahi Notification wali company ki kahani hai. Scanner hamara nahi, bahar ka hai, to wo chup bhi ho sakta hai. Thodi der ruk ke dobara bhejo; do-teen baar bhi chup rahe to file ko dead letter queue me daal do aur insaan ko alert, investigate karo, taaki baaki files ki line na atke. Tab tak file "scan baaki" pe hi rahegi aur link band rahega, kyunki bina scan ke file kisi ko dena khatra hai. Ravi ko app pe dikhao "file jaanch me hai".
**Asli naam:** dobara try = retry with backoff, dead letter queue = DLQ + alert (scan wali tez line se alag), link band = CLEAN tak download nahi (fail-closed).

**Maan lo complete aaya hi nahi:** file pehle temporary jagah, pass ho tab asli jagah.
**Asli naam:** quarantine / temp prefix.

**Maan lo pooche scan upload ke baad hi kyun, pehle kyun nahi (Arpan ka sawaal, 5-Dec):** token dene se pehle chhota check: phone naam / type / size batata, server had se badi, exe ya quota khatam pe turant mana kar de. Sasta hai, par phone jhooth bol sakta, isliye asli scan file aane ke baad hi: file S3 ki temporary jagah me, CLEAN pe asli jagah + link. Bahar ke scanner pe upload se pehle bhejna = 10 GB pehle uske server se guzre, wahi 2 TB wali dikkat. Bank misaal (Arpan): paise jama kar diye, par khaate me tab dikhte jab peeche ka kaam poora ho.
**Asli naam:** pre-upload validation (metadata / quota) + quarantine prefix, CLEAN pe promote.

**Isi pe ek aur raasta (scanner pe health check):** Scanner pe health check lagao, jaise LB me karte the: har 5-10 second dekho wo theek hai ya nahi. Teen baar jawab nahi aaya to use dead maan lo aur doosre scanner pe bhejo, taaki ek scanner pe sab na tike. Scanner wali company ko alert bhejo, aur kyun gira wo logs (CloudWatch / Papertrail) se pata chalega.
**Asli naam:** health check + had (3 fail = dead), backup scanner, alert + logs.

```mermaid
flowchart TB
    S3[("File aayi")]:::card
    subgraph TL["SCAN KI ALAG TEZ LINE (jaise OTP)"]
        K(["Scan topic"]):::pill
        W["Virus scan"]:::card
    end
    OK["CLEAN: ab link milega,<br/>user ko bata do"]:::good
    X["Virus: file lo hi mat<br/>(hatao) + user ko batao"]:::bad
    S3 --> K
    K --> W
    W --> OK
    W --> X
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style TL fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## 9. S3 ka bill double, ek hi file lakhon baar (file ka number)

App ko 6 mahine ho gaye, S3 ka bill pichhle mahine se double. S3 me ek hi meme lakhon baar padi hai, Ravi ne apni shaadi
ki 2 GB video teen baar daali. S3 duplicate file khud nahi pakadta, ye kaam hamara design karega. Har file pe uske andar
ke maal se ek number chipka do (maan lo ABC123) aur mote register (DB) me rakh do. Wahi file dobara aaye to number dobara
nikalo; same file ka number same aata hai. Register me pehle se hai to upload hone hi mat do. Number kaun nikaale (phone
ya server), wo alag baat; design ko bas ek number chahiye jisse pata chale file pehle se hai ya nahi.

**Asli naam:** file ke maal se number = content hash (jaise SHA-256), register me milaan = deduplication.

**Maan lo Priya wahi viral meme daalti hai jo Ravi sabse pehle daal chuka, number register me mila, upload ruka, par Priya ki list me meme nahi:** Priya
alag user hai (alag login, alag userId), uska upload mana nahi. Pehle uske hisaab me dekho, usne ye file kabhi daali? Nahi.
Phir poore DB me: file pehle se hai. To Priya ko "upload ho gaya" dikhao, aur download pe usi purani meme pe bhej do.
**Asli naam:** hash + userId pe check, Priya ke naam nayi row jo purani S3 file ki taraf ishaara kare = reference /
pointer (ek file, kai maalik), cross-user dedup.

**Maan lo Ravi ne meme delete kiya, safai ne S3 se file hata di, Priya ka download toota:** har user ki apni row (ye Ravi
ka, ye Priya ka). Ravi delete kare to sirf Ravi ki row jaaye; pehle dekho file aur kisi ke naam bhi hai? Priya ke naam hai
to file rahe. Aakhri wala (Priya) bhi delete kare tab S3 se.
**Asli naam:** reference counting (kitne user is file ko pakde hain; ginti 0 tabhi S3 se safai).

**Ek aur raasta (Arpan, 5-Dec): saare delete kar dein, file S3 me padi:** S3 khud nahi jaanta, use batana padta. Har kuch din sync job: DB ki list S3 se milao, jiski koi parchi nahi wo S3 se hatao (mall me list leke maal milana).
**Asli naam:** orphan cleanup (sync / cron job).

---

**Maan lo S3 khud dedup kyun nahi karta:** S3 ka paisa GB pe, double rakhe to double bill, business model wahi.
**Asli naam:** S3 billing = GB-month.

```mermaid
flowchart TB
    X["Ek hi meme lakhon baar S3 me:<br/>bill double"]:::bad
    U["File aayi (Ravi / Priya)"]:::card
    subgraph NB["FILE KA NUMBER (maal se)"]
        H(["Number nikalo: ABC123<br/>(content hash)"]):::pill
        R[("Register: number + kiske naam<br/>(ginti kitne pakde)")]:::pill
    end
    N["Naya number: S3 me daalo"]:::good
    P["Pehle se hai: sirf uske naam nayi row,<br/>S3 me dobara nahi"]:::good
    D["Delete: sirf apni row; ginti 0 tabhi S3 se"]:::good
    X -.-> H
    U --> H
    H --> R
    R -- "nahi mila" --> N
    R -- "mila" --> P
    R --> D
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
    style NB fill:#141a29,stroke:#3a4a6b,color:#9fb3d9
```

## Wrap (30 second me poora design)

User ko server se token milta hai aur file seedha S3 me jaati hai, badi ho to tukdon me; adhoore tukde S3 ki safai
hatati hai. S3 khud batata hai ki file aa gayi, server DB me status likhta hai aur Kafka ki alag tez line pe scan
jaata hai. Scan CLEAN tak link nahi, virus nikla to file hatao. Folder ka tree hamare DB me, rename = ek row. Download
pe maalik / share check, phir chhoti umar ka link aur file S3 se seedha.

```
user ruke nahi       -> Kafka + worker / consumer, status DB me
server dabe nahi     -> presigned URL, seedha S3, multipart
file khoye nahi      -> S3 + S3 event (status atke nahi)
kachra na bache      -> lifecycle safai (adhoore tukde)
doosra na dekhe      -> owner / share check, chhota link, scan tak band
```

---

## Poora dhaancha ek nazar me

```mermaid
flowchart TB
    P(["Phone"]):::pill --> S["Hamara server<br/>JWT + naam / size check, token de"]:::card
    S --> DB[("DB: status, folder tree,<br/>kiski file")]:::card
    P -- "tukde seedha" --> S3[("S3")]:::pill
    S3 -- "file aa gayi (S3 event)" --> S
    S --> K["Line (Kafka)"]:::card --> SC["Scan worker<br/>CLEAN tak link band"]:::card
    S -- "haq dekhe, chhoti umar ka link" --> CDN(["S3 / CDN se seedha phone pe"]):::good
    SC -- "CLEAN: temp se asli jagah" --> S3
    SJ["Sync job: DB vs S3 milao,<br/>bina parchi wali hatao"]:::card -.-> S3
    linkStyle default stroke:#8fa3c7,stroke-width:2px
    classDef card fill:#1e2638,stroke:#3a4a6b,color:#e8ecf5
    classDef pill fill:#f5c542,stroke:#f5c542,color:#000
    classDef good fill:#2e7d4f,stroke:#3fbf6f,color:#fff
    classDef bad fill:#5c1f24,stroke:#e05561,color:#fff
```

---

Notes (Arpan ke shabd) = [FILE_UPLOAD_HAND_NOTES.md](FILE_UPLOAD_HAND_NOTES.md)

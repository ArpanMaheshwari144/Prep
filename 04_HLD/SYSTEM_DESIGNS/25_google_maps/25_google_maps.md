# 25 Google Maps (Whitefield se Wilson Garden ka raasta)

> Abhi padhai chal rahi hai (10-Dec). Kadam scene-mock ke baad yahan aayenge; hand notes = sach, ye file unse.

████████████████████████████████████████████████

## FR / NFR / Numbers / API

Google Maps pe chala ke (Arpan, 10-Dec):
```
FR   user source + destination daale ("Whitefield se Wilson Garden") -> poora raasta dikhe (2-3 raaste)

NFR  S  scalable: crore log ek saath
     C  raasta sahi + traffic pehle pata lage; shehar me pakka, gaon me 100% nahi ho sakta (data hi nahi)
     A  24/7
     L  gaadi me baithe-baithe raasta turant dikhe

Numbers  ~100 crore DAU (mota andaza)
```

API (Arpan, 10-Dec):
```
POST /route     { from: (lat, long), to: (lat, long) }
                Google ko Whitefield / Wilson Garden ka naam nahi, coordinate pata hote hain
GET  /route     raasta wapas; 2 raaste dikhaye to dono isi se aayenge

Beech ki baat (yahan traffic hai to laal, ye raasta zyada jaata hai) API nahi:
phone aur Maps lagaataar real time baat karte. Shayad WebSocket (chat jaisa), par Google
andar kya use karta, pata nahi; galat bhi ho sakta. Offline map download alag cheez, us pe nahi gaye.
```

# Google Maps: hand notes (Whitefield se Wilson Garden ka raasta)

Har block = sawaal (scene) -> Arpan ne jo bola, wahi shabd -> Technical me (Arpan ke shabd ka naam).

**Scene:** Arpan Whitefield me hai, scooty / gaadi me Wilson Garden jaana hai. Phone me Google Maps khola, "Whitefield se Wilson Garden" daala. Use raasta dikhna chahiye, 2-3 raaste, kahan traffic hai, kitna time lagega.

████████████████████████████████████████████████

## FR / NFR / Numbers / API (interview me pehle 2 minute)

Google Maps pe chala ke (Arpan, 10-Dec):
```
FR   user ne daala "Whitefield se Wilson Garden" -> use poora raasta dikhe (2-3 raaste)

NFR  S  scalable: ek banda nahi, crore log ek saath chala rahe
     C  raasta sahi ho: 2-3 raaste, sabse chhota dikhe, traffic ho to pehle pata lage (laal ho jaaye);
        100% sahi nahi ho sakta: Bangalore, Delhi, Gurgaon jaise shehar me ho sakta, gaon me nahi (wahan Google ki gaadi nahi gayi)
     A  24/7 chale
     L  zaroori: gaadi me baitha hoon, Maps load hi hota ja raha, raasta dikh nahi raha = kis kaam ka

Numbers  ~100 crore log roz (DAU, mota andaza); bahut bada system. China, Russia jaise desh me band, koi baat nahi.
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

(Aage: design ke kadam padhai ke baad, scene-mock se.)

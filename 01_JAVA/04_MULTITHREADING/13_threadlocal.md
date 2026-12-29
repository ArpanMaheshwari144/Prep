# ThreadLocal: Har Thread Ka Apna Locker

```
Koi poochhe to aise bolo:
ThreadLocal = har thread ka apna locker. Naam ek, par har thread ko sirf apni value dikhti.
Spring isi se logged-in user (SecurityContextHolder) aur traceId rakhta hai.
Do trap: pool me remove() bhoole to agle ko purana dikhe; async thread pe locker khaali.

English me:
"ThreadLocal gives each thread its own copy of a value. Spring Security uses it by default to hold the
logged-in user. In a thread pool I always call remove() in finally, otherwise the next request can see the
old user's data. It also doesn't carry over to async threads by itself, so I pass the value explicitly."
```

**Arpan (29-Dec), poori baat ek saans me:** "ThreadLocal = har thread ka apna locker. Thread apna kaam apne locker me karta hai, doosre thread ko koi matlab nahi. Bank gaya, locker mila, kaam khatam, locker khaali karke gaya, ab wo doosre customer ke liye taiyaar. Safai `finally` me, to locker hamesha clear hoga, chahe kuch bhi ho jaaye."

```java
try {
    locker.set("Arpan");      // locker mila, saamaan rakha
    // kaam                      (yahan exception aaye tab bhi neeche wali line chalegi)
} finally {
    locker.remove();          // khaali karke gaya, agle ke liye taiyaar
}
```

**Apne project me kahan:** `07_PROJECTS/usercrud` ka `JwtFilter`. Token check hua, phir `SecurityContextHolder` me user rakha. Wo andar se yahi locker hai.

**Arpan (13-Dec):** "ghode ki aankh pe patti jaisa: har thread bas apna dekhta, aas-paas ka kuch nahi. Bank ke locker jaisa, sabko sirf apne locker ka pata."

## Scene: ek whiteboard pe sab cashier ke customer

Ek hi whiteboard pe sab cashier apne customer ka naam likhte hain. Cashier 1 ne "Arpan" likha, cashier 2 ne usi pe "Rahul"
likh diya, to cashier 1 ne Arpan ka bill Rahul ke naam bana diya. Bank me iska matlab hai kisi ko kisi aur ka account dikh
gaya. `ThreadLocal` = har cashier ka apna locker: naam ek, par har ek ko sirf apna dikhta hai.

Iska fayda ye hai ki userId ya traceId ko har method me parameter bana ke 10 layer tak bhejna nahi padta, jahan chahiye wahan
`get()` kar lo. Spring andar se yahi karta hai: `SecurityContextHolder` (JWT wala logged-in user), `@Transactional`, aur logs
ka MDC traceId. Chala ke dekha:

```
remove() bhoola, agle customer ko dikha:  Arpan    <- LEAK
finally me remove(), agle ko dikha:       null     <- saaf
request thread:  Arpan
async thread:    null                              <- doosre thread pe locker khaali
```

## Trap 1: pool

Pool me cashier naya nahi aata, wahi purana dobara aata hai. Shift ke baad locker saaf nahi kiya, to agle customer ko Arpan ka
naam dikh gaya. Isliye:

```java
try { customer.set(userId); /* kaam */ }
finally { customer.remove(); }   // pool me wapas jaane se pehle locker saaf
```

JWT filter request khatam hone pe SecurityContext saaf karta hai, wo saaf karna yahi `remove()` hai.

**Arpan (13-Dec):** "purane bank me account band karwaya, par cashier ne register nahi kaata, to agla customer dekh lega 'Arpan ke paas itne paise the'. Pehle saaf karo, phir agla customer aaram se use kare."
([ThreadLocalDemo](practical/ThreadLocalDemo.java) me bhi DEMO 2a / 2b yahi dikhata hai.)

## Trap 2: async

Kaam `@Async` ya `CompletableFuture` pe bheja (file 10, 11), to wo doosre cashier ke paas gaya, aur uska locker khaali hai.
Isiliye async me `SecurityContextHolder` khaali aata hai aur log se traceId gaayab ho jaata hai. Ilaaj: value pehle nikaal ke
pass karo, ya Spring ka `TaskDecorator` lagao jo context naye thread me copy kar de.

Thread ka naam print karke chalaya (13-Dec):

```
[main] locker me: Arpan                                <- cashier 1 ne set() kiya
[ForkJoinPool.commonPool-worker-1] locker me: null     <- runAsync = doosra thread = apna khaali locker
[ForkJoinPool.commonPool-worker-1] parchi me:  Arpan   <- String naam = locker.get(); naam saath bheja
```

Naam gaayab nahi hua, wo cashier 1 ke locker me hi pada hai; cashier 2 ko bas dikhta nahi.

**Arpan (13-Dec):** "mera dost bank gaya, use mere locker me ghusne nahi dunga, warna sab dikh jaayega. Cashier chupchaap locker se cheez nikaale aur dost ke haath me thama de. Dost ko locker kholne ki zaroorat hi nahi."

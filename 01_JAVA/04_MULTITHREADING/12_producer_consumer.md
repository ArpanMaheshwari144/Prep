# Producer-Consumer

```
Koi poochhe to aise bolo:
Ek thread maal banata hai (producer), doosra khaata hai (consumer), beech me ek
seemit jagah (buffer). Bhara ho to producer ruke, khaali ho to consumer ruke.
Java me BlockingQueue ye rukna khud karti hai: put() aur take().
```

## Scene: ladka shelf bharta, customer uthata

Ladka godown se shelf bharta hai (producer), aur customer shelf se uthata hai (consumer). Shelf me sirf 5 dabbe ki jagah hai.
Shelf bhar jaaye to ladka khada intezaar karta hai, aur khaali ho jaaye to customer. Chala ke dekha, `BlockingQueue` (5 ki
jagah) ke saath:

```
ladka ne dabba 1 rakha   (   3 ms, shelf=1)
ladka ne dabba 5 rakha   (  20 ms, shelf=5)      <- 20 ms me shelf bhar gayi
        customer ne dabba 1 uthaya (1005 ms)
ladka ne dabba 6 rakha   (1005 ms, shelf=5)      <- 1 second ruka raha, customer ke uthate hi rakha
        customer ne dabba 2 uthaya (1306 ms)
ladka ne dabba 7 rakha   (1306 ms, shelf=5)      <- jaise hi jagah bani, tabhi
```
(13-Dec chala ke: customer 1 second baad aata, har 300 ms me ek uthata.)

Ladke ne koi `wait` ya `notify` nahi likha. `put()` bhari shelf pe khud ruk jaata hai, aur `take()` khaali shelf pe khud ruk
jaata hai. File 09 wala "galat thread jag gaya" jhanjhat bhi nahi.

```java
BlockingQueue<Order> q = new ArrayBlockingQueue<>(1000);
q.put(order);          // producer: bhara ho to ruko
Order o = q.take();    // consumer: khaali ho to ruko
```

**Had (1000) kyun:** bench pe 5 saamaan ki jagah hai. Rakhne wala rukta nahi, rakhta gaya, to bench bhar jaati hai aur saamaan neeche
girta hai. Had hai to banane wala rukta hai. Java me neeche girna = `OutOfMemoryError`, poori app band. `new LinkedBlockingQueue<>()`
bina number ke = had lagbhag 2 arab (`Integer.MAX_VALUE`), yaani had hai hi nahi. Number hamesha likho.

Interview me "khud likh ke dikhao" bole, to classic jawab `synchronized` + `while` + `wait/notifyAll` hai
([ProducerConsumer](practical/ProducerConsumer.java), LIMIT 5). Production me `BlockingQueue`. Aur agar sirf sahi wale thread
jagaane hon, to `ReentrantLock` ki do `Condition` (`notFull`, `notEmpty`).

## Prod wala trap

Saada list kai thread ke beech share kar di (2 thread, 1-1 lakh item):

```
LinkedList:            147805  (hona chahiye 200000)   <- 52 hazaar dabbe gaayab
LinkedBlockingQueue:   200000
```

Saada `Queue` ya `LinkedList` sirf ek thread ke liye hai, jaise BFS me. Kai thread ke beech `BlockingQueue` chahiye.

## Ye pattern har jagah

File 10 ke pool ki line yahi hai, `@Async` yahi hai, aur bade level pe Kafka yahi hai: producer, topic (shelf), aur consumer
group. Stadium wali Kafka kahani bhi yahi thi, bas kai server pe phaili hui.

**Arpan (13-Dec):** "ye Kafka ka hi to hai: beech me broker line sambhalta, usme partition bhi kar sakte; producer kya produce karega, consumer kya consume karega. BlockingQueue = ek JVM ke andar ka chhota Kafka."

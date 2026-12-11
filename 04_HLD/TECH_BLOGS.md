# TECH BLOGS: ek jagah, design ke hisaab se

Office me khaali time ho to ek din ek link. Interviewer poochhe to bol sako: "LinkedIn ne apne blog me ye likha tha".
Naya link mile to yahin, apne design ke neeche, ek line me jodo. Sirf company ka blog / official docs, code ka link nahi.

## Sab ek jagah (poori duniya ka maal, topic ke hisaab se)
- awesome-scalability: https://github.com/binhnguyennus/awesome-scalability (padhne wala page: https://binhnguyennus.github.io/awesome-scalability/)
- awesome-engineering-articles: https://github.com/ashishps1/awesome-engineering-articles

## Company ke ghar (poora blog, ghoomne ke liye)
- Netflix: https://netflixtechblog.com/
- LinkedIn: https://www.linkedin.com/blog/engineering
- Uber: https://www.uber.com/blog/engineering/
- Discord: https://discord.com/category/engineering
- Stripe: https://stripe.com/blog/engineering
- Spotify: https://engineering.atspotify.com/

## 12 Kafka
- Kafka kaise bana: asli paper 2011, LinkedIn (7 page, dikkat -> hal; pehle ye): https://www.microsoft.com/en-us/research/wp-content/uploads/2017/09/Kafka.pdf
- Jay Kreps "The Log" (Kafka ke peeche ki soch, lamba): https://www.linkedin.com/blog/engineering/distributed-systems/log-what-every-software-engineer-should-know-about-real-time-datas-unifying
- Kafka docs, design wala hissa (Kafka khud kuch nahi karta, padhne wala commit karta): https://kafka.apache.org/documentation/#design
- LinkedIn: Kafka kaise chalate (100+ cluster, 7 trillion message roz): https://engineering.linkedin.com/teams/data/data-infrastructure/streams/kafka
- LinkedIn: Running Kafka at scale: https://engineering.linkedin.com/kafka/running-kafka-scale

## 14 Chat
- Discord: trillions message kaise rakhe (Cassandra se ScyllaDB): https://discord.com/blog/how-discord-stores-trillions-of-messages
- Discord: itne message me search kaise: https://discord.com/blog/how-discord-indexes-trillions-of-messages

## 15 Uber
- Uber H3 (sheher ko hexagon ke dabbon me baanto): https://www.uber.com/us/en/blog/h3/

## Elasticsearch (Foundations 12 · Yelp / news / e-com / YouTube)
- Uber: Search platform kaise bana (Elasticsearch se shuru): https://www.uber.com/ca/en/blog/evolution-of-ubers-search-platform/
- Uber: real-time predictions ELK se (Elasticsearch, Logstash, Kibana): https://www.uber.com/us/en/blog/elk/

## 18 Netflix
- Open Connect (Netflix ka apna CDN, ISP ke andar dabba): https://openconnect.netflix.com/en/
- Open Connect overview (PDF, chhota): https://openconnect.netflix.com/Open-Connect-Overview.pdf

## 06 Payment
- Razorpay: UPI payment fail kyun hote: https://razorpay.com/blog/tackling-upi-payment-failures-with-razorpay/

## 02 Rate limiter
- Honeybadger: fixed rate limit hata ke CPU dekh ke load shedding (85% pe shuru, 65% pe sab wapas), jiska traffic pichhle minute se sabse zyada badha wo pehle bahar (Dec 2026): https://www.honeybadger.io/blog/load-shedding/

## 11 Google Docs
- Cloudflare: har Git repo apna Durable Object (andar apna SQLite), ek waqt me ek hi likhai, to ek branch pe do push aaye to ek jeete, doosra saaf mana, lock service ki zaroorat nahi; 90 din me 4 crore+ repo (Dec 2026): https://blog.cloudflare.com/scaling-artifacts-to-40-million-repos/

## Deploy / rollout (har design ka "deploy kaise karoge" wala sawaal)
- LinkedIn (InfoQ pe, LinkedIn ki talk se): 5 lakh+ bare-metal server pe apna Kubernetes; har data centre 20 zone me, badlav ek-ek zone, galti ho to sirf ~5% pe asar (Dec 2026): https://infoq.com/news/2026/12/linkedin-kubernetes-bare-metal

## Design se bahar (jaankari)
- TOTP: authenticator ka number bina net ke kaise chalta (chaabi + ghadi): https://datatracker.ietf.org/doc/html/rfc6238

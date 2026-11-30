// JAVA SYSTEM-WRITE — AUTODESK WORKING HOURS · LEVEL 2   ("Claude ka banaya", asli OA nahi)
// Asli OA me L2 ka sirf naam dikha tha ("time ke statistics"), detail nahi khuli thi. Ye sawaal CodeSignal jaise
// dhaanche pe Claude ne banaya (andaza ki L2 aisa hota). Practice hai, asli sawaal nahi.
// 45 min ka timer laga ke karo. Upar L1 ke 3 method TERE hi hain (Autodesk_WorkingHours.java se copy), unhe mat chhedna.
// Sirf neeche naya method topNWorkers likho. main chala ke dekho kitne PASS.
//
// ================= SAWAAL (Level 2) =================
//   String topNWorkers(int n, String position)
//        sirf us POSITION wale workers lo (addWorker me jo position di thi).
//        unhe kul time (sirf POORI hui sessions, bilkul get() jaisa) ke hisaab se BADE se CHHOTE me lagao.
//        time barabar ho to workerId ke ABC kram se (chhota pehle).
//        pehle n lautao, is format me:  "alice(60), bob(30)"   (beech me ", ")
//        us position ka koi worker hi nahi -> ""  (khaali string)
//        n usse zyada ho jitne worker hain -> jitne hain utne hi.
//        0 time wale worker bhi gine jaate hain ("dev(0)").
//
//   misaal: alice Engineer 60, bob Engineer 30, carol Engineer 60, dan Manager 90
//     topNWorkers(2, "Engineer") -> "alice(60), carol(60)"     (barabar 60 pe alice pehle, ABC)
//     topNWorkers(5, "Manager")  -> "dan(90)"
//     topNWorkers(3, "Sales")    -> ""
////
// ================= JAVA SYNTAX (C++ se mila ke; logic tera, ye sirf shabd) =================
//   C++                                      Java
//   for (auto &p : mp) p.first              for (var e : mp.entrySet()) e.getKey() / e.getValue()
//   mp.count(k)                              mp.containsKey(k)
//   mp[k] (na ho to 0)                       mp.getOrDefault(k, 0)          // .get(k) na mile to null -> crash
//   pair<string,int>  {a, b}                 Map.Entry<String,Integer>   Map.entry(a, b)
//   priority_queue<T, vector<T>, cmp> pq;    PriorityQueue<T> pq = new PriorityQueue<>((a, b) -> ...);
//   pq.push(x) / pq.top() / pq.pop()         pq.add(x) / pq.peek() / pq.poll()   (poll nikaal ke deta bhi hai)
//   pq.empty() / pq.size()                   pq.isEmpty() / pq.size()
//   comparator: minus = a pehle, plus = b pehle
//     Integer.compare(x, y)  -> chhota pehle       Integer.compare(y, x) -> bada pehle
//     s1.compareTo(s2)       -> ABC kram
//     do Integer ko == / != se mat milao, .equals() lagao
//   string s; s += "x"                       StringBuilder sb = new StringBuilder(); sb.append("x"); sb.toString()
//   min(a, b)                                Math.min(a, b)
//
// IntelliJ: is file me main pe Run.   Terminal:  javac Autodesk_WorkingHours_L2_REDO_1.java && java Autodesk_WorkingHours_L2_REDO_1

import java.util.*;

public class Autodesk_WorkingHours_L2_REDO_1 {

  // ================= TERA CODE =================
  static class WorkingHoursRegister {

    HashMap<String, HashMap<String, Integer>> mp = new HashMap<>();
    HashMap<String, Integer> mp1 = new HashMap<>();
    HashMap<String, Integer> mp2 = new HashMap<>();

    public boolean addWorker(String workerId, String position, int compensation) {
      if(mp.containsKey(workerId)){
        return false;
      }
      HashMap<String, Integer> innerMap = new HashMap<>();
      innerMap.put(position, compensation);
      mp.put(workerId, innerMap);
      return true;
    }

    public String register(String workerId, int timestamp) {
      if(!mp.containsKey(workerId)){
        return "invalid_request";
      }

      if(mp1.containsKey(workerId)){
        int t = (timestamp - mp1.get(workerId)) + mp2.getOrDefault(workerId, 0);
        mp2.put(workerId, t);
        mp1.remove(workerId);
      } else {
        mp1.put(workerId, timestamp);
      }
      return "registered";
    }

    public Optional<Integer> get(String workerId) {
      if(mp.containsKey(workerId) == false){
        return Optional.empty();
      }
      else if(mp2.containsKey(workerId) == false){
        return  Optional.of(0);
      }

      return Optional.of(mp2.get(workerId));
    }

    // ---------- LEVEL 2: naya method, yahan likho ----------
    public String topNWorkers(int n, String position) {
      StringBuilder sb = new StringBuilder();
      PriorityQueue<Map.Entry<String, Integer>> pq = new PriorityQueue<>((a, b) -> {
        if (!a.getValue().equals(b.getValue()))
          return Integer.compare(b.getValue(), a.getValue());
        return a.getKey().compareTo(b.getKey());
      });

      for(var e : mp.entrySet()){
        String id = e.getKey();
        HashMap<String, Integer> inner = e.getValue();
        int time = mp2.getOrDefault(id, 0);
        if (inner.containsKey(position)) {
          pq.add(Map.entry(e.getKey(), time));
        }

      }

      while (n-- > 0) {
        if(!pq.isEmpty()) {
          Map.Entry<String, Integer> e = pq.poll();
          if (sb.length() > 0) sb.append(", ");
          sb.append(e.getKey()).append("(").append(e.getValue()).append(")");
        }
      }
      return sb.toString();
    }
  }

  // ================= TESTS (inhe mat chhedna) =================
  static int pass = 0, total = 0;

  static void check(String name, Object got, Object want) {
    total++;
    if (Objects.equals(got, want)) { pass++; System.out.println("PASS  " + name); }
    else System.out.println("FAIL  " + name + "   (aaya: " + got + ", chahiye: " + want + ")");
  }

  static void session(WorkingHoursRegister r, String id, int in, int out) {
    r.register(id, in);
    r.register(id, out);
  }

  public static void main(String[] args) {
    {   // sawaal wali misaal
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("alice", "Engineer", 100);
      r.addWorker("bob", "Engineer", 100);
      r.addWorker("carol", "Engineer", 100);
      r.addWorker("dan", "Manager", 200);
      session(r, "alice", 10, 40);
      session(r, "alice", 50, 80);
      session(r, "bob", 0, 30);
      session(r, "carol", 5, 65);
      session(r, "dan", 100, 190);
      check("ex top 2 Engineer", r.topNWorkers(2, "Engineer"), "alice(60), carol(60)");
      check("ex top 3 Engineer", r.topNWorkers(3, "Engineer"), "alice(60), carol(60), bob(30)");
      check("ex top 5 Manager", r.topNWorkers(5, "Manager"), "dan(90)");
      check("ex Sales koi nahi", r.topNWorkers(3, "Sales"), "");
    }
    {   // n = 1
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("x", "QA", 10);
      r.addWorker("y", "QA", 10);
      session(r, "x", 1, 3);
      session(r, "y", 1, 9);
      check("n = 1 sabse bada", r.topNWorkers(1, "QA"), "y(8)");
    }
    {   // 0 time wala bhi aata hai
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("dev", "Intern", 10);
      r.addWorker("amy", "Intern", 10);
      session(r, "amy", 2, 7);
      check("0 time wala bhi", r.topNWorkers(5, "Intern"), "amy(5), dev(0)");
    }
    {   // khuli session nahi ginti
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("p", "Ops", 10);
      r.addWorker("q", "Ops", 10);
      session(r, "p", 0, 10);
      r.register("q", 0);           // andar gaya, nikla nahi
      check("khuli session = 0", r.topNWorkers(2, "Ops"), "p(10), q(0)");
      r.register("q", 50);          // ab nikla -> 50
      check("ab band hui = 50", r.topNWorkers(2, "Ops"), "q(50), p(10)");
    }
    {   // barabar time, ABC kram
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("zoe", "Dev", 10);
      r.addWorker("adam", "Dev", 10);
      r.addWorker("mike", "Dev", 10);
      session(r, "zoe", 0, 5);
      session(r, "adam", 0, 5);
      session(r, "mike", 0, 5);
      check("teeno barabar ABC", r.topNWorkers(3, "Dev"), "adam(5), mike(5), zoe(5)");
    }
    {   // addWorker dobara (false) se position nahi badalti
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("sam", "Sales", 10);
      r.addWorker("sam", "Engineer", 99);   // false, sam abhi bhi Sales
      session(r, "sam", 0, 4);
      check("sam Sales me hi", r.topNWorkers(2, "Sales"), "sam(4)");
      check("sam Engineer me nahi", r.topNWorkers(2, "Engineer"), "");
    }
    {   // position ka naam poora milna chahiye (space bhi)
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("john smith", "Sales Lead", 70);
      r.addWorker("ria", "Sales", 70);
      session(r, "john smith", 1, 4);
      session(r, "ria", 1, 2);
      check("Sales Lead alag", r.topNWorkers(5, "Sales Lead"), "john smith(3)");
      check("Sales alag", r.topNWorkers(5, "Sales"), "ria(1)");
    }
    {   // n = 0
      WorkingHoursRegister r = new WorkingHoursRegister();
      r.addWorker("a", "X", 1);
      check("n = 0 -> khaali", r.topNWorkers(0, "X"), "");
    }
    System.out.println("\n" + pass + "/" + total + " pass");
  }
}

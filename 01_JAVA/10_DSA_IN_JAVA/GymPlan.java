// ============================================================
// DSA IN JAVA (Arpan 3-Dec raat): logic pehle se aata, haath Java pe chalane ke liye.
// Sheet MAT dekh. Atke to compiler ki laal line padh, wahin theek kar.
// Java syntax sheet = 08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md (sirf ant me milane ko)
// PEHLE YE: sawaal 2-3 baar padh -> apni bhasha me -> copy pe chhota example -> tab code.
// ============================================================
// COPY GATE (code se PEHLE chat me ye teen line bhej):
//   1. chhota example + haath ka jawab:
//   2. bada example + haath ka jawab:
//   3. ab pattern / tareeka:
// ============================================================
// GYM PLAN (Claude ka banaya, 8-Dec raat; asli OA nahi)
// Gym me kai machine hain. Har machine ka ek fayda hai: gain[i].
// `days` din hain. Har din EK machine pe workout karna hai.
// Shart: kisi machine pe workout karne ke baad, AGLE k din wo machine nahi le sakte.
//   (k = 1 matlab bas lagaatar do din nahi; k = 0 matlab koi rok nahi.)
// Kul fayda MAX kitna ho sakta hai?
// Agar saare din bharna sambhav hi nahi, to 0 lautao.
//   gain = [5, 1, 4, 2, 3], days = 7, k = 2 -> 29
// Limits: 1 <= gain.length <= 1e5, 1 <= gain[i] <= 1e5, 0 <= days <= 1e6, 0 <= k <= 1e5
// ============================================================

public class GymPlan {

    static long maxGain(int[] gain, int days, int k) {
        // yahan likh
        return 0;
    }

    // ---- test helper (ise mat chhed) ----
    static int passed = 0, total = 0;

    static void check(int[] gain, int days, int k, long expected) {
        total++;
        long got = maxGain(gain, days, k);
        boolean ok = (got == expected);
        if (ok) passed++;
        System.out.println("test " + total + "  got=" + got + "  expected=" + expected
                + (ok ? "   PASS" : "   *** FAIL ***"));
    }

    public static void main(String[] args) {
        check(new int[]{1, 2, 3, 1}, 5, 1, 13);
        check(new int[]{5, 1, 4, 2, 3}, 7, 2, 29);
        check(new int[]{5, 1, 4, 2, 3}, 3, 2, 12);
        check(new int[]{5, 1, 4, 2, 3}, 2, 2, 9);
        check(new int[]{6, 6}, 3, 2, 0);
        check(new int[]{6, 6}, 2, 2, 12);
        check(new int[]{9}, 1, 5, 9);
        check(new int[]{9}, 2, 0, 18);
        check(new int[]{3, 8, 2, 7, 1, 9}, 10, 3, 71);
        check(new int[]{3, 8, 2, 7, 1, 9}, 0, 3, 0);
        check(new int[]{4, 4, 4}, 5, 2, 20);
        check(new int[]{10, 1}, 5, 1, 32);
        check(new int[]{100000, 99999, 99998}, 1000000, 2, 99999000001L);
        check(new int[]{2, 7, 5}, 4, 5, 0);
        check(new int[]{2, 7, 5}, 3, 5, 14);
        System.out.println("\n" + passed + "/" + total + " passed");
    }
}

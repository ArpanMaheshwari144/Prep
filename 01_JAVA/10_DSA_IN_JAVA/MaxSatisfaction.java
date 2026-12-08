// ============================================================
// DSA IN JAVA (Arpan 3-Dec raat): logic pehle se aata, haath Java pe chalane ke liye.
// Sheet MAT dekh. Atke to compiler ki laal line padh, wahin theek kar.
// Java syntax sheet = 08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md (sirf ant me milane ko)
// PEHLE YE: sawaal 2-3 baar padh -> apni bhasha me -> copy pe chhota example -> tab code.
// ============================================================
// MAX SATISFACTION (OKTA ROUND 1, 8-Dec ka sawaal) -- Arpan 13/13
// Har activity (cricket, swimming, dancing ...) ka ek satisfaction level hai: sat[i].
// `days` din hain. Har din EK activity karni hai.
// Shart: ek hi activity LAGAATAR do din nahi kar sakte.
// Kul satisfaction MAX kitna ho sakta hai?
// Agar saare din bharna sambhav hi nahi, to 0 lautao.
//   sat = [1, 2, 3, 1], days = 5 -> 13   (3, 2, 3, 2, 3)
// ============================================================

import java.util.Arrays;

public class MaxSatisfaction {

    static long maxSatisfaction(int[] sat, int days) {
        int n = sat.length;
        if(n==1 && days == 1){
            return sat[0];
        }
        if(n<2) return 0;

        Arrays.sort(sat);
        int first = sat[n-1];
        int second = sat[n-2];

        int count1 =0, count2=0;
        for(int i=1;i<=days;i++){
            if(i % 2 != 0){
                count1++;
            }else {
                count2++;
            }
        }
        return ((long) first * count1) + ((long) second * count2);
    }

    // ---- test helper (ise mat chhed) ----
    static int passed = 0, total = 0;

    static void check(int[] sat, int days, long expected) {
        total++;
        long got = maxSatisfaction(sat, days);
        boolean ok = (got == expected);
        if (ok) passed++;
        System.out.println("test " + total + "  got=" + got + "  expected=" + expected
                + (ok ? "   PASS" : "   *** FAIL ***"));
    }

    public static void main(String[] args) {
        check(new int[]{1, 2, 3, 1}, 5, 13);
        check(new int[]{1, 2, 3, 1}, 4, 10);
        check(new int[]{3, 2, 3, 3}, 4, 12);
        check(new int[]{5}, 3, 0);
        check(new int[]{5}, 1, 5);
        check(new int[]{7, 4}, 1, 7);
        check(new int[]{7, 4}, 2, 11);
        check(new int[]{1, 2, 3, 1}, 0, 0);
        check(new int[]{10, 1, 1, 9}, 3, 29);
        check(new int[]{4, 4, 4}, 5, 20);
        check(new int[]{2, 8, 5, 8, 1}, 7, 56);
        check(new int[]{1, 6}, 6, 21);
        check(new int[]{100000, 99999}, 1000000, 99999500000L);
        System.out.println("\n" + passed + "/" + total + " passed");
    }
}

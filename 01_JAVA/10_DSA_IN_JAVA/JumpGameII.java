// ============================================================
// DSA IN JAVA (Arpan 3-Dec raat): logic pehle se aata, haath Java pe chalane ke liye.
// Sheet MAT dekh. Atke to compiler ki laal line padh, wahin theek kar.
// Java syntax sheet = 08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md (sirf ant me milane ko)
// ============================================================
// JUMP GAME II (LC-45) — C++ wala tune aaj 12/12 kiya, ab wahi Java me
// nums[i] = us index se max kitna kood sakte. last index tak KAM SE KAM kitni chhalaang?
//   [2,3,1,1,4] -> 2
// ============================================================

public class JumpGameII {

    static int jump(int[] nums) {
        int l =0, r=0, jumps = 0;
        while(r < nums.length-1){
            int farthest = 0;
            for(int i=l;i<=r;i++){
                farthest = Math.max(farthest, i+nums[i]);
            }
            l = r+1;
            r= farthest;
            jumps++;
        }
        return jumps;
    }

    // ---- test helper (ise mat chhed) ----
    static int passed = 0, total = 0;

    static void check(int[] nums, int expected) {
        total++;
        int got = jump(nums);
        boolean ok = (got == expected);
        if (ok) passed++;
        System.out.println("test " + total + "  got=" + got + "  expected=" + expected
                + (ok ? "   PASS" : "   *** FAIL ***"));
    }

    public static void main(String[] args) {
        check(new int[]{2, 3, 1, 1, 4}, 2);
        check(new int[]{2, 3, 0, 1, 4}, 2);
        check(new int[]{0}, 0);
        check(new int[]{1}, 0);
        check(new int[]{1, 2}, 1);
        check(new int[]{1, 1, 1, 1}, 3);
        check(new int[]{5, 1, 1, 1, 1}, 1);
        check(new int[]{1, 2, 3}, 2);
        check(new int[]{2, 1}, 1);
        check(new int[]{1, 2, 1, 1, 1}, 3);
        check(new int[]{10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 1, 0}, 2);
        check(new int[]{2, 0, 2, 0, 1}, 2);
        System.out.println("\n" + passed + "/" + total + " passed");
    }
}

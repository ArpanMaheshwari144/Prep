// ============================================================
// DSA IN JAVA: logic pehle se aata (C++ me 14_HEAP/06 kiya), haath Java pe chalane ke liye.
// Sheet MAT dekh. Atke to compiler ki laal line padh, wahin theek kar.
// Java syntax sheet = 08_DSA/00_PATTERN_SHEET/00_SHURUAAT/04_JAVA_SYNTAX_OA.md (sirf ant me milane ko)
// ============================================================
// TOP K FREQUENT ELEMENTS (LC-347)
// nums[] aur k diya hai. Sabse zyada baar aane wale k numbers lautao (kram koi bhi).
//   [1,1,1,2,2,3], k=2 -> [1,2]
// ============================================================
import java.util.*;

public class TopKFrequent {

    static int[] topKFrequent(int[] nums, int k) {
        HashMap<Integer, Integer> mp = new HashMap<>();
        for (int num : nums) {
            mp.put(num, mp.getOrDefault(num, 0) + 1);
        }

        PriorityQueue<int[]> pq = new PriorityQueue<>((a, b) -> a[1] - b[1]);
        for(Map.Entry<Integer, Integer> e : mp.entrySet()){
            pq.add(new int[]{e.getKey(), e.getValue()});
            if(pq.size() > k){
                pq.poll();
            }
        }

        int[] numbers = new int[k];
        int i=0;
        while(!pq.isEmpty()){
            int[] top = pq.poll();
            numbers[i] = top[0];
            i++;
        }
        return numbers;
    }

    // ---- test helper (ise mat chhed) ----
    static int passed = 0, total = 0;

    static void check(int[] nums, int k, int[] expected) {
        total++;
        int[] got = topKFrequent(nums, k);
        int[] g = got.clone(), e = expected.clone();
        Arrays.sort(g); Arrays.sort(e);
        boolean ok = Arrays.equals(g, e);
        if (ok) passed++;
        System.out.println("test " + total + "  got=" + Arrays.toString(got) + "  expected=" + Arrays.toString(expected)
                + (ok ? "   PASS" : "   *** FAIL ***"));
    }

    public static void main(String[] args) {
        check(new int[]{1, 1, 1, 2, 2, 3}, 2, new int[]{1, 2});
        check(new int[]{1}, 1, new int[]{1});
        check(new int[]{4, 4, 4, 4}, 1, new int[]{4});
        check(new int[]{1, 2, 2, 3, 3, 3}, 1, new int[]{3});
        check(new int[]{1, 2, 2, 3, 3, 3}, 3, new int[]{1, 2, 3});
        check(new int[]{-1, -1, 2, 2, 2, 5}, 2, new int[]{2, -1});
        check(new int[]{5, 5, 6, 6, 6, 7, 7, 7, 7}, 2, new int[]{6, 7});
        check(new int[]{9, 8, 9, 8, 9, 1}, 2, new int[]{9, 8});
        check(new int[]{3, 0, 1, 0}, 1, new int[]{0});
        check(new int[]{10, 10, 20, 30, 30, 30, 40, 40, 40, 40}, 3, new int[]{40, 30, 10});
        System.out.println("\n" + passed + "/" + total + " passed");
    }
}

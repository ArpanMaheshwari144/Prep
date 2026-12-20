// JAVA SYSTEM-WRITE — PAYPAL LIBRARY LLD  [REDO_1 — khaali page]   (asli: 17-Dec PayPal OA, Sr. Java Developer CL6)
// Interface + do chhoti class DIYE hain, aur Book / LibrarySystem ka KHAALI dhaancha bhi (test me bhi aise hi diya tha). Andar TU likhega.
// Apni marzi se tukdo me likh (ek method, phir ghante baad agla); jab sab likh le, tab chala.
// Jab tak andar ke method nahi likhe, file compile NAHI hogi ("does not override abstract method"), wo theek hai.
// Sab kuch PayPal_Library_REDO_1 ke ANDAR hai (static class), taaki same folder ki PayPal_Library.java se naam na takraayein.
//
//   class Book implements IBook            id, title, author, category, price + saare getter / setter
//                                          (Map ki KEY banegi -> soch: kya aur likhna padega?)
//
//   class LibrarySystem implements ILibrarySystem
//     addBook(book, qty)                   qty jodo (pehli baar = qty)
//     removeBook(book, qty)                ghatao; 0 ya kam bache to library se hatao; book hi nahi to kuch nahi
//     calculateTotal()                     sab (price * qty) ka jod
//     categoryTotalPrice()                 category -> kul price, category ke A-Z order me
//     booksInfo()                          title ke A-Z order me; title same to quantity chhoti pehle
//     categoryAndAuthorWithCount()         category A-Z, uske andar author A-Z, aur us author ki kul kitaab
//
// Method ka naam interface se hu-ba-hu (ek akshar galat = "does not override abstract method").
// Tests: 6, har test me poora output milta hai (neeche main me, khud PASS / FAIL batayega).
// compile+run:  javac PayPal_Library_REDO_1.java && java PayPal_Library_REDO_1

import java.util.*;

public class PayPal_Library_REDO_1 {

    interface IBook {
        void setId(int id);
        int getId();
        void setTitle(String title);
        String getTitle();
        void setAuthor(String author);
        String getAuthor();
        void setCategory(String category);
        String getCategory();
        void setPrice(int price);
        int getPrice();
    }

    interface ILibrarySystem {
        void addBook(IBook book, int quantity);
        void removeBook(IBook book, int quantity);
        int calculateTotal();
        Map<String, Integer> categoryTotalPrice();
        List<BooksInfo> booksInfo();
        List<CategoryAuthorWithCount> categoryAndAuthorWithCount();
    }

    static class BooksInfo {
        String title;
        int quantity;
        int price;

        BooksInfo(String title, int quantity, int price) {
            this.title = title;
            this.quantity = quantity;
            this.price = price;
        }
    }

    static class CategoryAuthorWithCount {
        String category;
        String author;
        int count;

        CategoryAuthorWithCount(String category, String author, int count) {
            this.category = category;
            this.author = author;
            this.count = count;
        }
    }


    // ============ yahan se TERA code ============

    static class Book implements IBook {
        private int id;
        private String title;
        private String author;
        private String category;
        private int price;

        public void setId(int id){
            this.id = id;
        }
        public int getId(){
            return id;
        }

        public void setTitle(String title){
            this.title = title;
        }
        public String getTitle(){
            return title;
        }

        public void setAuthor(String author){
            this.author = author;
        }
        public String getAuthor(){
            return author;
        }

        public void setCategory(String category){
            this.category = category;
        }
        public String getCategory(){
            return category;
        }

        public void setPrice(int price){
            this.price = price;
        }
        public int getPrice(){
            return price;
        }


        public boolean equals(Object o){                // ★ Map ki key: id same = same kitaab
            if(this == o) return true;
            if(! (o instanceof Book)) return false;
            return id == ((Book) o).id;
        }


        public int hashCode(){                          // ★ equals ke saath hashCode bhi, warna HashMap me alag dabba
            return id;
        }
    }


    static class LibrarySystem implements ILibrarySystem {

        private Map<IBook, Integer> _books = new HashMap<IBook, Integer>();
        @Override
        public void addBook(IBook book, int quantity) {
            Integer curr = _books.get(book);
            _books.put(book, curr == null ? quantity : curr + quantity);
        }

        @Override
        public void removeBook(IBook book, int quantity) {
            Integer curr = _books.get(book);
            if(curr == null) return;
            int left = curr-quantity;
            if(left <= 0){
                _books.remove(book);
            }else{
                _books.put(book, left);
            }
        }

        @Override
        public int calculateTotal() {
            int total = 0;
            for(Map.Entry<IBook, Integer> e : _books.entrySet()){
                total += e.getKey().getPrice() * e.getValue();
            }
            return total;
        }

        @Override
        public Map<String, Integer> categoryTotalPrice() {
           Map<String, Integer> res = new TreeMap<>();
           for(Map.Entry<IBook, Integer> e : _books.entrySet()){
               String cat = e.getKey().getCategory();
               int val = e.getKey().getPrice() * e.getValue();
               Integer curr = res.get(cat);
               res.put(cat, curr == null ? val : curr + val);
           }
           return res;
        }

        @Override
        public List<BooksInfo> booksInfo() {
            List<Map.Entry<IBook, Integer>> entries = new
                    ArrayList<Map.Entry<IBook, Integer>>(_books.entrySet());

            Collections.sort(entries, new Comparator<Map.Entry<IBook, Integer>>() {
                @Override
                public int compare(Map.Entry<IBook, Integer> o1, Map.Entry<IBook, Integer> o2) {
                    int c = o1.getKey().getTitle().compareTo(o2.getKey().getTitle());
                    if(c != 0) return c;
                    return o1.getValue().compareTo(o2.getValue());
                }
            });

            List<BooksInfo> res = new ArrayList<BooksInfo>();
            for(Map.Entry<IBook, Integer> e : entries){
                res.add(new BooksInfo(e.getKey().getTitle(), e.getValue(), e.getKey().getPrice()));
            }
            return res;
        }

        @Override
        public List<CategoryAuthorWithCount> categoryAndAuthorWithCount() {
            Map<String, Map<String, Integer>> grouped = new TreeMap<String, Map<String, Integer>>();

            for(Map.Entry<IBook, Integer> e : _books.entrySet()){
                String cat = e.getKey().getCategory();
                String auth = e.getKey().getAuthor();

                Map<String, Integer> inner = grouped.get(cat);
                if(inner == null){
                    inner = new TreeMap<String, Integer>();
                    grouped.put(cat, inner);
                }

                Integer curr = inner.get(auth);
                inner.put(auth, curr==null ? e.getValue() : curr + e.getValue());
            }

            List<CategoryAuthorWithCount> res = new ArrayList<CategoryAuthorWithCount>();
            for(Map.Entry<String, Map<String, Integer>> c : grouped.entrySet()){
                for(Map.Entry<String, Integer> a : c.getValue().entrySet()){
                    res.add(new CategoryAuthorWithCount(c.getKey(), a.getKey(), a.getValue()));
                }
            }
            return res;
        }
    }

    // ============ tests (chhoo mat) ============



    static IBook banao(String line) {
        String[] a = line.trim().split(" ");
        IBook e = new Book();
        e.setId(Integer.parseInt(a[0]));
        e.setTitle(a[1]);
        e.setAuthor(a[2]);
        e.setCategory(a[3]);
        e.setPrice(Integer.parseInt(a[4]));
        return e;
    }

    // removes: {id, qty}; id library me na ho to naya Book usi id ka
    static String run(String[] lines, int[][] removes) {
        ILibrarySystem lib = new LibrarySystem();
        Map<Integer, IBook> byId = new HashMap<>();
        for (String line : lines) {
            IBook e = banao(line);
            lib.addBook(e, Integer.parseInt(line.trim().split(" ")[5]));
            byId.put(e.getId(), e);
        }
        for (int[] r : removes) {
            IBook b = byId.get(r[0]);
            if (b == null) {
                b = new Book();
                b.setId(r[0]);
            }
            lib.removeBook(b, r[1]);
        }
        StringBuilder sb = new StringBuilder();
        sb.append("Book Info:\n");
        for (BooksInfo b : lib.booksInfo())
            sb.append("Book Name:" + b.title + ", Quantity:" + b.quantity + ", Price:" + b.price + "\n");
        sb.append("Category Total Price:\n");
        for (Map.Entry<String, Integer> en : lib.categoryTotalPrice().entrySet())
            sb.append("Category:" + en.getKey() + ", Total Price:" + en.getValue() + "\n");
        sb.append("Category And Author With Count:\n");
        for (CategoryAuthorWithCount c : lib.categoryAndAuthorWithCount())
            sb.append("Category:" + c.category + ", Author:" + c.author + ", Count:" + c.count + "\n");
        sb.append("Total Price: " + lib.calculateTotal());
        return sb.toString();
    }

    static int passed = 0, total = 0;

    static void check(String naam, String[] lines, int[][] removes, String expected) {
        total++;
        String got;
        try {
            got = run(lines, removes);
        } catch (Exception ex) {
            got = "EXCEPTION: " + ex;
        }
        if (got.equals(expected)) {
            passed++;
            System.out.println("PASS  test " + total + "  (" + naam + ")");
        } else {
            System.out.println("FAIL  test " + total + "  (" + naam + ")");
            System.out.println("--- got:\n" + got);
            System.out.println("--- expected:\n" + expected);
        }
    }

    public static void main(String[] args) {
        check("3 kitaab, 2 category",
            new String[]{"1 Java Ravi Tech 500 2", "2 Gita Vyas Dharm 200 1", "3 Spring Ravi Tech 700 1"},
            new int[0][],
            "Book Info:\n"
            + "Book Name:Gita, Quantity:1, Price:200\n"
            + "Book Name:Java, Quantity:2, Price:500\n"
            + "Book Name:Spring, Quantity:1, Price:700\n"
            + "Category Total Price:\n"
            + "Category:Dharm, Total Price:200\n"
            + "Category:Tech, Total Price:1700\n"
            + "Category And Author With Count:\n"
            + "Category:Dharm, Author:Vyas, Count:1\n"
            + "Category:Tech, Author:Ravi, Count:3\n"
            + "Total Price: 1900");

        check("wahi id do baar add",
            new String[]{"1 Java Ravi Tech 500 2", "1 Java Ravi Tech 500 3"},
            new int[0][],
            "Book Info:\n"
            + "Book Name:Java, Quantity:5, Price:500\n"
            + "Category Total Price:\n"
            + "Category:Tech, Total Price:2500\n"
            + "Category And Author With Count:\n"
            + "Category:Tech, Author:Ravi, Count:5\n"
            + "Total Price: 2500");

        check("title same, alag id",
            new String[]{"1 Java Ravi Tech 500 3", "2 Java Amit Tech 400 1"},
            new int[0][],
            "Book Info:\n"
            + "Book Name:Java, Quantity:1, Price:400\n"
            + "Book Name:Java, Quantity:3, Price:500\n"
            + "Category Total Price:\n"
            + "Category:Tech, Total Price:1900\n"
            + "Category And Author With Count:\n"
            + "Category:Tech, Author:Amit, Count:1\n"
            + "Category:Tech, Author:Ravi, Count:3\n"
            + "Total Price: 1900");

        check("ulta order me daala",
            new String[]{"5 Zebra Kiran Story 100 1", "4 Apple Kiran Story 300 2", "3 Mango Amit Food 50 4", "2 Apple Ravi Food 60 1"},
            new int[0][],
            "Book Info:\n"
            + "Book Name:Apple, Quantity:1, Price:60\n"
            + "Book Name:Apple, Quantity:2, Price:300\n"
            + "Book Name:Mango, Quantity:4, Price:50\n"
            + "Book Name:Zebra, Quantity:1, Price:100\n"
            + "Category Total Price:\n"
            + "Category:Food, Total Price:260\n"
            + "Category:Story, Total Price:700\n"
            + "Category And Author With Count:\n"
            + "Category:Food, Author:Amit, Count:4\n"
            + "Category:Food, Author:Ravi, Count:1\n"
            + "Category:Story, Author:Kiran, Count:3\n"
            + "Total Price: 960");

        check("remove thoda",
            new String[]{"1 Java Ravi Tech 500 2", "2 Gita Vyas Dharm 200 1"},
            new int[][]{{1, 1}},
            "Book Info:\n"
            + "Book Name:Gita, Quantity:1, Price:200\n"
            + "Book Name:Java, Quantity:1, Price:500\n"
            + "Category Total Price:\n"
            + "Category:Dharm, Total Price:200\n"
            + "Category:Tech, Total Price:500\n"
            + "Category And Author With Count:\n"
            + "Category:Dharm, Author:Vyas, Count:1\n"
            + "Category:Tech, Author:Ravi, Count:1\n"
            + "Total Price: 700");

        check("remove zyada + jo hai hi nahi",
            new String[]{"1 Java Ravi Tech 500 2", "2 Gita Vyas Dharm 200 1"},
            new int[][]{{1, 5}, {9, 1}},
            "Book Info:\n"
            + "Book Name:Gita, Quantity:1, Price:200\n"
            + "Category Total Price:\n"
            + "Category:Dharm, Total Price:200\n"
            + "Category And Author With Count:\n"
            + "Category:Dharm, Author:Vyas, Count:1\n"
            + "Total Price: 200");

        System.out.println("\n" + passed + "/" + total + " PASS");
    }
}

// JAVA SYSTEM-WRITE — PAYPAL LIBRARY LLD  (17-Dec PayPal OA, Sr. Java Developer CL6, HackerRank, 60 min me 6 sawaal)
// Test ne IBook, ILibrarySystem, BooksInfo, CategoryAuthorWithCount aur main (yahan PayPal_Library) diye the.
// Book + LibrarySystem ke method khud likhne the. Neeche TERA code (test ke baad copy se).
//
// ★ motu bhai (17-Dec): "logic kuch nahi, bas for loop, map, conversion; par code bahut bada, akela ye 1-1.5 ghante ka.
//   Book class bhi deni chahiye thi."
// ★ KHAAS: Book Map ki KEY hai -> equals / hashCode id se, warna wahi kitaab do alag key ban jaati.
// ★ Copy pe naam jaan-boojh ke badle the (categortTotalPrice, categoryAuthorWithCount); yahan interface wale asli naam,
//   taaki compile ho. Method ka naam interface se na mile = compile error ("does not override abstract method").
//
//   addBook(book, qty)              qty jodo (pehli baar = qty)
//   removeBook(book, qty)           ghatao; 0 ya kam bache to map se hatao; book hi nahi to kuch nahi
//   calculateTotal()                sab (price * qty) ka jod
//   categoryTotalPrice()            category -> kul price, category ke order me (TreeMap)
//   booksInfo()                     title se sort, title same to quantity se
//   categoryAndAuthorWithCount()    category -> author -> kitni kitaab, dono order me
//
// ★ ISI TEST ka DSA sawaal: 1..n ka mix ([5,3,2,1,4]) sort karo kam se kam operation me. Shift = poora array ek
//   jagah left ghumao; Swap = koi 2 badlo; pehle saare shift, phir swap (swap ke baad shift nahi).
//   [5,3,2,1,4] -> 1 shift [3,2,1,4,5] -> 3,1 swap = 2. Tera tareeka: har shift count try karo, (shift + swap) ka min.
//
// compile+run:  javac PayPal_Library.java && java PayPal_Library
// input (khud likh ke dekh):
//   3
//   1 Java Ravi Tech 500 2
//   2 Gita Vyas Dharm 200 1
//   3 Spring Ravi Tech 700 1

import java.io.*;
import java.util.*;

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

class BooksInfo {
    String title;
    int quantity;
    int price;

    BooksInfo(String title, int quantity, int price) {
        this.title = title;
        this.quantity = quantity;
        this.price = price;
    }
}

class CategoryAuthorWithCount {
    String category;
    String author;
    int count;

    CategoryAuthorWithCount(String category, String author, int count) {
        this.category = category;
        this.author = author;
        this.count = count;
    }
}


class Book implements IBook {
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

class LibrarySystem implements ILibrarySystem {

    private Map<IBook, Integer> _books = new HashMap<IBook, Integer>();

    public void addBook(IBook book, int quantity){
        Integer curr = _books.get(book);            // ★ na mile to null (int me daala to crash)
        _books.put(book, curr == null ? quantity : curr + quantity);
    }

    public void removeBook(IBook book, int quantity){
        Integer curr = _books.get(book);
        if(curr == null) return;
        int left = curr-quantity;
        if(left <= 0){
            _books.remove(book);
        }else{
            _books.put(book, left);
        }
    }

    public int calculateTotal(){
        int total = 0;
        for(Map.Entry<IBook, Integer> e : _books.entrySet()){
            total += e.getKey().getPrice() * e.getValue();
        }
        return total;
    }

    public Map<String, Integer> categoryTotalPrice(){
        Map<String, Integer> res = new TreeMap<String, Integer>();     // ★ TreeMap = category ke order me
        for(Map.Entry<IBook, Integer> e : _books.entrySet()){
            String cat = e.getKey().getCategory();
            int val = e.getKey().getPrice() * e.getValue();
            Integer curr = res.get(cat);
            res.put(cat, curr == null ? val : curr + val);
        }
        return res;
    }

    public List<BooksInfo> booksInfo(){
        List<Map.Entry<IBook, Integer>> entries = new
        ArrayList<Map.Entry<IBook, Integer>>(_books.entrySet());

        Collections.sort(entries, new Comparator<Map.Entry<IBook, Integer>>() {
            public int compare(Map.Entry<IBook, Integer> a, Map.Entry<IBook, Integer> b){
                int c = a.getKey().getTitle().compareTo(b.getKey().getTitle());
                if(c != 0){
                    return c;
                }
                return a.getValue().compareTo(b.getValue());   // title same -> quantity se
            }
        });

        List<BooksInfo> res = new ArrayList<BooksInfo>();
        for(Map.Entry<IBook, Integer> e : entries){
            res.add(new BooksInfo(e.getKey().getTitle(), e.getValue(), e.getKey().getPrice()));
        }
        return res;
    }

    public List<CategoryAuthorWithCount> categoryAndAuthorWithCount(){
        Map<String, Map<String, Integer>> grouped = new TreeMap<String, Map<String, Integer>>();

        for(Map.Entry<IBook, Integer> e : _books.entrySet()){
            String cat = e.getKey().getCategory();
            String auth = e.getKey().getAuthor();

            Map<String, Integer> inner = grouped.get(cat);
            if(inner == null){                      // ★ andar ka map khud banao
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

public class PayPal_Library {
    public static void main(String[] args) throws IOException{
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        PrintWriter out = new PrintWriter(System.out);

        ILibrarySystem librarySystem = new LibrarySystem();
        int bCount = Integer.parseInt(br.readLine().trim());
        for (int i = 1; i <= bCount; i++) {
            String[] a = br.readLine().trim().split(" ");
            IBook e = new Book();
            e.setId(Integer.parseInt(a[0]));
            e.setTitle(a[1]);
            e.setAuthor(a[2]);
            e.setCategory(a[3]);
            e.setPrice(Integer.parseInt(a[4]));

            librarySystem.addBook(e, Integer.parseInt(a[5]));
        }

        out.println("Book Info:");
        List<BooksInfo> booksInfo = librarySystem.booksInfo();
        for (BooksInfo entry : booksInfo) {
            String title = entry.title;
            int quantity = entry.quantity;
            int price = entry.price;
            out.println("Book Name:" + title + ", Quantity:" + quantity + ", Price:" + price);
        }

        out.println("Category Total Price:");
        Map<String, Integer> categoryTotalPrice = librarySystem.categoryTotalPrice();
        for (Map.Entry<String, Integer> entry : categoryTotalPrice.entrySet()) {
            String category = entry.getKey();
            int totalPrice = entry.getValue();
            out.println("Category:" + category + ", Total Price:" + totalPrice);
        }

        List<CategoryAuthorWithCount> categoryAndAuthorWithCount = librarySystem.categoryAndAuthorWithCount();
        out.println("Category And Author With Count:");
        for (CategoryAuthorWithCount entry : categoryAndAuthorWithCount) {
            String category = entry.category;
            String author = entry.author;
            int count = entry.count;
            out.println("Category:" + category + ", Author:" + author + ", Count:" + count);
        }

        int total = librarySystem.calculateTotal();
        out.println("Total Price: " + total);

        out.flush();
        out.close();
    }
}

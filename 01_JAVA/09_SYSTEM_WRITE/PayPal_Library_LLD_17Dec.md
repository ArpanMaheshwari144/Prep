# PayPal OA (Sr. Java Developer CL6, HackerRank, 17-Dec) — Library LLD

> Test: 60 min, 6 sawaal (Spring Boot adv 1 · REST API adv 2 · Java int 1 · PS adv 1 · PS int 1).
> Ye LLD wala hissa. Test ne `IBook`, `ILibrarySystem`, `BooksInfo`, `CategoryAuthorWithCount` aur `main` diye the; `Book` + `LibrarySystem` ke method khud likhne the.
> Motu bhai (17-Dec): "logic kuch nahi, bas for loop, map, conversion; par kod bahut bada, akela ye 1-1.5 ghante ka. Book class bhi deni chahiye thi."
> Khaas: `Book` Map ki KEY hai, isliye `equals` / `hashCode` id se.
> Ye copy test ke baad motu bhai ne dobara likhi; isme do method ke naam jaan-boojh ke halke badle (`categortTotalPrice`, `categoryAuthorWithCount`), interface se milao to `categoryTotalPrice`, `categoryAndAuthorWithCount`.

```java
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


    public boolean equals(Object o){
        if(this == o) return true;
        if(! (o instanceof Book)) return false;
        return id == ((Book) o).id;
    }


    public int hashCode(){
        return id;
    }
}

class LibrarySystem implements ILibrarySystem {

    private Map<IBook, Integer> _books = new HashMap<IBook, Integer>();

    public void addBook(IBook book, int quantity){
        Integer curr = _books.get(book);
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

    public Map<String, Integer> categortTotalPrice(){
        Map<String, Integer> res = new TreeMap<String, Integer>();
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
                return a.getValue().compareTo(b.getValue());
            }
        });

        List<BooksInfo> res = new ArrayList<BooksInfo>();
        for(Map.Entry<IBook, Integer> e : entries){
            res.add(new BooksInfo(e.getKey().getTitle(), e.getValue(), e.getKey().getPrice()));
        }
        return res;
    }

    public List<CategoryAuthorWithCount> categoryAuthorWithCount(){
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

public class Solution {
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
```

## DSA wala sawaal (isi test me)
1 se n tak ke number ka mix (jaise `[5, 3, 2, 1, 4]`), sort karna hai kam se kam operation me.
- Shift: poora array ek jagah left ghumao (pehla peeche).
- Swap: koi bhi 2 element badlo.
- Shart: ek baar swap kiya to uske baad shift nahi (pehle shift, phir swap).
- `[5,3,2,1,4]`: 1 shift -> `[3,2,1,4,5]`, phir 3 aur 1 swap = 2 operation.
- Tareeka (motu bhai): har possible shift count try karo, total (shift + swap) ka minimum.

# Status code: galti kiski hai?

## DSA wale chaar (pehle ye)

Phone ne kuch maanga, server jawab ke upar ek number likh deta hai. Ye number Spring khud likhta hai, method dekh ke.

```
         server pe                      Binary Search me
400      input hi galat                 Invalid Testcase (k = 0, constraint 1 <= k)     code chala hi nahi
404      mila nahi                      return -1
200      mil gaya                       return mid
500      code phat gaya                 segmentation fault
```

**400 ya 500, farak kaise?** DSU me node 1 se n the, `parent` ka size `n` rakha, code phat gaya. Input bilkul sahi tha, galti hamare code ki. Wo **500** hai. `k = 0` diya hota to galti bhejne wale ki, wo **400**.

| Test me dikha | Matlab | Kya chhoota |
|---|---|---|
| expected 200, but was 500 | beech me phat gaya | log me line number, wahi line |
| expected 404, but was 500 | "mila nahi" wala `if` likha hi nahi | `if (u == null)`, yaani `.orElseThrow(...)` |
| expected 400, but was 200 | galat input andar ghus gaya | constraint (`@NotBlank`, `@Min`) ya `@Valid` |

```java
repo.findById(999).orElseThrow(...)     // mila to do, nahi mila to 404      chhota sa if else
repo.findById(999).orElse(null)         // null de diya, aage u.getName() pe phata      500
```

## Toll ki kahani

Gaadi toll pe aayi:

```
tag theek hai               gate khula                       2..    sab theek
tag laga hi nahi            "tag lagwa ke aao"               4..    gaadi wala harami hai
toll ki machine jal gayi    gate atak gaya                   5..    machine kharab hai
```

**Pehla number hi bata deta hai galti kiski hai.** 4 = bhejne wale ki. 5 = hamari.

## Pattern: `expected 400, but was 500`

```
expected: <400>  but was: <500>
```

`expected` = test likhne wale ka hard coded sahi jawab (README ke niyam se). `but was` = tere code ne jo diya, DSA wala `got`.

Matlab: bolna chahiye tha "gaadi wala harami hai", machine boli "main kharab hoon".

**Machine ne jhooth kyun bola?** Uske paas ek parchi chipki hai, upar se neeche dekhti hai:

```
tag ka paisa khatam      ->  4
gaadi blacklist me       ->  4
baaki kuch bhi           ->  5
```

Bina tag wali gaadi aayi. Uski line parchi me hai hi nahi, to sabse last wali pe gayi: 5. Lower bound jaisa, nahi mila to `end()`.

**Ilaaj:** parchi me ek line jodo, `tag laga hi nahi -> 4`.

## Code me parchi kahan hai

`@RestControllerAdvice` wali file. usercrud me `GlobalExceptionHandler`:

```java
@ExceptionHandler(UserNotFoundException.class)       // user mila nahi     -> 404
@ExceptionHandler(IllegalArgumentException.class)    // galat value        -> 400
@ExceptionHandler(Exception.class)                   // baaki kuch bhi     -> 500
```

Naam khaali bheja to 500 aaya, kyunki uski line nahi thi. Ye jodi to 400 (chala ke dekha):

```java
@ExceptionHandler(MethodArgumentNotValidException.class)      // @Valid fail  -> 400
```

Ye lamba naam yaad nahi karna. **Log me jo naam likha aaye, wahi copy karke parchi me daalo.**

> **500 aaye jahan 4 wala aana tha = parchi me line chhooti hai. `@RestControllerAdvice` wali file kholo.**

## Ek nazar: kaunsa number kab

```
GET     lao               200
POST    naya banao        201
PUT     poora badlo       200
PATCH   ek hissa badlo    200
DELETE  hatao             204  (khaali jawab)

400   form galat bhara          naam khaali, tuta JSON, /users/abc
401   tu kaun hai?              login nahi
403   pata hai kaun, ijazat nahi
404   mila nahi
405   URL sahi, GET / POST galat
415   JSON chahiye tha, text bhej diya
500   code phata
```

Data kahan se aata: `/users/5` = `@PathVariable` · `/users?age=25` = `@RequestParam` · JSON body = `@RequestBody`

# FAIL dikha, ab kahan dekhun?

```
expected = hard coded sahi jawab           but was = mere code ne jo diya  (DSA ka got)
```

## Paanch pattern, sab DSA wale

| Test me dikha | DSA me kya hota | Spring me kya chhoota | File |
|---|---|---|---|
| **PURANA** aaya: expected 9999, but was 8888 | vector bina `&` ke bheja, andar badla, bahar purana | `repo.save(user)` | Service |
| **KHAALI** aaya: expected 9999, but was null | `ans[2]` bhara hi nahi, 0 reh gaya | `user.setPhone(...)` | Service |
| **500** aaya jahan 404 aana tha | `return -1` likha hi nahi, code phat gaya | `if (u == null)`, yaani `.orElseThrow(...)` | Service |
| **GINTI** galat: expected 2, but was 3 | loop me `if` nahi lagaya, sab gin liye | query me shart, jaise `status <> 'CANCELLED'` | Repository |
| **SAARE** test laal, app chalu hi nahi | compile error, ek bhi test nahi chala | `@Service` / `@Repository` | jiska naam error me likha |

**Purana = save. Khaali = set.**

## 1. Purana aaya: `save()` Spring ka `&` hai

```cpp
void badlo(vector<int> nums) { nums[0] = 9; }      // & nahi, photocopy pe badla
badlo(nums);   cout << nums[0];                    // 8, purana
```

```java
User user = repo.findById(5).orElseThrow(...);     // register se parchi pe utaara
user.setPhone("9999");                             // parchi pe badla
repo.save(user);                                   // register me chadhaya   <- ye chhoota to purana hi dikhega
```

Upar `@Transactional` ho to `save()` ke bina bhi chadh jaata hai (dirty checking).

Photocopy kabhi jaan-boojh ke chahiye: Shift phir Swap me `cyclicSort(vector<int> arr)`, `&` nahi. Lagaya to asli array badal jaata aur agle shift ka jawab galat.

## 5. App chalu hi nahi

```
required a bean of type 'PaymentService' that could not be found
```

Dukaan khulni thi, paise wale ke gale me badge nahi tha, manager ne andar nahi aane diya. `PaymentService` ke upar `@Service`.

## Kram

1. `expected` aur `but was` padho: purana, khaali, 500, ya ginti?
2. README me wahi niyam dhoondho, karna kya tha.
3. URL ka tukda search karo -> Controller -> Service -> Repository.
4. 500 ho to log me exception ka naam + `UserService.java:42` = line 42.
5. Chhota fix, saare test dobara. Test file mat badlo.

Status code (400, 404, 500) ki kahani = [03 status code](../02_API/03_status_code.md)

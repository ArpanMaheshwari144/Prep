# 21 OA SIMULATION

Yahan sirf ASLI OA ke simulation / niyam wale sawaal aate hain (Telstra jaise). Claude khud sawaal nahi banata. Har sawaal C++ me, stub + tests.

Isme koi pattern nahi hota. Jeet = shart sahi padhna + chhupa niyam pakadna.

## Pehchaan: simulation hai ya chhupa DSA? (16-Dec, Telstra se seekha)

> motu bhai (16-Dec shaam): "DSA me do hi tarah ke sawaal: pattern aata hai to turant daalo; nahi aata to BRUTE. Constraints tab dekho jab brute haath me ho, uske bina constraints kuch nahi karte, ulta uljhaate."

1. **Pehle sirf teen cheez: shart, input, output.** Poora sawaal padh ke darna nahi.
2. **Pattern nahi aaya -> brute** (00_SHURUAAT/02_BRUTE.md ke teen sawaal: ek cheez ya order? kaunsa khaana? X, Y, shart). Ek chhote input pe dry run.
3. **Brute ke BAAD constraints.** n chhota (~1000) = brute kaafi. n bada (10^5+) = do loop (10^10) nahi chalega -> brute ko dekho, baar-baar SAME kya (soldiers: jeetne wala hamesha kinare pe) -> pattern.
4. **Jawab ki shakal.** BS on answer tabhi jab poora sawaal EK number maange (sabse kam / sabse zyada) aur seedhi line ho (X chala to X+1 bhi). Har element ka alag jawab = BS on answer nahi.
5. **Niyam ki lambi list** (3 guna, barabar pe bada, koi nahi to 0) = niyam sahi padhna zaroori. Par constraints bade hon to niyam ke neeche pattern bhi hai.

Telstra ka soldiers sawaal: upar se niyam ki list, par n = 10^5. Isliye 02 wala file.

## Kadam (har sawaal pe)

1. **Sawaal 2 baar padho.** Har shart copy pe alag line me, number daal ke (1, 2, 3...).
2. **Sample haath se copy pe chalao.** Jawab sample se milao. Na mile = shart galat padhi.
3. **Chhupe niyam khud likho:**
   - barabar (tie) pe kya?
   - koi na mile to kya (0, -1, khaali)?
   - khud ko gin sakte ya nahi?
   - `<` hai ya `<=`?
4. **Seedha loop / simulation likho.** Chalaak tareeka nahi, pehle sahi jawab.
5. **Fail test aaye to uska input dekho.** Usme jo chhupa niyam hai, wahi pakdo (Telstra me tie wala aise hi mila).

## Sawaal

| # | Sawaal | Kahan aaya |
|---|---|---|
| 01 | Strength of Soldiers (do loop, 9/9) | Telstra iMocha, 16-Dec |
| 02 | Strength of Soldiers, n = 10^5 | Telstra iMocha, 16-Dec |

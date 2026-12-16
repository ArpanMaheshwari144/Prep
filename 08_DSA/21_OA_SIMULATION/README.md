# 21 OA SIMULATION

Yahan sirf ASLI OA ke simulation / niyam wale sawaal aate hain (Telstra jaise). Claude khud sawaal nahi banata. Har sawaal C++ me, stub + tests.

Isme koi pattern nahi hota. Jeet = shart sahi padhna + chhupa niyam pakadna.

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
| 01 | Strength of Soldiers | Telstra iMocha, 16-Dec |

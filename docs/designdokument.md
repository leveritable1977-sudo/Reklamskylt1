# Designdokument – Reklamskylt (`Reklamskylt1`)

## 1. Syfte och arkitekturöversikt

`Reklamskylt1` är ett terminalbaserat system i standard **C++17** som simulerar en digital reklamskylt. Koden är uppdelad i gränssnitt och implementation i `include/` och `src/` och byggs med `Makefile` med flaggorna `-Wall -Wextra -Wpedantic` utan varningar (`REQ 10`).

Huvudkomponenterna samverkar enligt följande flöde:

1. **Start och filinläsning (`REQ 01`, `REQ 08`, `REQ 09`, `REQ 11`)**: Kundposter med namn, vikt och meddelanden läses in från `kunder.txt`. Ogiltiga vikter (`0`, negativa tal som `-100` eller icke-numerisk text), tomma meddelandelistor (både i `;`- och `|`-avgränsat format), konfliktmarkörer (`<<<<<<< HEAD`, `=======`, `>>>>>>> main`), rader utan avgränsare samt avklippta/ofullständiga poster avvisas eller hoppas över med tydliga felmeddelanden. Om filen är tom (`0 byte`) eller inga giltiga kunder återstår efter filtrering skriver programmet ut felmeddelande och avslutar säkert utan att öppna menyn eller orsaka division med noll.
2. **Huvudloop och meny (`REQ 06`, `REQ 09`, `REQ 11`)**: `Meny` driver en iterativ loop där användaren kan visa alla kunder och meddelanden, köra enskild visning, köra simulering av `N` visningar, visa statistik för aktuell körning eller avsluta kontrollerat (`0`). Ogiltig menyindata (`abc`, `99`) och ogiltigt simuleringsantal (`0` eller `-5`) fångas utan krasch eller oändlig loop.
3. **Urval, visning och statistik (`REQ 02`–`REQ 05`, `REQ 07`)**: `Reklamskylt` väljer kund slumpmässigt viktat efter kundens vikt, undviker att samma kund väljs två gånger i följd när fler än en giltig kund finns, väljer ett av kundens meddelanden, presenterar kund, meddelande och avsedd visningstid utan 20 sekunders realtidsväntan samt uppdaterar statistikräknaren.

---

## 2. Jämförelse av algoritmer och designval

### Viktat slumpurval utan direkt upprepning (`REQ 02`, `REQ 03`)
- **Vald metod – Filtrerad kumulativ viktning:** Vid varje urval summeras vikterna för alla giltiga kunder utom den senast valda kunden (när fler än en kund finns), och ett slumpvärde väljs inom den filtrerade totalvikten. Metoden ger $O(N)$ tidsåtgång per urval (där $N$ är antalet kunder) i ett enda deterministiskt steg utan risk för oändlig loop.
- **Alternativ – Rejection sampling:** Programmet drar först viktat bland samtliga kunder och gör om dragningen om samma kund slumpas fram igen. Det är enkelt vid få kunder och jämna vikter, men kräver fler omförsök vid starkt dominerande vikter och kan orsaka oändlig loop om en ensam kund finns eller om upprepningsvillkoret saknar spärr. Filtrerad viktning valdes för jämn prestanda och tydlig regelkontroll.

### Moduluppdelning (`Kund`, `Reklamskylt`, `Meny`) (`REQ 06`, `REQ 10`)
- **Vald design – Separata ansvarsområden:** `Kund` kapslar in kunddata och validering, `Reklamskylt` hanterar filinläsning, viktat urval, presentation och statistik, och `Meny` hanterar terminalmeny samt indatavalidering. Det ger tydlig läsbarhet, enkel testbarhet av domänlogiken och god underhållbarhet.
- **Alternativ – Menyloopen i `Reklamskylt`:** Sparar filer initialt men blandar terminal-I/O med affärs- och urvalslogik, vilket gör enskild testning och framtida ändringar svårare.

---

## 3. Klasser och moduler

| Modul / Fil                                                 | Ansvar                                                                                                                               | Kopplade krav               |
| :---------------------------------------------------------- | :----------------------------------------------------------------------------------------------------------------------------------- | :-------------------------- |
| `Kund` (`include/Kund.hpp`, `src/Kund.cpp`)                 | Lagrar kundens namn, vikt och lista med annonsmeddelanden samt validerar och exponerar kunddata och meddelanden.                      | `REQ 01`, `REQ 02`, `REQ 04`, `REQ 08`, `REQ 09` |
| `Reklamskylt` (`include/Reklamskylt.hpp`, `src/Reklamskylt.cpp`) | Hanterar kundsamling, filinläsning och radvalidering från `kunder.txt`, viktat slumpurval utan direkt upprepning, meddelandeval och statistik. | `REQ 01`–`REQ 05`, `REQ 07`–`REQ 09` |
| `Meny` (`include/Meny.hpp`, `src/Meny.cpp`)                 | Hanterar terminalmeny, indatavalidering för menyval och simuleringsantal samt anrop till visning, simulering, statistik och avslut.     | `REQ 01`, `REQ 06`, `REQ 07`, `REQ 09`, `REQ 11` |
| `main` (`src/main.cpp`)                                     | Startar applikationen, initierar `Reklamskylt` med `kunder.txt`, avbryter säkert om inläsning misslyckas och startar `Meny`.         | `REQ 09`, `REQ 10`, `REQ 11` |
| `Makefile`                                                  | Bygger projektet i C++17 med `-Wall -Wextra -Wpedantic` mot `include/` och `src/`.                                                   | `REQ 10`                    |

---

## 4. Viktade regler, visning och statistik

- **Viktat slumpurval (`REQ 02`)**: Sannolikheten att en kund väljs är proportionell mot kundens vikt (till exempel cirka fem gånger högre andel visningar för vikt `5000` än för vikt `1000` över längre körningar, med hänsyn till regeln om utebliven direkt upprepning).
- **Ingen direkt upprepning (`REQ 03`)**: När fler än en giltig kund finns registrerad får samma kund inte väljas två visningar i rad – varken vid enstaka visningar över tid eller i en simulerad serie.
- **Meddelandeval och presentation (`REQ 04`, `REQ 05`)**: Efter kundval väljs ett av kundens meddelanden och skrivs ut tillsammans med kundnamn och avsedd visningstid direkt utan realtidspaus (såsom 20 sekunders väntan).
- **Statistik (`REQ 07`)**: Varje kunds antal valda visningar ackumuleras under pågående körning efter både enskilda visningar och simuleringar (`1000`, `5000`, `10000` visningar), och alla registrerade kunder visas i statistikvyn.

---

## 5. Minneshantering och felhantering

- **Modern C++17 (`REQ 10`, `REQ 11`)**: Samlingar och ägarskap hanteras med standardbehållare och smarta pekare (`std::vector`, `std::unique_ptr`) i stället för manuella råa pekare eller globala tillstånd som riskerar läckor. Vid avslut avbryts huvudloopen kontrollerat och resurser frigörs vid scope-utgång.
- **Robusta kantfall (`REQ 08`, `REQ 09`, `REQ 11`)**:
  - Saknad eller tom fil (`0 byte`) ger tydligt felmeddelande (`"Inga giltiga kunder hittades i kunder.txt"` / `"Kunde inte läsa kundfilen: kunder.txt"`) och avslutar applikationen säkert innan menyn öppnas.
  - Konfliktmarkörer (`<<<<<<< HEAD`, `=======`, `>>>>>>> main`), rader utan avgränsare och avklippta/ofullständiga poster filtreras bort eller ignoreras utan att skapa trasiga kundposter.
  - Rader med vikt $\le 0$ (`0`, `-100`), icke-numerisk vikt eller tom meddelandelista (i både `;`- och `|`-format) loggas med radnummer och ignoreras kontrollerat; om inga giltiga kunder återstår avslutas programmet säkert.
  - Ogiltig meny- eller simuleringsinmatning fångas med felmeddelande och bevarat programtillstånd.

---

## 6. Koppling till testfall och spårbarhetsmatris

Designen verifieras genom testfallen i `docs/testfall.md` och `docs/sparbarhetsmatris.md` samt testloggen i `data/testresultat.txt`:

- **Listning av kunder och annonser (`TC01`)**: Verifierar `REQ 01`, `REQ 09`, `REQ 12` (`5` kunder, `12` meddelanden).
- **Enskild visning (`TC02`)**: Verifierar `REQ 02`, `REQ 04`, `REQ 05`, `REQ 06`.
- **Simulering utan direkt upprepning och statistik (`TC03`)**: Verifierar `REQ 03`, `REQ 06`, `REQ 07`, `REQ 12` (`1000` simulerade visningar, totalt `1001` inklusive `TC02`).
- **Viktad fördelning (`TC04`)**: Verifierar `REQ 02`, `REQ 07`, `REQ 12` (längre simuleringar vid `5000` och `10000` visningar med vikterna `5000`, `4000`, `3000`, `1500` och `1000`).
- **Ogiltig och ofullständig kunddata (`TC05`, inkl. kompletterande Del 1–4)**: Verifierar `REQ 08`, `REQ 09`, `REQ 11`, `REQ 12` (tom meddelandelista i `;`- och `|`-format, ogiltiga vikter `0` och `-100`, konfliktmarkörer, rad utan avgränsare, tom `0 byte`-fil samt avklippt/ofullständig post).
- **Ogiltig meny- och simuleringsindata (`TC06`)**: Verifierar `REQ 06`, `REQ 09` (`abc`, `99`, `0`, `-5`).
- **Strikt bygge och avslut (`TC07`)**: Verifierar `REQ 10`, `REQ 11` (`make` med C++17 och `-Wall -Wextra -Wpedantic` samt kontrollerat avslut via menyval `0`).
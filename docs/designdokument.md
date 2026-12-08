<<<<<<< HEAD
# Designdokument – Reklamskylt (`Reklamskylt1`)

## 1. Syfte och arkitekturöversikt
`Reklamskylt1` är ett terminalbaserat system i standard **C++17** som simulerar en digital reklamskylt. Koden är uppdelad i gränssnitt och implementation i `include/` och `src/` och byggs med `Makefile` med flaggorna `-Wall -Wextra -Wpedantic` utan varningar (`REQ 10`).

Huvudkomponenterna samverkar enligt följande flöde:
1. **Start och filinläsning (`REQ 01`, `REQ 08`, `REQ 09`)**: Kundposter med namn, vikt och meddelanden läses in från `kunder.txt`. Ogiltiga vikter (`0`, negativa tal eller icke-numerisk text), tomma meddelandelistor eller felformaterade rader avvisas eller hanteras säkert utan krasch eller division med noll.
2. **Huvudloop och meny (`REQ 06`, `REQ 09`, `REQ 11`)**: `Meny` driver en iterativ loop där användaren kan visa alla kunder och meddelanden, köra enskild visning, köra simulering av `N` visningar, visa statistik för aktuell körning eller avsluta kontrollerat (`0`). Ogiltig menyindata och ogiltigt simuleringsantal (`0` eller negativa tal) fångas utan krasch eller oändlig loop.
3. **Urval, visning och statistik (`REQ 02`–`REQ 05`, `REQ 07`)**: `Reklamskylt` väljer kund slumpmässigt viktat efter kundens vikt, undviker att samma kund väljs två gånger i följd när fler än en giltig kund finns, väljer ett av kundens meddelanden, presenterar kund, meddelande och avsedd visningstid utan 20 sekunders realtidsväntan samt uppdaterar statistikräknaren.

---

## 2. Klasser och moduler

| Modul / Fil | Ansvar | Kopplade krav |
| :--- | :--- | :--- |
| `Kund` (`include/Kund.hpp`, `src/Kund.cpp`) | Lagrar kundens namn, vikt och lista med annonsmeddelanden samt validerar/exponerar kunddata och meddelanden. | `REQ 01`, `REQ 02`, `REQ 04`, `REQ 08`, `REQ 09` |
| `Reklamskylt` (`include/Reklamskylt.hpp`, `src/Reklamskylt.cpp`) | Hanterar kundsamling, filinläsning från `kunder.txt`, viktat slumpurval utan direkt upprepning, val av meddelande, visningspresentation och körningsstatistik. | `REQ 01`–`REQ 05`, `REQ 07`–`REQ 09` |
| `Meny` (`include/Meny.hpp`, `src/Meny.cpp`) | Hanterar terminalmeny, indatavalidering för menyval och simuleringsantal samt anrop till visning, simulering, statistik och avslut. | `REQ 01`, `REQ 06`, `REQ 07`, `REQ 09`, `REQ 11` |
| `main` (`src/main.cpp`) | Startar applikationen, initierar `Reklamskylt` med `kunder.txt` och `Meny`, samt säkerställer kontrollerat avslut och resursfrigöring. | `REQ 09`, `REQ 10`, `REQ 11` |
| `Makefile` | Bygger projektet i C++17 med `-Wall -Wextra -Wpedantic` mot `include/` och `src/`. | `REQ 10` |

---

## 3. Viktade regler, visning och statistik

* **Viktat slumpurval (`REQ 02`)**: Sannolikheten att en kund väljs är proportionell mot kundens vikt (till exempel cirka fem gånger högre andel visningar för vikt `5000` än för vikt `1000` över längre körningar).
* **Ingen direkt upprepning (`REQ 03`)**: När fler än en giltig kund finns registrerad får samma kund inte väljas två visningar i rad – varken vid enstaka visningar över tid eller i en simulerad serie.
* **Meddelandeval och presentation (`REQ 04`, `REQ 05`)**: Efter kundval väljs ett av kundens meddelanden och skrivs ut tillsammans med kundnamn och avsedd visningstid direkt utan realtidspaus (såsom 20 sekunders väntan).
* **Statistik (`REQ 07`)**: Varje kunds antal valda visningar ackumuleras under pågående körning efter både enskilda visningar och simuleringar, och alla registrerade kunder visas i statistikvyn.

---

## 4. Minneshantering och felhantering

* **Modern C++17 (`REQ 10`, `REQ 11`)**: Samlingar och ägarskap hanteras med standardbehållare och smarta pekare (`std::vector`, `std::unique_ptr`) i stället för manuella råa pekare eller globala tillstånd som riskerar läckor. Vid avslut avbryts huvudloopen kontrollerat och resurser frigörs vid scope-utgång.
* **Robusta kantfall (`REQ 08`, `REQ 09`)**: Saknad `kunder.txt`, korrupta rader, vikt mindre än eller lika med `0` eller icke-numerisk vikt, tom meddelandelista samt ogiltig meny- eller simuleringsinmatning hanteras med tydliga felmeddelanden och bevarat programtillstånd.

---

## 5. Koppling till testfall och spårbarhetsmatris

Designen verifieras genom testfallen i `docs/testfall.md` och `docs/sparbarhetsmatris.md`:

* **Listning av kunder och annonser (`TC01`)**: Verifierar `REQ 01`, `REQ 09`, `REQ 12`.
* **Enskild visning (`TC02`)**: Verifierar `REQ 02`, `REQ 04`, `REQ 05`, `REQ 06`.
* **Simulering utan direkt upprepning och statistik (`TC03`)**: Verifierar `REQ 03`, `REQ 06`, `REQ 07`, `REQ 12` (till exempel `1000` visningar).
* **Viktad fördelning (`TC04`)**: Verifierar `REQ 02`, `REQ 07`, `REQ 12` (jämförelse av vikter som `5000` mot `1000`).
* **Ogiltig kunddata (`TC05`)**: Verifierar `REQ 08`, `REQ 09`, `REQ 12` (tom meddelandelista, ogiltig vikt).
* **Ogiltig meny- och simuleringsindata (`TC06`)**: Verifierar `REQ 06`, `REQ 09`.
* **Strikt bygge och avslut (`TC07`)**: Verifierar `REQ 10`, `REQ 11` (`make` med `-Wall -Wextra -Wpedantic` och avslut via menyval).
=======
# Designdokument – Reklamskylt

## Översikt
Objektorienterad simulering av en digital reklamskylt i C++17 med kundhantering, viktad annonsvisning och menyflöde.

## Huvudklasser och ansvar
- **Kund**: Lagrar kunddata och annonsvikt.
- **Reklamskylt**: Hanterar annonser och viktat slumpmässigt urval över simuleringar.
- **Annonsvisning**: Ansvarar för visningslogik och utskrift av vald annons.
- **Meny**: Hanterar användarval och flöde i terminalen.

## Data och flöde
- Kunddata läses in från fil (`kunder.txt`).
- Viktad slumpning styr sannolikheten för varje annons utan direkt upprepning i följd.
>>>>>>> origin/main

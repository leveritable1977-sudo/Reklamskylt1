# Kravspecifikation – Reklamskylt (Reklamskylt1)

## 1. Syfte och omfattning

Detta dokument beskriver kraven och verifieringskriterierna för en digital reklamskylt skriven i standard C++17. Systemet hanterar annonskunder, kundernas vikter och meddelanden, viktat slumpurval utan direkta upprepningar mellan kunder, visningspresentation, simulering av flera visningar, statistik, felhantering av ogiltig och ofullständig data samt menyhantering (`Kund`, `Reklamskylt`, `Meny` i `include/` och `src/`).

---

## 2. Funktionella, felhanterande och testbara krav

### REQ 01 – Visa samtliga kunder, vikt och meddelanden
Programmet ska kunna lista samtliga registrerade kunder tillsammans med deras vikt (betalning/relativ vikt) och deras tillhörande annonsmeddelanden.

### REQ 02 – Viktat slumpurval efter betalning/vikt
Programmet ska välja en kund slumpmässigt med kundens vikt som relativ vikt, så att en kund med högre vikt över tid får en proportionellt större andel visningar (till exempel ska en kund med vikten `5000` över tid få ungefär fem gånger så stor andel visningar som en kund med vikten `1000`, med hänsyn till regeln om utebliven direkt upprepning).

### REQ 03 – Ingen direkt upprepning av samma kund
När det finns fler än en kund ska programmet inte välja samma kund två gånger i följd – varken vid enstaka visningar eller under en längre simulerad körning.

### REQ 04 – Val av kundens meddelande
När en kund har valts ska programmet välja ett av den kundens meddelanden som ska visas på reklamskylten.

### REQ 05 – Presentation av visning och visningstid
Varje visning ska presentera vald kund, valt meddelande samt avsedd visningstid. Programmet ska inte behöva vänta i realtid (till exempel tjugo sekunder) under visningen.

### REQ 06 – Menyflöden: enskild visning, simulering, statistik och avslut
Användaren ska via menyn kunna:

- genomföra en enskild visning,
- köra en serie simulerade visningar där antalet visningar ges som indata,
- visa statistik, och
- avsluta programmet.

### REQ 07 – Statistik under aktuell körning
Statistiken ska visa hur många gånger varje kund har valts under den aktuella körningen och uppdateras korrekt efter både enskilda visningar och simulerade serier. Alla registrerade kunder ska kunna väljas och synas i statistiken.

### REQ 08 – Hantering av tomma meddelandelistor och ogiltiga vikter
Kunder med tomma meddelandelistor eller ogiltiga vikter (till exempel `0`, negativa tal som `-100` eller icke-numeriska/felformaterade värden i `kunder.txt`) ska avvisas eller hanteras kontrollerat utan krasch, division med noll eller korrupt tillstånd.

### REQ 09 – Filinläsning (`kunder.txt`) och indatavalidering i meny
Programmet ska läsa in kunder, vikter och meddelanden från `kunder.txt` vid start, hantera saknad eller tom fil (`0 byte`), avklippta/ofullständiga poster, konfliktmarkörer (`<<<<<<<`, `=======`, `>>>>>>>`) eller rader utan giltiga avgränsare säkert – och avsluta kontrollerat utan att öppna menyn om inga giltiga kunder återstår – samt validera menyval och simuleringsantal så att ogiltig inmatning inte kraschar programmet.

### REQ 10 – Modularitet, modern C++-minneshantering och strikt bygge
Koden ska vara uppdelad i tydliga klasser (`Kund`, `Reklamskylt`, `Meny` i `include/` och `src/`), använda modern C++17-minneshantering (`std::vector`, `std::unique_ptr`) utan minnesläckor samt bygga med `Makefile` och flaggorna `-Wall -Wextra -Wpedantic` utan varningar.

### REQ 11 – Kontrollerad avslutning av programmet
Programmet ska köras i en iterativ huvudloop och avslutas kontrollerat när användaren väljer avslut i menyn (samt vid felaktig/tom kundfil vid uppstart), med korrekt frigöring av resurser innan programmet avslutas.

### REQ 12 – Verifiering och minsta testkrav
Systemet ska kunna verifieras genom testning som minst bekräftar att:

- programmet kan visa alla kunder och deras meddelanden,
- ingen kund visas två gånger i följd i en längre simulerad körning (när fler än en kund finns),
- alla giltiga kunder kan väljas och statistiken uppdateras korrekt,
- längre simuleringar (till exempel `1000`, `5000` och `10000` visningar) ger en rimlig fördelning i förhållande till vikterna (utan krav på exakt matematisk fördelning i en enskild slumpmässig körning), och
- tomma meddelandelistor, ogiltiga vikter (`0`, `-100`), tom fil (`0 byte`), avklippta poster och konfliktmarkörer avvisas eller hanteras kontrollerat.

---

## 3. Översiktstabell – Hur kraven och testningen hänger ihop

| Område                    | Krav                      | Hur de hänger ihop                                                                                                                                   |
| :------------------------ | :------------------------ | :--------------------------------------------------------------------------------------------------------------------------------------------------- |
| Kundregister & Visning    | REQ 01, REQ 09, REQ 12    | Läser in kunder från `kunder.txt` och visar samtliga kunder, vikter och meddelanden.                                                                 |
| Viktat urval & Regler     | REQ 02–04, REQ 12         | Väljer kund viktat efter betalning/vikt, förbjuder samma kund två gånger i rad vid fler än en kund och väljer ett av kundens meddelanden.             |
| Visning & Tid             | REQ 05                    | Presenterar kund, meddelande och avsedd visningstid utan 20 sekunders realtidsväntan.                                                                 |
| Meny & Simulering         | REQ 06–07, REQ 09, REQ 12 | Stöder enskild visning, simulering av `N` visningar (`1000`, `5000`, `10000`), statistik för aktuell körning och avslut med indatavalidering.            |
| Fel- & Kantfallshantering | REQ 08–09, REQ 12         | Avvisar eller hanterar tomma meddelandelistor, ogiltiga vikter (`0`, `-100`), tom fil, avklippta poster, konfliktmarkörer och ogiltig menyindata.     |
| Arkitektur & Avslut       | REQ 10–11                 | Modulär C++17-kod med `std::vector`/`std::unique_ptr`, `-Wall -Wextra -Wpedantic` via `Makefile` och kontrollerat avslut vid uppstart och i meny.      |

---

## 4. Sammanfattning

Programmets uppbyggnad kan ses som en kedja:

- **REQ 01, REQ 08–09:** Kunddata med vikt och meddelanden laddas in säkert från `kunder.txt`; ogiltiga vikter (`0`, `-100`), tomma meddelandelistor, konfliktmarkörer, avklippta rader och tom fil hanteras kontrollerat, och samtliga giltiga kunder med meddelanden kan visas.
- **REQ 02–07:** Varje visning väljer kund viktat efter betalning/vikt, undviker att samma kund kommer två gånger i följd när fler än en kund finns, väljer ett meddelande, presenterar kund, meddelande och visningstid utan realtidspaus samt uppdaterar statistiken för aktuell körning via enskild visning eller simulering.
- **REQ 10–12:** Systemet byggs modulärt i C++17 med `Makefile` och strikta varningar, avslutas kontrollerat och verifieras med testfall (`TC01`–`TC07`, inklusive kompletterande kantfallskörningar i `TC05`) som täcker visning, utebliven dubbelval-följd, statistik, viktad fördelning i simuleringar (`1000`, `5000`, `10000`) samt felaktig och ofullständig kunddata.
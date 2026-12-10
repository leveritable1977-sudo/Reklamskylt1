# Reklamskylt1

Ett modulärt C++17-baserat system som simulerar en digital reklamskylt med kundregister, viktat slumpurval utan direkt upprepning, meddelandeval, visningspresentation, körningsstatistik och menyhantering. Kunddata läses in vid start från `kunder.txt` (i `data/`). Projektet är byggt utan globala variabler med fokus på säker inmatning och indatavalidering, modern C++17-minneshantering (`std::vector`, `std::unique_ptr`), tydlig ansvarsfördelning och testbarhet.

---

## 📂 Projektstruktur och ansvarsuppdelning

Projektet är uppdelat i separata header- och källkodsmoduler för tydlig ansvarsfördelning (*Separation of Concerns*), god läsbarhet och enkel testning:

```text
Reklamskylt1/
├── include/       # Header-filer (Kund.hpp, Reklamskylt.hpp, Meny.hpp)
├── src/           # Källkodsfiler (main.cpp, Kund.cpp, Reklamskylt.cpp, Meny.cpp)
├── data/          # Kundregister (kunder.txt) och verifierade testkörningar (testresultat.txt)
├── docs/          # Kravspecifikation, designdokument, testfall, spårbarhetsmatris och UML1.pdf
├── build/         # Genererade byggfiler (*.o, *.d) och körbar binär (ignoreras av Git)
├── .gitignore     # Konfigurationsfil för Git (exkluderar build/ och lokal testdata)
├── README.md      # Projektbeskrivning, bygg- och körinstruktioner samt testning
└── Makefile       # Automatiserad byggfil för kompilering och länkning

src/main.cpp – Huvudprogram som startar applikationen, initierar Reklamskylt med kunder.txt, avbryter säkert om inläsning misslyckas och startar Meny utan globala variabler.

include/Kund.hpp / src/Kund.cpp – Definierar och implementerar kundklassen med namn, vikt och annonsmeddelanden samt validering och åtkomst till kunddata och meddelanden.

include/Reklamskylt.hpp / src/Reklamskylt.cpp – Hanterar kundsamling, filinläsning och radvalidering från kunder.txt, filtrerad kumulativ viktning utan direkt upprepning, meddelandeval, visningspresentation utan realtidspaus samt statistikräknare.

include/Meny.hpp / src/Meny.cpp – Driver den iterativa huvudloopen (switch-meny), validerar menyval och simuleringsantal samt samordnar listning, enskild visning, simulering, statistik och avslut (0).

data/kunder.txt – Textfil som lagrar annonskunder med namn, vikt och meddelanden som läses in vid uppstart.

data/testresultat.txt – Sparade testkörningsloggar från verifiering (TC01–TC07 samt kompletterande TC05-körningar).

docs/ – Projektdokumentation med kravspecifikation (kravspecifikation.md), designdokument (designdokument.md), testfall (testfall.md), spårbarhetsmatris (sparbarhetsmatris.md) och UML-diagram (UML1.pdf).

build/ – Genererade byggfiler (.o-objektfiler, .d-beroendefiler för header-beroenden och den körbara binären reklamskylt); skapas automatiskt vid bygge och ignoreras av Git.

🛠️ Bygg- och körinstruktioner
Projektet är byggt och testat i Linux / WSL (Bash) med g++ (C++17), make och Git.

Bygg om projektet från grunden med Makefile (med strikta kompilatorflaggor som -Wall -Wextra -Wpedantic), vilket genererar .o-objektfiler, .d-beroendefiler och den körbara filen i build/:

Bash
make clean && make
Kör den färdigbyggda binären från projektroten:

Bash
./build/reklamskylt
Rensa byggfiler vid behov (make clean tar bort genererade byggfiler i build/, inklusive .o- och .d-filer, utan att påverka källkoden i src/ och include/):

Bash
make clean

🔒 Säkerhet, minneshantering och filpersistens
1. Säker inmatning och indatavalidering (Meny.cpp & Reklamskylt.cpp)
Istället för okontrollerad inmatning som riskerar feltillstånd eller oändliga loopar hanteras menyval och simuleringsantal med tydlig typ- och intervallkontroll:

Menyval och simuleringsantal: Ogiltig text (t.ex. abc), val utanför menyn (t.ex. 99) samt ogiltiga simuleringsantal (t.ex. 0 eller -5) fångas med felmeddelande utan krasch eller oändlig loop, varefter huvudloopen fortsätter med bevarat tillstånd.

Ingen realtidsväntan: Visningar presenterar kund, valt meddelande och avsedd visningstid (20 sek) direkt utan att låsa programmet i 20 sekunders realtidspaus.

2. Dynamisk minneshantering och defensiv logik (Kund.cpp, Reklamskylt.cpp & Meny.cpp)Modern C++17 (std::vector, std::unique_ptr): Samlingar och ägarskap hanteras med standardbehållare och smarta pekare utan manuella råa pekare eller globala variabler, och resurser frigörs kontrollerat vid scope-utgång eller programavslut.Filtrerad kumulativ viktning utan direkt upprepning: Vid urval (när fler än en giltig kund finns) exkluderas senast valda kund ur viktberäkningen i ett enda $O(N)$-steg, vilket förhindrar att samma kund väljs två gånger i rad utan risk för oändlig loop vid rejection sampling.

3. Filinläsning och felhantering (kunder.txt)
Tom eller saknad fil / inga giltiga kunder: Om filen är tom (0 byte) eller inte ger några giltiga kunder efter filtrering skrivs felmeddelanden (t.ex. "Fel: Inga giltiga kunder hittades i kunder.txt." och "Fel: Kunde inte läsa kundfilen: kunder.txt") ut och programmet avslutas säkert utan att öppna menyn eller orsaka division med noll.

Radvis filtrering och kantfall: Rader med ogiltig vikt (0, -100 eller trasig vikt), tom meddelandelista (i både ;- och |-format), konfliktmarkörer (<<<<<<< HEAD, =======, >>>>>>> main), avsaknad av avgränsare eller avklippta/ofullständiga poster avvisas eller hoppas över med tydliga felmeddelanden utan krasch.

🔧 Förbättringar efter testning
Under utveckling, kodgranskning och kompletterande testkörningar (2026-12-08 / 2026-12-09) genomfördes flera konkreta förbättringar som höjde kvalitet, läsbarhet och robusthet:

Tydligare moduluppdelning (Kund, Reklamskylt, Meny): Att separera kunddata, urvals-/statistiklogik och meny-/indatahantering gjorde koden lättare att läsa, bygga och testa per ansvarsområde.

Säker meny- och simuleringsindata (TC06): Förstärkt hantering av ogiltig textinmatning (abc), otillåtna menyval (99) och ogiltigt antal simuleringar (0, -5) förhindrar loopar och krascher.

Kompletterande kantfallstestning av kunder.txt (TC05, Del 1–4): Verifierade beteendet mot konfliktmarkörer (<<<<<<< HEAD, =======, >>>>>>> main), rader utan avgränsare och trasig vikt (Del 1), tom fil på 0 byte (Del 2), avklippt fil / ofullständig post (Del 3) samt vikt 0, negativ vikt -100 och tom meddelandelista i |-format (Del 4).

Tydlig dokumentation av viktad fördelning med upprepningsregel (TC04): Klargjorde hur regeln om ingen direkt upprepning dämpar den praktiska kvoten jämfört med ett oberoende viktat slumpurval utan upprepningsregel.

🧪 Självständig testning och felsökning
Systemet har testats i terminalen (2026-12-08 / 2026-12-09) genom att bygga med make (C++17 med -Wall -Wextra -Wpedantic) och köra ./build/reklamskylt mot både normalfall, längre simuleringar, gränsfall och ogiltig data (TC01–TC07 samt TC05 Del 1–4, dokumenterade i docs/testfall.md, docs/sparbarhetsmatris.md och data/testresultat.txt):

Lista kunder och meddelanden (TC01): Verifierat visning av samtliga 5 kunder och 12 meddelanden utan fel.

Enskild visning (TC02): Verifierat enskild visning (t.ex. Hederlige Harrys Bilar, meddelande Köp bil hos Harry, visningstid 20 sek) direkt utan realtidspaus.

Simulering, ingen direkt upprepning och statistik (TC03 & TC04): Verifierat att ingen kund visas två gånger i följd och att statistiken uppdateras korrekt:

1000 simulerade visningar (TC03, totalt 1001 inkl. TC02): Hederlige Harrys Bilar (vikt 5000): 301, Långbens detektivbyrå (vikt 4000): 276, Farmor Ankas Pajer (vikt 3000): 222, Svarte Petters Svartbyggen (vikt 1500): 109, Reklambyråns egen annons (vikt 1000): 93.

5000 visningar (TC04, Körning A): Hederlige Harrys Bilar 1515 (30,30 %), Långbens detektivbyrå 1354 (27,08 %), Farmor Ankas Pajer 1114 (22,28 %), Svarte Petters Svartbyggen 630 (12,60 %), Reklambyråns egen annons 387 (7,74 %).

10000 visningar (TC04, Körning B): Hederlige Harrys Bilar 3047 (30,47 %), Långbens detektivbyrå 2663 (26,63 %), Farmor Ankas Pajer 2218 (22,18 %), Svarte Petters Svartbyggen 1246 (12,46 %), Reklambyråns egen annons 826 (8,26 %).

Ogiltig indata, trasig/tom fil och avslut (TC05–TC07): Verifierat att tom meddelandelista (KundTomLista;1000;, Tom Annonsör;1000; samt UtanMeddelandenKund|1000|), ogiltiga vikter (0 på NollViktKund|0|... och -100 på NegativViktKund|-100|...), konfliktmarkörer, rader utan avgränsare, 0 byte-fil, avklippt fil samt felaktig meny-/simuleringsindata (abc, 99, 0, -5) hanteras säkert, att bygget med -Wall -Wextra -Wpedantic passerar utan varningar samt att programmet avslutas kontrollerat (0).

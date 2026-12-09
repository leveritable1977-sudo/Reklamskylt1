# Reklamskylt (`Reklamskylt1`)

Konsolbaserat C++17-program som simulerar en digital reklamskylt med kundregister, viktat slumpurval utan direkt upprepning, meddelandeval, visningspresentation, körningsstatistik och menyhantering.

## Krav

* `g++` med stöd för C++17 (i WSL/Ubuntu eller Linux)
* `make`
* Git

## Projektstruktur

```text
Reklamskylt1/
├── .gitignore
├── Makefile
├── README.md
├── build/
│   ├── main.o
│   ├── Kund.o
│   ├── Reklamskylt.o
│   ├── Meny.o
│   └── reklamskylt
├── data/
│   ├── kunder.txt
│   └── testresultat.txt
├── docs/
│   ├── kravspecifikation.md
│   ├── designdokument.md
│   ├── testfall.md
│   └── sparbarhetsmatris.md
├── include/
│   ├── Kund.hpp
│   ├── Reklamskylt.hpp
│   └── Meny.hpp
└── src/
    ├── main.cpp
    ├── Kund.cpp
    ├── Reklamskylt.cpp
    └── Meny.cpp
include/ – headerfiler (Kund.hpp, Reklamskylt.hpp, Meny.hpp)

src/ – källkodsfiler (main.cpp, Kund.cpp, Reklamskylt.cpp, Meny.cpp)

data/ – kundregister (kunder.txt) och verifierade testkörningar (testresultat.txt)

docs/ – projektdokumentation:

kravspecifikation.md – funktionella, felhanterande och testbara krav (REQ 01–REQ 12)

designdokument.md – arkitektur, algoritm- och designjämförelser, klassansvar (Kund, Reklamskylt, Meny), regler och minneshantering

testfall.md – verifieringsscenarier (TC01–TC07), förbättringar efter testning samt slutsatser om fördelning, gränsfall och risker

sparbarhetsmatris.md – koppling mellan krav, moduler/filer, indata och testfall

build/ – genererade objektfiler och binär (reklamskylt)

Makefile – byggregler i standard C++17 med flaggorna -Wall -Wextra -Wpedantic

Bygg och kör
Kompilera och starta programmet:

Bash
make
./build/reklamskylt
För att rensa byggfiler:

Bash
make clean
Dokumentation
Se mappen docs/ för fullständig genomgång av krav (kravspecifikation.md), systemdesign och algoritmjämförelser (designdokument.md), testfall och fördelningsanalys (testfall.md) samt kravspårning (sparbarhetsmatris.md). Verifierade körloggar finns i data/testresultat.txt.
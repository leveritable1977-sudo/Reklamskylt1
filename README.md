# Reklamskylt (`Reklamskylt1`)

Konsolbaserat C++17-program som simulerar en digital reklamskylt med kundregister, viktat slumpurval utan direkt upprepning, meddelandeval, visningspresentation, körningsstatistik och menyhantering.

## Krav

- `g++` med stöd för C++17 (i WSL/Ubuntu eller Linux)
- `make`
- Git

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

data/ – kundregister (kunder.txt) och testresultat (testresultat.txt)

docs/ – projektdokumentation:

kravspecifikation.md – funktionella, felhanterande och testbara krav (REQ 01–REQ 12)

designdokument.md – arkitektur, klassansvar (Kund, Reklamskylt, Meny), regler och minneshantering

testfall.md – verifieringsscenarier och testresultat (TC01–TC07)

sparbarhetsmatris.md – koppling mellan krav, moduler/filer, indata och testfall

build/ – genererade objektfiler och binär (ignoreras i .gitignore)

Makefile – byggregler i C++17 med flaggorna -Wall -Wextra -Wpedantic

Bygg och kör
Kompilera och starta programmet:

Bash
make
./build/reklamskylt
För att rensa byggfiler:

Bash
make clean
Dokumentation
Se mappen docs/ för fullständig genomgång av krav (kravspecifikation.md), systemdesign (designdokument.md), testfall (testfall.md) och kravspårning (sparbarhetsmatris.md).
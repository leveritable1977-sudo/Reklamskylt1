# Reklamskylt

Konsolbaserat C++-program som hanterar kunder, vikt och meddelanden för en reklamskylt.

## Krav

- `g++` med stöd för C++17 (i WSL/Ubuntu eller Linux)
- `make`
- Git

## Projektstruktur

Reklamskylt/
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
│   └── kunder.txt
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
    └── Meny.cp

- `include/` – headerfiler (`Kund.hpp`, `Reklamskylt.hpp`, `Meny.hpp`)
- `src/` – källkodsfiler (`main.cpp`, `Kund.cpp`, `Reklamskylt.cpp`, `Meny.cpp`)
- `data/` – kundregister (`kunder.txt`)
- `docs/` – projektdokumentation (`kravspecifikation.md`, `designdokument.md`, `testfall.md`, `sparbarhetsmatris.md`)
- `build/` – genererade byggfiler (ignoreras av Git)
- `Makefile` – byggregler och standardflaggor

## Bygg och kör

```bash
make
./build/reklamskylt
För att rensa byggfiler:

Bash
make clean
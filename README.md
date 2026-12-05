Markdown
- `g++` med stöd for C++17 (i WSL/Ubuntu eller Linux)
- `make`
- Git

## Projektstruktur

- `include/` – headerfiler (`Kund.h`)
- `src/` – källkodsfiler (`Kund.cpp`, `main.cpp`)
- `build/` – genererade byggfiler (ignoreras av Git)
- `Makefile` – byggregler och standardflaggor

## Bygg och kor

```bash
make
./build/reklamskylt
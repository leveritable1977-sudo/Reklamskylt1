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

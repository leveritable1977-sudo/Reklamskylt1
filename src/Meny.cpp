#include "Meny.hpp"
#include <iostream>
#include <limits>
#include <string>

namespace {
void rensaInmatning() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
} // namespace

Meny::Meny(Reklamskylt& skylt) : skylt_(skylt) {}

void Meny::kor() {
    while (true) {
        std::cout << "\n=== Reklamskylt ===\n";
        std::cout << "1. Visa kunder och meddelanden\n";
        std::cout << "2. Visa nästa annons\n";
        std::cout << "3. Visa statistik\n";
        std::cout << "4. Simulera flera visningar\n";
        std::cout << "0. Avsluta\n";
        std::cout << "Val: ";

        int val = 0;
        if (!(std::cin >> val)) {
            rensaInmatning();
            std::cout << "Ogiltig inmatning. Ange en siffra.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (val) {
            case 1:
                visaKunder();
                break;
            case 2: {
                Annonsvisning annons = skylt_.nastaAnnons();
                std::cout << "\nKund: " << annons.kundnamn << "\n";
                std::cout << "Meddelande: " << annons.meddelande << "\n";
                std::cout << "Visningstid: " << annons.visningstidSek << " sek\n";
                break;
            }
            case 3:
                visaStatistik();
                break;
            case 4:
                simuleraVisningar();
                break;
            case 0:
                std::cout << "Avslutar programmet.\n";
                return;
            default:
                std::cout << "Ogiltigt val. Försök igen.\n";
                break;
        }
    }
}
void Meny::simuleraVisningar() {
    if (skylt_.kunder().empty()) {
        std::cout << "Inga kunder inlästa.\n";
        return;
    }

    std::cout << "Ange antal visningar att simulera: ";
    int antal = 0;
    if (!(std::cin >> antal)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ogiltigt antal. Ange ett positivt heltal.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (antal <= 0) {
        std::cout << "Antalet visningar måste vara större än 0.\n";
        return;
    }

    int korda = skylt_.simuleraVisningar(antal);
    std::cout << "Genomförde " << korda
              << " simulerade visningar. Välj 3 för att se statistik.\n";
}
void Meny::visaKunder() const {
    const auto& kundlista = skylt_.kunder();
    if (kundlista.empty()) {
        std::cout << "Inga kunder inlästa.\n";
        return;
    }

    std::cout << "\n--- Kunder ---\n";
    for (const auto& kundPtr : kundlista) {
        if (!kundPtr) {
            continue;
        }
        std::cout << "Namn: " << kundPtr->namn()
                  << " | Vikt: " << kundPtr->vikt() << "\n";
        for (const auto& msg : kundPtr->meddelanden()) {
            std::cout << "  - " << msg << "\n";
        }
    }
}

void Meny::visaStatistik() const {
    const auto& kundlista = skylt_.kunder();
    if (kundlista.empty()) {
        std::cout << "Ingen statistik tillgänglig.\n";
        return;
    }

    std::cout << "\n--- Statistik ---\n";
    for (const auto& kundPtr : kundlista) {
        if (!kundPtr) {
            continue;
        }
        std::cout << kundPtr->namn()
                  << " (vikt " << kundPtr->vikt() << "): "
                  << kundPtr->visningar() << " visningar\n";
    }
}
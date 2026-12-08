#include "Reklamskylt.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
std::string trim(const std::string& str) {
    const std::string whitespace = " \t\r\n";
    const auto start = str.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    const auto end = str.find_last_not_of(whitespace);
    return str.substr(start, end - start + 1);
}

bool parseVikt(const std::string& raw, int& viktUt) {
    std::string rensad = trim(raw);
    if (rensad.empty()) {
        return false;
    }
    for (char ch : rensad) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    try {
        int varde = std::stoi(rensad);
        if (varde <= 0) {
            return false;
        }
        viktUt = varde;
        return true;
    } catch (...) {
        return false;
    }
}

Meddelandelista delaMeddelanden(const std::string& raw) {
    Meddelandelista lista;
    std::stringstream ss(raw);
    std::string del;
    while (std::getline(ss, del, ';')) {
        std::string rensad = trim(del);
        if (!rensad.empty()) {
            lista.push_back(rensad);
        }
    }
    return lista;
}
} // namespace

Reklamskylt::Reklamskylt()
    : slump_(std::random_device{}()) {}

bool Reklamskylt::lasFranFil(const std::string& sokvag) {
    std::ifstream fil(sokvag);
    if (!fil.is_open()) {
        return false;
    }

    kunder_.clear();
    senastVisad_ = nullptr;

    std::string rad;
    size_t radnummer = 0;
    while (std::getline(fil, rad)) {
        ++radnummer;
        std::string rensadRad = trim(rad);
        if (rensadRad.empty() || rensadRad[0] == '#') {
            continue;
        }

        size_t forstaPipe = rensadRad.find('|');
        size_t andraPipe = (forstaPipe == std::string::npos)
                               ? std::string::npos
                               : rensadRad.find('|', forstaPipe + 1);

        if (forstaPipe == std::string::npos || andraPipe == std::string::npos) {
            std::cerr << "Varning: Ogiltigt radformat på rad " << radnummer << " (ignoreras).\n";
            continue;
        }

        std::string namn = trim(rensadRad.substr(0, forstaPipe));
        std::string viktStr = rensadRad.substr(forstaPipe + 1, andraPipe - forstaPipe - 1);
        std::string meddelandeStr = rensadRad.substr(andraPipe + 1);

        int vikt = 0;
        if (!parseVikt(viktStr, vikt)) {
            std::cerr << "Varning: Ogiltig vikt på rad " << radnummer << " (ignoreras).\n";
            continue;
        }

        Meddelandelista meddelanden = delaMeddelanden(meddelandeStr);
        try {
            kunder_.push_back(std::make_unique<Kund>(namn, vikt, std::move(meddelanden)));
        } catch (const std::exception& ex) {
            std::cerr << "Varning: Kunde inte skapa kund på rad " << radnummer
                      << " (" << ex.what() << ").\n";
        }
    }

    if (kunder_.empty()) {
        std::cerr << "Fel: Inga giltiga kunder hittades i " << sokvag << ".\n";
        return false;
    }

    return true;
}

Annonsvisning Reklamskylt::nastaAnnons() {
    if (kunder_.empty()) {
        throw std::runtime_error("Inga kunder inlästa i Reklamskylt");
    }

    int totalVikt = 0;
    for (const auto& kundPtr : kunder_) {
        if (!kundPtr) {
            continue;
        }
        int effektivVikt = (kundPtr.get() == senastVisad_ && kunder_.size() > 1)
                               ? 0
                               : kundPtr->vikt();
        totalVikt += effektivVikt;
    }

    if (totalVikt <= 0) {
        totalVikt = 0;
        for (const auto& kundPtr : kunder_) {
            if (kundPtr) {
                totalVikt += kundPtr->vikt();
            }
        }
    }

    std::uniform_int_distribution<int> dist(1, totalVikt);
    int slumpTal = dist(slump_);

    int ackumulerad = 0;
    Kund* valdKund = nullptr;
    for (const auto& kundPtr : kunder_) {
        if (!kundPtr) {
            continue;
        }
        int effektivVikt = (kundPtr.get() == senastVisad_ && kunder_.size() > 1)
                               ? 0
                               : kundPtr->vikt();
        ackumulerad += effektivVikt;
        if (slumpTal <= ackumulerad) {
            valdKund = kundPtr.get();
            break;
        }
    }

    if (!valdKund) {
        valdKund = kunder_.front().get();
    }

    const auto& lista = valdKund->meddelanden();
    std::uniform_int_distribution<size_t> msgDist(0, lista.size() - 1);
    const std::string& valtMeddelande = lista[msgDist(slump_)];

    valdKund->okaVisningar();
    senastVisad_ = valdKund;

    Annonsvisning visning;
    visning.kundnamn = valdKund->namn();
    visning.meddelande = valtMeddelande;
    visning.visningstidSek = 20;
    return visning;
}
int Reklamskylt::simuleraVisningar(int antal) {
    if (kunder_.empty() || antal <= 0) {
        return 0;
    }

    int genomforda = 0;
    for (int i = 0; i < antal; ++i) {
        nastaAnnons();
        ++genomforda;
    }
    return genomforda;
}
const KundLista& Reklamskylt::kunder() const {
    return kunder_;
}
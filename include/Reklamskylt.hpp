#pragma once

#include "Kund.hpp"
#include <memory>
#include <random>
#include <string>
#include <vector>

struct Annonsvisning {
    std::string kundnamn;
    std::string meddelande;
    int visningstidSek = 20;
};

using KundLista = std::vector<std::unique_ptr<Kund>>;

class Reklamskylt {
public:
    Reklamskylt();

    bool lasFranFil(const std::string& sokvag);
    Annonsvisning nastaAnnons();
    int simuleraVisningar(int antal);
    const KundLista& kunder() const;

private:
    KundLista kunder_;
    const Kund* senastVisad_ = nullptr;
    std::mt19937 slump_;
};
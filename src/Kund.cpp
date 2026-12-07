#include "Kund.hpp"
#include <stdexcept>
#include <utility>

Kund::Kund(std::string namn, int vikt, Meddelandelista meddelanden)
    : namn_(std::move(namn)),
      vikt_(vikt),
      meddelanden_(std::move(meddelanden)) {
    if (namn_.empty()) {
        throw std::invalid_argument("Kundnamn saknas");
    }
    if (vikt_ <= 0) {
        throw std::invalid_argument("Vikten måste vara större än 0");
    }
    if (meddelanden_.empty()) {
        throw std::invalid_argument("Minst ett meddelande krävs");
    }
}

const std::string& Kund::namn() const {
    return namn_;
}

int Kund::vikt() const {
    return vikt_;
}

const Meddelandelista& Kund::meddelanden() const {
    return meddelanden_;
}

int Kund::visningar() const {
    return visningar_;
}

void Kund::okaVisningar() {
    ++visningar_;
}
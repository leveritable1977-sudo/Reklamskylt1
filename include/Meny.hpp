#pragma once

#include "Reklamskylt.hpp"

class Meny {
public:
    explicit Meny(Reklamskylt& skylt);
    void kor();

private:
    Reklamskylt& skylt_;
    void visaKunder() const;
    void visaStatistik() const;
    void simuleraVisningar();
};
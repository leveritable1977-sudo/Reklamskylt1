#include "Meny.hpp"
#include "Reklamskylt.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
  std::string sokvag = (argc > 1) ? argv[1] : "data/kunder.txt";

    Reklamskylt skylt;
    if (!skylt.lasFranFil(sokvag)) {
        std::cerr << "Fel: Kunde inte läsa kundfilen: " << sokvag << "\n";
        return 1;
    }

    Meny meny(skylt);
    meny.kor();
    return 0;
}
#pragma once

#include <string>
#include <vector>

using Meddelandelista = std::vector<std::string>;

class Kund {
public:
    Kund(std::string namn, int vikt, Meddelandelista meddelanden);

    const std::string& namn() const;
    int vikt() const;
    const Meddelandelista& meddelanden() const;
    int visningar() const;
    void okaVisningar();

private:
    std::string namn_;
    int vikt_;
    Meddelandelista meddelanden_;
    int visningar_ = 0;
};
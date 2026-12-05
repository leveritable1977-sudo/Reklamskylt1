// include/Reklamskylt.hpp
#pragma once
#include "Kund.hpp"
#include <memory>
#include <random>
#include <string>
#include <vector>




class Reklamskylt {

private:
    KundLista kunder_;
    const Kund* senastVisad_ = nullptr;
    std::mt19937 slump_;
};
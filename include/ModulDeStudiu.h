#ifndef MODUL_DE_STUDIU_H
#define MODUL_DE_STUDIU_H

#include <chrono>
#include <cstddef>
#include <string>
#include <vector>

#include "NivelTreasureHunt.h"

class ModulDeStudiu {
    NivelTreasureHunt etapa;
    std::vector<std::string> lectii;
    std::string personalitate;
    int punctaj = 0;
    std::vector<std::size_t> greseli;

public:
    static constexpr std::size_t nivelePePiesa = 5;
    enum class Traseu { Recapitulare, Inainte, Accelerat, Recompensa };

    ModulDeStudiu(const NivelTreasureHunt& nivel, std::vector<std::string> subiecte, std::string mentor);
    [[nodiscard]] const NivelTreasureHunt& nivel() const;
    [[nodiscard]] const std::vector<std::string>& subiecte() const;
    [[nodiscard]] const std::string& mentor() const;
    [[nodiscard]] int scor() const;
    [[nodiscard]] const std::vector<std::size_t>& raspunsuriGresite() const;
    [[nodiscard]] Traseu evalueaza(const std::vector<int>& raspunsuri, std::chrono::seconds durata,
                                  std::chrono::seconds limitaPeIntrebare);
};

#endif

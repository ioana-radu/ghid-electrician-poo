#include "ModulDeStudiu.h"

#include <algorithm>
#include <limits>
#include <utility>

#include "EroriCircuit.h"

ModulDeStudiu::ModulDeStudiu(const NivelTreasureHunt& nivel, std::vector<std::string> subiecte, std::string mentor)
    : etapa(nivel), lectii(std::move(subiecte)), personalitate(std::move(mentor)) {
    if (lectii.empty() || lectii.size() != etapa.getIntrebari().size()) {
        throw ConfiguratieInvalidaException("Fiecare intrebare trebuie asociata unei lectii.");
    }
}

const NivelTreasureHunt& ModulDeStudiu::nivel() const {
    return etapa;
}

const std::vector<std::string>& ModulDeStudiu::subiecte() const {
    return lectii;
}

const std::string& ModulDeStudiu::mentor() const {
    return personalitate;
}

int ModulDeStudiu::scor() const {
    return punctaj;
}

const std::vector<std::size_t>& ModulDeStudiu::raspunsuriGresite() const {
    return greseli;
}

ModulDeStudiu::Traseu ModulDeStudiu::evalueaza(const std::vector<int>& raspunsuri,
                                             std::chrono::seconds durata,
                                             std::chrono::seconds limitaPeIntrebare) {
    if (etapa.getEsteCompletat() || durata.count() < 0 || limitaPeIntrebare.count() <= 0) {
        throw ConfiguratieInvalidaException("Nivel deja promovat sau timp invalid.");
    }
    const auto scorNou = etapa.rezolvaQuiz(raspunsuri);
    std::vector<std::size_t> erori;
    for (std::size_t i = 0; i < raspunsuri.size(); ++i) {
        const auto& intrebare = etapa.getIntrebari()[i];
        if (raspunsuri[i] < 0 || static_cast<std::size_t>(raspunsuri[i]) >= intrebare.getVariante().size()) {
            throw ConfiguratieInvalidaException("Varianta de raspuns inexistenta.");
        }
        if (!intrebare.verificaRaspuns(raspunsuri[i])) {
            erori.push_back(i);
        }
    }
    punctaj = scorNou;
    greseli = std::move(erori);
    const auto secunde = std::min<std::chrono::seconds::rep>(durata.count(), std::numeric_limits<int>::max());
    if (!etapa.finalizeazaNivel(punctaj, static_cast<int>(secunde), static_cast<int>(greseli.size()))) {
        return Traseu::Recapitulare;
    }
    // Numerotarea incepe la 1. Nu sarim niciodata peste capitolul cu recompensa.
    const auto pozitie = static_cast<std::size_t>(etapa.getIdNivel()) % nivelePePiesa;
    if (pozitie == 0) {
        return Traseu::Recompensa;
    }
    const auto medie = durata / static_cast<std::chrono::seconds::rep>(raspunsuri.size());
    if (pozitie + 1 < nivelePePiesa && greseli.empty() && medie < limitaPeIntrebare) {
        return Traseu::Accelerat;
    }
    return Traseu::Inainte;
}

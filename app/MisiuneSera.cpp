#include "MisiuneSera.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <fstream>
#include <iterator>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <nlohmann_json.hpp>

#include "ActuatorSera.h"
#include "AcumulatorLitiu.h"
#include "CircuitElectric.h"
#include "EroriCircuit.h"
#include "NivelTreasureHunt.h"
#include "PanouSolar.h"
#include "SenzorMonitorizare.h"

namespace {
using nlohmann::json;
using Ceas = std::chrono::steady_clock;
using BancaReparatii = std::map<std::string, IntrebareQuiz>;
using RecompenseMisiune = std::array<std::unique_ptr<ComponentaElectronica>, 3>;
constexpr std::size_t nivelePePiesa() { return 5; }

// Keep source documents in UTF-8 and render their text on ASCII-only terminals.
std::string textPentruConsola(std::string_view text) {
    constexpr std::pair<std::u8string_view, std::string_view> echivalente[] = {
        {u8"\u0102", "A"}, {u8"\u0103", "a"}, {u8"\u00C2", "A"}, {u8"\u00E2", "a"},
        {u8"\u00CE", "I"}, {u8"\u00EE", "i"}, {u8"\u0218", "S"}, {u8"\u0219", "s"},
        {u8"\u021A", "T"}, {u8"\u021B", "t"}, {u8"\u015E", "S"}, {u8"\u015F", "s"},
        {u8"\u0162", "T"}, {u8"\u0163", "t"}, {u8"\uFEFF", ""}, {u8"\u00A0", " "},
        {u8"\u2013", "-"}, {u8"\u2014", "-"}, {u8"\u2212", "-"},
        {u8"\u2018", "'"}, {u8"\u2019", "'"}, {u8"\u201C", "\""}, {u8"\u201D", "\""},
        {u8"\u00D7", "*"}, {u8"\u00B7", "*"}, {u8"\u00B2", "^2"},
        {u8"\u00B0C", "deg C"}, {u8"\u00B0", " deg"}, {u8"\u00B5", "u"}, {u8"\u03A9", "ohm"},
        {u8"\u0394", "Delta "}, {u8"\u03A6", "Phi"}, {u8"\u03B5", "epsilon"},
        {u8"\u03B7", "eta"}, {u8"\u03B8", "theta"}, {u8"\u03C0", " pi "}, {u8"\u03C1", "rho"},
        {u8"\u03C4", "tau"}, {u8"\u03C6", "phi"}, {u8"\u03C9", "omega "}, {u8"\u2113", "l"},
        {u8"\u2080", "_0"}, {u8"\u2081", "_1"}, {u8"\u2082", "_2"}, {u8"\u209B", "_s"},
        {u8"\u2192", "->"}, {u8"\u2248", "~="}, {u8"\u2265", ">="},
        {u8"\u221ALC", "sqrt(L*C)"}, {u8"\u221A2", "sqrt(2)"}, {u8"\u221A3", "sqrt(3)"},
        {u8"\u221A", "sqrt"},
        {u8"\u2500", "-"}, {u8"\u2502", "|"}, {u8"\u250C", "+"}, {u8"\u2510", "+"},
        {u8"\u2514", "+"}, {u8"\u2518", "+"}, {u8"\u251C", "+"}, {u8"\u2524", "+"}, {u8"\u25CF", "o"},
    };
    std::string rezultat;
    rezultat.reserve(text.size());
    while (!text.empty()) {
        const auto octet = static_cast<unsigned char>(text.front());
        if (octet < 128) {
            if (octet == '\t' || octet == '\n' || (octet >= ' ' && octet < 127)) {
                rezultat += text.front();
            }
            text.remove_prefix(1);
            continue;
        }
        const auto* echivalent = std::ranges::find_if(echivalente, [text](const auto& pereche) {
            return text.starts_with(std::string_view(
                reinterpret_cast<const char*>(pereche.first.data()), pereche.first.size()));
        });
        if (echivalent != std::end(echivalente)) {
            rezultat += echivalent->second;
            text.remove_prefix(echivalent->first.size());
        } else {
            rezultat += '?';
            text.remove_prefix(1);
            while (!text.empty() && (static_cast<unsigned char>(text.front()) & 0xC0) == 0x80) {
                text.remove_prefix(1);
            }
        }
    }
    return rezultat;
}

class ModulDeStudiu {
    NivelTreasureHunt etapa;
    std::vector<std::string> lectii;
    std::string personalitate;

public:
    ModulDeStudiu(const NivelTreasureHunt& nivel, std::vector<std::string> subiecte, std::string mentor);
    NivelTreasureHunt& nivel();
    const NivelTreasureHunt& nivel() const;
    const std::vector<std::string>& subiecte() const;
    const std::string& mentor() const;
};

ModulDeStudiu::ModulDeStudiu(const NivelTreasureHunt& nivel, std::vector<std::string> subiecte, std::string mentor)
    : etapa(nivel), lectii(std::move(subiecte)), personalitate(std::move(mentor)) {}

NivelTreasureHunt& ModulDeStudiu::nivel() {
    return etapa;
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

json citesteJson(const std::filesystem::path& cale) {
    std::ifstream fisier(cale);
    if (!fisier) {
        throw std::runtime_error("Fisier indisponibil: " + cale.string());
    }
    try {
        return json::parse(fisier);
    } catch (const json::exception& eroare) {
        throw std::runtime_error(cale.string() + ": " + eroare.what());
    }
}

std::unique_ptr<ComponentaElectronica> citesteRecompensa(const json& date) {
    const auto tip = date.at("tip").get<std::string>();
    const auto denumire = textPentruConsola(date.at("denumire").get<std::string>());
    const auto tensiune = date.at("tensiune").get<double>();
    const auto curent = date.at("curent").get<double>();
    const auto functionala = date.at("functionala").get<bool>();
    if (tip == "panou") {
        return std::make_unique<PanouSolar>(denumire, tensiune, curent, functionala,
            date.at("eficienta").get<double>(), date.at("suprafata").get<double>(),
            date.at("unghi").get<double>());
    }
    if (tip == "senzor") {
        const auto marime = textPentruConsola(date.at("marime").get<std::string>());
        const auto rol = date.value("umiditate_sol", marime == "Umiditate sol")
            ? SenzorMonitorizare::Rol::UmiditateSol : SenzorMonitorizare::Rol::Monitorizare;
        return std::make_unique<SenzorMonitorizare>(denumire, tensiune, curent, functionala,
            marime, date.at("prag").get<double>(), date.at("offset").get<double>(), rol);
    }
    if (tip == "actuator") {
        return std::make_unique<ActuatorSera>(denumire, tensiune, curent, functionala,
            textPentruConsola(date.at("rol").get<std::string>()), date.at("putere").get<double>());
    }
    if (tip == "acumulator") {
        return std::make_unique<AcumulatorLitiu>(denumire, tensiune, curent, functionala,
            date.at("capacitate").get<double>(), date.at("incarcare").get<double>(), date.at("cicluri").get<int>());
    }
    throw std::runtime_error("Tip de recompensa necunoscut: " + tip);
}

IntrebareQuiz citesteIntrebare(const json& intrebare) {
    return IntrebareQuiz(intrebare.at("enunt").get<std::string>(),
        intrebare.at("variante").get<std::vector<std::string>>(),
        intrebare.at("corect").get<int>(), intrebare.at("puncte").get<int>(),
        intrebare.at("indiciu").get<std::string>());
}

BancaReparatii citesteBancaReparatii(const json& date, const json& dictionar) {
    if (!date.is_array()) {
        throw ConfiguratieInvalidaException("Probele de reparare trebuie sa contina o lista de intrebari.");
    }
    BancaReparatii banca;
    for (const auto& intrebare : date) {
        const auto cod = intrebare.at("lectie").get<std::string>();
        if (!dictionar.contains(cod) || !banca.emplace(cod, citesteIntrebare(intrebare)).second) {
            throw ConfiguratieInvalidaException("Lectie necunoscuta sau repetata la reparatii: " + cod);
        }
    }
    if (banca.size() != dictionar.size()) {
        throw ConfiguratieInvalidaException("Fiecare lectie trebuie sa aiba o intrebare de reparare.");
    }
    return banca;
}

std::vector<ModulDeStudiu> citesteModule(const json& lectii, const json& quizuri, const json& dictionar,
    const RecompenseMisiune& recompense) {
    if (!lectii.is_array() || lectii.size() != nivelePePiesa() * recompense.size()) {
        throw ConfiguratieInvalidaException("Manualul trebuie sa contina cinci capitole pentru fiecare piesa.");
    }
    std::vector<ModulDeStudiu> manual;
    std::set<std::string> lectiiIncluse;
    manual.reserve(lectii.size());
    for (const auto& date : lectii) {
        const auto id = date.at("id").get<int>();
        if (id != static_cast<int>(manual.size() + 1)) {
            throw ConfiguratieInvalidaException("Nivelurile trebuie numerotate consecutiv, de la 1.");
        }
        const auto titlu = textPentruConsola(date.at("titlu").get<std::string>());
        const auto dificultate = date.at("dificultate").get<int>();
        const auto prag = date.at("prag").get<int>();
        const auto mentor = textPentruConsola(date.at("mentor").get<std::string>());
        if (mentor.empty()) {
            throw ConfiguratieInvalidaException("Fiecare nivel trebuie sa aiba un mentor.");
        }
        ModulTeoretic modul(titlu, dificultate, 0, true);
        if (!manual.empty() && !(std::as_const(manual.back()).nivel().getModulTeoretic() < modul)) {
            throw ConfiguratieInvalidaException("Dificultatea nivelurilor trebuie sa creasca.");
        }
        NivelTreasureHunt nivel(id, titlu, modul, *recompense[manual.size() / nivelePePiesa()], prag);

        const auto& intrebari = quizuri.at(std::to_string(id));
        if (!intrebari.is_array() || intrebari.empty()) {
            throw ConfiguratieInvalidaException("Fiecare capitol trebuie sa aiba un quiz: " + titlu);
        }
        int punctajMaxim = 0;
        std::vector<std::string> subiecte;
        for (const auto& intrebare : intrebari) {
            const auto cod = intrebare.at("lectie").get<std::string>();
            if (!dictionar.contains(cod) || !lectiiIncluse.insert(cod).second) {
                throw std::runtime_error("Lectie necunoscuta sau repetata in quiz: " + cod);
            }
            subiecte.push_back(cod);
            auto intrebareQuiz = citesteIntrebare(intrebare);
            const auto puncte = intrebareQuiz.getPunctaj();
            if (puncte > std::numeric_limits<int>::max() - punctajMaxim) {
                throw std::runtime_error("Punctajul quizului depaseste intervalul acceptat.");
            }
            punctajMaxim += puncte;
            nivel.adaugaIntrebare(std::move(intrebareQuiz));
        }
        if (prag > punctajMaxim) {
            throw std::runtime_error("Pragul depaseste punctajul maxim la lectia: " + titlu);
        }
        manual.emplace_back(nivel, std::move(subiecte), mentor);
    }
    if (lectiiIncluse.size() != dictionar.size()) {
        throw std::runtime_error("Fiecare lectie din dictionar trebuie sa aiba o intrebare.");
    }
    return manual;
}

std::string citesteLectie(const std::filesystem::path& director, const json& intrare) {
    const auto cale = director / intrare.at("fisier").get<std::string>();
    std::ifstream fisier(cale, std::ios::binary);
    if (!fisier) {
        throw std::runtime_error("Lectie indisponibila: " + cale.string());
    }
    std::string continut;
    std::string linie;
    while (std::getline(fisier, linie)) {
        if (!linie.empty() && linie.back() == '\r') {
            linie.pop_back();
        }
        continut += linie + '\n';
    }
    if (continut.empty() || fisier.bad()) {
        throw std::runtime_error("Lectia nu a putut fi citita: " + cale.string());
    }
    return continut;
}

void afiseazaTextPeRanduri(std::ostream& out, std::string_view text) {
    constexpr std::size_t latime = 72;
    while (!text.empty()) {
        const auto sfarsit = text.find('\n');
        auto rand = text.substr(0, sfarsit);
        while (rand.size() > latime) {
            auto pauza = rand.rfind(' ', latime);
            if (pauza == 0 || pauza == std::string_view::npos) {
                pauza = rand.find(' ', latime);
                if (pauza == std::string_view::npos) {
                    break;
                }
            }
            out << rand.substr(0, pauza) << '\n';
            const auto inceput = rand.find_first_not_of(' ', pauza);
            rand = inceput == std::string_view::npos ? std::string_view{} : rand.substr(inceput);
        }
        out << rand << '\n';
        if (sfarsit == std::string_view::npos) {
            break;
        }
        text.remove_prefix(sfarsit + 1);
    }
}

void afiseazaRezumat(std::string_view cod, const json& dictionar,
                     const std::filesystem::path& director, std::ostream& out, bool includeTeoria = false) {
    const auto intrare = dictionar.find(std::string(cod));
    if (intrare == dictionar.end()) {
        out << "Cod de lectie necunoscut. Foloseste trei cifre, de exemplu d 088.\n";
        return;
    }
    std::istringstream continut(textPentruConsola(citesteLectie(director, *intrare)));
    std::string linie;
    bool afiseazaSectiunea = false;
    out << textPentruConsola(intrare->at("termen").get<std::string>()) << '\n';
    while (std::getline(continut, linie)) {
        if (linie.starts_with("## ")) {
            std::erase(linie, '*');
            afiseazaSectiunea = linie == "## Definitie" || (includeTeoria && linie == "## Principiu si teorie");
        } else if (afiseazaSectiunea) {
            afiseazaTextPeRanduri(out, linie + '\n');
        }
    }
}

void afiseazaLectie(std::string_view text, std::ostream& out) {
    std::istringstream continut(textPentruConsola(text));
    std::string linie;
    bool inSchema = false;
    bool randGol = false;
    while (std::getline(continut, linie)) {
        if (linie.starts_with("~~~") || linie.starts_with("```")) {
            inSchema = !inSchema;
            continue;
        }
        bool subtitlu = false;
        if (!inSchema) {
            if (linie.ends_with("](#probleme-rezolvate)") || linie.ends_with("](../CUPRINS.md)")) {
                continue;
            }
            subtitlu = linie.starts_with("## ");
            if (linie.starts_with("# ") || subtitlu) {
                linie.erase(0, linie.find(' ') + 1);
                std::erase(linie, '*');
            } else if (linie.starts_with("Categoria din capturi - ")) {
                linie.replace(0, std::string_view("Categoria din capturi - ").size(), "Categorie: ");
            } else if (linie.starts_with("- [") && linie.ends_with(')')) {
                const auto separator = linie.find("](");
                if (separator != std::string::npos) {
                    linie.replace(separator, 2, " - ");
                    linie.erase(2, 1);
                    linie.pop_back();
                }
            }
            for (auto inceput = linie.find("**"); inceput != std::string::npos;
                 inceput = linie.find("**", inceput)) {
                const auto sfarsit = linie.find("**", inceput + 2);
                if (sfarsit == std::string::npos) {
                    break;
                }
                linie.erase(sfarsit, 2);
                linie.erase(inceput, 2);
            }
        }
        if (linie.empty() && randGol) {
            continue;
        }
        if (inSchema) {
            out << linie << '\n';
        } else if (subtitlu) {
            afiseazaTextPeRanduri(out, "-- " + linie + " --");
        } else {
            afiseazaTextPeRanduri(out, linie + '\n');
        }
        randGol = linie.empty();
    }
}

bool parcurgeLectia(const std::string& cod, const json& dictionar,
                    const std::filesystem::path& director, std::istream& in, std::ostream& out) {
    const auto& intrare = dictionar.at(cod);
    const auto lectie = citesteLectie(director, intrare);
    const auto titlu = textPentruConsola(intrare.at("termen").get<std::string>());
    auto pozitie = lectie.find("\n## Probleme rezolvate");
    if (pozitie == std::string::npos) {
        pozitie = lectie.find("\n## *Probleme rezolvate*");
    }
    const auto probleme = pozitie == std::string::npos ? std::string_view{} : std::string_view(lectie).substr(pozitie);
    enum class Ecran { Inceput, LectieCompleta, Probleme, Dictionar };
    auto ecran = Ecran::Inceput;
    out << "\nLectia " << cod << " - " << titlu << '\n';
    std::string comanda;
    while (true) {
        const bool poateVedeaProbleme = !probleme.empty() &&
            (ecran == Ecran::Inceput || ecran == Ecran::Dictionar);
        const bool poateVedeaLectiaCompleta = ecran == Ecran::Probleme || ecran == Ecran::Dictionar;
        const bool poateContinua = ecran == Ecran::LectieCompleta || ecran == Ecran::Probleme;
        if (ecran == Ecran::Inceput) {
            out << "Enter: afiseaza lectia completa | ";
        } else if (poateContinua) {
            out << "Enter: continua la urmatoarea lectie | ";
        }
        if (poateVedeaLectiaCompleta) {
            out << "t: lectia completa | ";
        }
        if (poateVedeaProbleme) {
            out << "p: problemele rezolvate | ";
        }
        out << "d <cod>: dictionar\n> " << std::flush;
        if (!std::getline(in, comanda)) {
            return false;
        }
        if (comanda.empty() && poateContinua) {
            return true;
        }
        if (comanda.starts_with("d ")) {
            const auto codCautat = comanda.substr(2);
            afiseazaRezumat(codCautat, dictionar, director, out);
            if (dictionar.contains(codCautat)) {
                ecran = Ecran::Dictionar;
            }
        } else if (comanda == "p" && poateVedeaProbleme) {
            afiseazaLectie(probleme, out);
            ecran = Ecran::Probleme;
        } else if ((comanda == "t" && poateVedeaLectiaCompleta) ||
                   (comanda.empty() && ecran == Ecran::Inceput)) {
            afiseazaLectie(lectie, out);
            ecran = Ecran::LectieCompleta;
        } else {
            out << "Comanda indisponibila aici. Alege una dintre optiunile de mai jos.\n";
        }
    }
}

std::optional<int> citesteOptiune(std::istream& in, std::ostream& out, std::size_t maxim) {
    std::string linie;
    while (std::getline(in, linie)) {
        const auto text = std::string_view(linie);
        const auto inceput = text.find_first_not_of(" \t\r");
        if (inceput != std::string_view::npos) {
            const auto optiune = text.substr(inceput, text.find_last_not_of(" \t\r") - inceput + 1);
            int valoare = 0;
            const auto [sfarsit, eroare] = std::from_chars(
                optiune.data(), optiune.data() + optiune.size(), valoare);
            if (eroare == std::errc{} && sfarsit == optiune.data() + optiune.size() &&
                valoare >= 1 && static_cast<std::size_t>(valoare) <= maxim) {
                return valoare - 1;
            }
        }
        out << "Introdu un numar intre 1 si " << maxim << ": " << std::flush;
    }
    return std::nullopt;
}

// Alternate between completed modules so the test draws on all stages already studied.
std::vector<std::string> selecteazaProba(const std::vector<ModulDeStudiu>& manual,
                                        const std::set<std::string>& studiate,
                                        const std::set<std::string>& folosite,
                                        const std::set<std::string>& deConsolidat) {
    constexpr std::size_t numarIntrebari = 6;
    std::vector<std::vector<std::string>> subiecteStudiate;
    for (const auto& modul : manual) {
        std::vector<std::string> subiecte;
        std::ranges::copy_if(modul.subiecte(), std::back_inserter(subiecte), [&](const auto& cod) {
            return studiate.contains(cod) && !folosite.contains(cod);
        });
        if (!subiecte.empty()) {
            std::stable_partition(subiecte.begin(), subiecte.end(), [&](const std::string& cod) {
                return deConsolidat.contains(cod);
            });
            subiecteStudiate.push_back(std::move(subiecte));
        }
    }
    std::vector<std::string> coduri;
    std::vector<std::size_t> pozitii(subiecteStudiate.size());
    while (coduri.size() < numarIntrebari) {
        const auto inainte = coduri.size();
        for (std::size_t i = 0; i < subiecteStudiate.size() && coduri.size() < numarIntrebari; ++i) {
            const auto& subiecte = subiecteStudiate[i];
            auto& pozitie = pozitii[i];
            if (pozitie < subiecte.size()) {
                coduri.push_back(subiecte[pozitie++]);
            }
        }
        if (coduri.size() == inainte) {
            throw ConfiguratieInvalidaException("Nu exista sase intrebari noi pentru lectiile studiate.");
        }
    }
    return coduri;
}

enum class RezultatReparatie { Reusita, Abandonata, Esuata };

std::optional<bool> intreabaPentruReparare(const IntrebareQuiz& intrebare, std::size_t numar,
                                          std::istream& in, std::ostream& out) {
    std::ostringstream text;
    text << "Intrebarea de reparare " << numar << ". " << intrebare.getEnunt() << '\n';
    const auto& variante = intrebare.getVariante();
    for (std::size_t i = 0; i < variante.size(); ++i) {
        text << "   " << i + 1 << ") " << variante[i] << '\n';
    }
    afiseazaTextPeRanduri(out, textPentruConsola(text.str()));
    out << "> " << std::flush;
    const auto raspuns = citesteOptiune(in, out, variante.size());
    if (!raspuns) {
        return std::nullopt;
    }
    return intrebare.verificaRaspuns(*raspuns);
}

RezultatReparatie ruleazaProbaReparare(const std::vector<std::string>& coduri, const BancaReparatii& banca,
                                      std::set<std::string>& folosite, const std::vector<std::string>& parcurs,
                                      const json& dictionar,
                                      const std::filesystem::path& directorTeorie, std::istream& in,
                                      std::ostream& out) {
    out << "\nPiesa este defecta. Proba de reparare are cinci intrebari avansate.\n";
    bool toateCorecte = true;
    for (std::size_t i = 0; i + 1 < coduri.size(); ++i) {
        folosite.insert(coduri[i]);
        const auto raspuns = intreabaPentruReparare(banca.at(coduri[i]), i + 1, in, out);
        if (!raspuns) {
            return RezultatReparatie::Abandonata;
        }
        toateCorecte = toateCorecte && *raspuns;
    }
    if (toateCorecte) {
        return RezultatReparatie::Reusita;
    }

    const auto& codSuplimentar = coduri.back();
    const auto& suplimentara = banca.at(codSuplimentar);
    folosite.insert(codSuplimentar);
    out << "\nRecapitulare generala: definitii si principii din toate nivelurile parcurse.\n";
    for (const auto& cod : parcurs) {
        afiseazaRezumat(cod, dictionar, directorTeorie, out, true);
    }
    out << "Apasa Enter pentru ultima intrebare.\n" << std::flush;
    std::string confirmare;
    if (!std::getline(in, confirmare)) {
        return RezultatReparatie::Abandonata;
    }
    const auto ultimaIncercare = intreabaPentruReparare(suplimentara, coduri.size(), in, out);
    if (!ultimaIncercare) {
        return RezultatReparatie::Abandonata;
    }
    return *ultimaIncercare ? RezultatReparatie::Reusita : RezultatReparatie::Esuata;
}

void monteazaRecompensa(std::unique_ptr<ComponentaElectronica> componenta, std::size_t pozitie,
                        CircuitElectric& circuit, std::ostream& out) {
    if (pozitie == 0) {
        circuit.conecteazaComponentaPrincipala(std::move(componenta));
    } else {
        circuit.adaugaComponentaSecundara(std::move(componenta));
    }
    out << "Componenta montata in circuitul serei.\n";
}

void simuleazaCircuitulMontat(const CircuitElectric& circuit, std::istream& in, std::ostream& out) {
    const IrigareDupaUmiditate automata;
    const IrigareProgramata programata;
    BilantEnergetic total;
    std::string linie;
    for (;;) {
        out << "\n1) Irigare dupa umiditate\n2) Irigare programata"
            << "\n3) Adauga un interval masurat\n0) Iesire\n> " << std::flush;
        if (!std::getline(in, linie) || linie == "0") {
            return;
        }
        if (linie == "3") {
            out << "Introdu productia si consumul masurate in Wh, separate prin spatiu: " << std::flush;
            if (!std::getline(in, linie)) {
                return;
            }
            std::istringstream valori(linie);
            BilantEnergetic masurat;
            if (!(valori >> masurat) || !(valori >> std::ws).eof()) {
                out << "Introdu exact doua valori finite si nenegative.\n";
                continue;
            }
            try {
                total = total + masurat;
                out << "Interval masurat: " << masurat << "\nTotalul sesiunii: " << total.valoareNumerica() << " Wh.\n";
            } catch (const EroareSera& eroare) {
                out << textPentruConsola(eroare.what()) << '\n';
            }
            continue;
        }
        if (linie != "1" && linie != "2") {
            out << "Alege 0, 1, 2 sau 3.\n";
            continue;
        }
        const PoliticaIrigare& politica = linie == "1"
            ? static_cast<const PoliticaIrigare&>(automata) : programata;
        out << "Introdu radiatia (W/m^2), umiditatea (%), durata simularii si durata irigarii (minute): "
            << std::flush;
        if (!std::getline(in, linie)) {
            return;
        }
        try {
            std::istringstream valori(linie);
            const auto interval = IntervalSera::citeste(valori);
            const auto bilant = circuit.simuleazaSarcinaCircuit(interval, politica);
            total += bilant;
            out << bilant << "\nTotalul sesiunii: " << total.valoareNumerica() << " Wh.\n";
        } catch (const EroareSera& eroare) {
            out << textPentruConsola(eroare.what()) << '\n';
        }
    }
}
}

std::filesystem::path gasesteDirectorDate(const std::filesystem::path& executabil) {
    const std::filesystem::path local = "assets";
    std::error_code eroare;
    if (std::filesystem::exists(local / "manual.json", eroare)) {
        return local;
    }
    return executabil.parent_path() / local;
}

int ruleazaDemoArhitectura(const std::filesystem::path& directorDate, std::ostream& out, std::ostream& erori) {
    try {
        const auto date = citesteJson(directorDate / "demo.json");
        const auto tensiune = date.at("tensiune").get<double>();
        const auto initial = ComponentaElectronica::getContorComponente();
        const auto& configuratii = date.at("componente");
        if (!configuratii.is_array() || configuratii.empty()) {
            throw ConfiguratieInvalidaException("Demonstratia cere cel putin o componenta.");
        }
        std::vector<std::unique_ptr<ComponentaElectronica>> componente;
        CircuitElectric circuit(date.at("circuit").get<std::string>(), tensiune);
        out << "=== Demonstratie POO: circuitul serei ===\n"
            << "Tensiunea este in gama standard: "
            << (ComponentaElectronica::esteTensiuneInGamaStandard(tensiune) ? "DA" : "NU") << '\n';
        for (const auto& configuratie : configuratii) {
            auto componenta = citesteRecompensa(configuratie);
            monteazaRecompensa(componenta->clone(), componente.size(), circuit, out);
            componente.push_back(std::move(componenta));
        }
        out << "Componente active pentru demonstratie: "
            << ComponentaElectronica::getContorComponente() - initial
            << ". Piese secundare in circuit: " << circuit.numarComponenteSecundare() << '\n' << circuit;

        const IrigareDupaUmiditate automata;
        const IrigareProgramata programata;
        BilantEnergetic totalAutomat;
        BilantEnergetic totalProgramat;
        for (const auto& valori : date.at("intervale")) {
            const IntervalSera interval(valori.at("radiatie").get<double>(), valori.at("umiditate").get<double>(),
                                       valori.at("durata").get<double>(), valori.at("irigare").get<double>());
            const auto bilantAutomat = circuit.simuleazaSarcinaCircuit(interval, automata);
            const auto bilantProgramat = circuit.simuleazaSarcinaCircuit(interval, programata);
            totalAutomat += bilantAutomat;
            totalProgramat += bilantProgramat;
            out << "\nRadiatie: " << interval.radiatieWmp() << " W/m^2.\n"
                << "Automat: " << bilantAutomat << "\nProgramat: "
                << bilantProgramat << '\n';
            const double deficit = std::max(0.0, -bilantAutomat.valoareNumerica());
            if (deficit > 0) {
                for (const auto& componenta : componente) {
                    if (const auto* acumulator = dynamic_cast<const AcumulatorLitiu*>(componenta.get())) {
                        const auto rezerva = acumulator->rezervaDisponibila(tensiune);
                        out << "Deficit acoperibil din rezerva: "
                            << std::min(deficit, rezerva.valoareNumerica()) << " Wh.\n";
                        break;
                    }
                }
            }
        }

        out << "\nTotal pe aceleasi intervale, inainte de folosirea rezervei:\n"
            << "Automat: " << totalAutomat << "\nProgramat: " << totalProgramat << '\n';

        CircuitElectric copie(circuit);
        copie.optimizeazaSauCalibreazaEchipamente();
        CircuitElectric rezerva(date.at("circuit_rezerva").get<std::string>(),
                               date.at("tensiune_rezerva").get<double>());
        rezerva = copie;
        out << "\nCopie independenta dupa calibrare, atribuita prin Copy-and-Swap:\n" << rezerva;

        const auto& quiz = date.at("quiz");
        std::istringstream configuratieModul(quiz.at("modul").get<std::string>());
        ModulTeoretic modul;
        if (!(configuratieModul >> modul)) {
            throw ConfiguratieInvalidaException("Modul demonstrativ invalid.");
        }
        modul.afiseazaDetaliiEtapa(out);
        out << "Recomandat pentru incepatori: "
            << (modul.esteRecomandatPentruIncepatori() ? "DA" : "NU") << '\n';
        NivelTreasureHunt nivel(quiz.at("id").get<int>(), modul.getDenumire(), modul, *componente.front(),
                                quiz.at("prag").get<int>());
        for (const auto& intrebare : quiz.at("intrebari")) {
            nivel.adaugaIntrebare(citesteIntrebare(intrebare));
        }
        std::ostringstream fisaQuiz;
        fisaQuiz << nivel;
        afiseazaTextPeRanduri(out, textPentruConsola(fisaQuiz.str()));
        const auto raspunsuri = quiz.at("raspunsuri").get<std::vector<int>>();
        auto incercare = nivel;
        const auto scor = incercare.rezolvaQuiz(raspunsuri);
        const auto timp = quiz.at("timp").get<int>();
        int greseli = 0;
        for (std::size_t i = 0; i < raspunsuri.size(); ++i) {
            if (!incercare.getIntrebari()[i].verificaRaspuns(raspunsuri[i])) {
                ++greseli;
            }
        }
        if (incercare.finalizeazaNivel(scor, timp, greseli)) {
            nivel = std::move(incercare);
        }
        out << "Scor quiz demonstrativ: " << scor << ". "
            << (nivel.getEsteCompletat() ? "PROMOVAT" : "RESPINS") << '\n';
        if (nivel.getEsteCompletat()) {
            auto modulPromovat = nivel.getModulTeoretic();
            if (greseli == 0) {
                ++modulPromovat;
            }
            const auto scorTotal = scor + modulPromovat.calculeazaPunctajFinal(timp, greseli);
            out << "Punctaj cu bonusuri in atelierul demonstrativ: " << scorTotal
                << ". Dificultate recomandata: " << nivel.determinaUrmatorulNivelDificultate(scorTotal) << '\n';
        }

        for (const auto& caz : date.at("erori")) {
            try {
                if (caz.contains("configuratie")) {
                    (void)citesteRecompensa(caz.at("configuratie"));
                } else {
                    auto componenta = componente.at(caz.at("componenta").get<std::size_t>())->clone();
                    if (caz.value("defecta", false)) {
                        componenta->marcheazaDefecta();
                    }
                    (void)componenta->simuleazaFunctionare(caz.at("parametru").get<double>(),
                                                          caz.at("tensiune").get<double>());
                }
                erori << "Un caz demonstrativ nu a declansat exceptia asteptata.\n";
                return 1;
            } catch (const EroareSera& eroare) {
                out << "[Prins prin EroareSera] " << textPentruConsola(eroare.what()) << '\n';
            }
        }
        return 0;
    } catch (const std::exception& eroare) {
        erori << "Demonstratia nu poate continua: " << textPentruConsola(eroare.what()) << '\n';
        return 1;
    }
}

int ruleazaMisiuneSera(const std::filesystem::path& directorDate, std::istream& in,
                      std::ostream& out, std::ostream& erori) {
    try {
        const auto date = citesteJson(directorDate / "manual.json");
        const auto dictionar = citesteJson(directorDate / "dictionar.json");
        const auto quizuri = citesteJson(directorDate / "quizuri.json");
        const auto indicii = citesteJson(directorDate / "indicii.json");
        const auto bancaReparatii = citesteBancaReparatii(
            citesteJson(directorDate / "reparatii.json"), dictionar);
        const auto directorTeorie = (directorDate / ".." / "Teorie_electricitate").lexically_normal();
        const auto& piese = date.at("piese");
        RecompenseMisiune recompense;
        if (!piese.is_array() || piese.size() != recompense.size()) {
            throw ConfiguratieInvalidaException("Sera trebuie sa aiba trei piese.");
        }
        std::size_t defecte = 0;
        for (std::size_t i = 0; i < recompense.size(); ++i) {
            const auto& piesa = piese.at(i);
            auto recompensa = citesteRecompensa(piesa.at("recompensa"));
            if (!recompensa->getEsteFunctionala()) {
                ++defecte;
            }
            recompense[i] = std::move(recompensa);
        }
        if (defecte != 2 || !recompense.front()->getEsteFunctionala()) {
            throw ConfiguratieInvalidaException("Prima piesa trebuie sa functioneze, celelalte doua trebuie reparate.");
        }
        auto manual = citesteModule(date.at("module"), quizuri, dictionar, recompense);
        if (!indicii.is_array() || indicii.size() != manual.size() ||
            std::ranges::any_of(indicii, [](const json& indiciu) {
                return !indiciu.is_string() || indiciu.get<std::string>().empty();
            })) {
            throw ConfiguratieInvalidaException("Fiecare nivel trebuie sa aiba un indiciu pentru piesa.");
        }
        CircuitElectric circuit(textPentruConsola(date.at("sera").get<std::string>()),
                                date.at("tensiune").get<double>());
        const auto timpAccelerat = std::chrono::seconds(date.at("secunde_pe_intrebare").get<int>());
        if (timpAccelerat.count() <= 0) {
            throw std::runtime_error("Timpul pentru traseul accelerat trebuie sa fie pozitiv.");
        }

        const auto pregatire = date.at("pregatire_inainte").get<std::map<std::string, std::vector<std::string>>>();
        for (const auto& [cod, lectii] : pregatire) {
            if (!dictionar.contains(cod) || std::ranges::any_of(lectii, [&](const std::string& pregatitoare) {
                    return pregatitoare == cod || !dictionar.contains(pregatitoare);
                })) {
                throw ConfiguratieInvalidaException("Cod necunoscut sau circular in lista lectiilor pregatitoare.");
            }
        }
        afiseazaTextPeRanduri(out, textPentruConsola(date.at("bun_venit").get<std::string>()));
        out << "\nNumele ucenicului: " << std::flush;
        std::string ucenic;
        if (!std::getline(in, ucenic)) {
            return 0;
        }
        ucenic = textPentruConsola(ucenic);
        if (ucenic.find_first_not_of(" \t\r") == std::string::npos) {
            ucenic = "Ucenic";
        }

        std::size_t curenta = 0;
        std::set<std::string> intrebariReparareFolosite;
        std::set<std::string> lectiiDeConsolidat;
        std::set<std::string> studiate;
        std::vector<std::string> parcurs;
        const auto studiaza = [&](const std::string& cod) {
            if (!parcurgeLectia(cod, dictionar, directorTeorie, in, out)) {
                return false;
            }
            if (studiate.insert(cod).second) {
                parcurs.push_back(cod);
            }
            return true;
        };
        while (curenta < manual.size()) {
            auto& modul = manual[curenta];
            auto& nivel = modul.nivel();
            const auto piesaCurenta = curenta / nivelePePiesa();
            const auto ultimulNivelPiesa = (piesaCurenta + 1) * nivelePePiesa() - 1;
            out << "\n=== Capitolul " << nivel.getIdNivel() << "/" << manual.size() << ": "
                << nivel.getTitluNivel() << " ===\nMentor: " << modul.mentor()
                << " | Dificultate: " << nivel.getModulTeoretic().getDificultate() << "\n";
            bool recapitulare = false;
            while (true) {
                for (const auto& cod : modul.subiecte()) {
                    if (!recapitulare && studiate.contains(cod)) {
                        out << "Lectia " << cod << " a fost parcursa ca pregatire pentru un capitol anterior.\n";
                        continue;
                    }
                    const auto introducere = pregatire.find(cod);
                    if (introducere != pregatire.end()) {
                        for (const auto& preliminara : introducere->second) {
                            if (!studiate.contains(preliminara)) {
                                out << "Lectie pregatitoare pentru " << cod << ".\n";
                                if (!studiaza(preliminara)) {
                                    return 0;
                                }
                            }
                        }
                    }
                    if (!studiaza(cod)) {
                        return 0;
                    }
                }
                out << "\nApasa Enter pentru a porni quizul cronometrat." << std::endl;
                std::string confirmare;
                if (!std::getline(in, confirmare)) {
                    return 0;
                }
                std::vector<std::string> lectiiDeParcurs;

                std::vector<int> raspunsuri;
                const auto start = Ceas::now();
                for (const auto& intrebare : nivel.getIntrebari()) {
                    const auto& cod = modul.subiecte()[raspunsuri.size()];
                    std::ostringstream text;
                    text << modul.mentor() << " intreaba: " << intrebare;
                    afiseazaTextPeRanduri(out, textPentruConsola(text.str()));
                    out << "> " << std::flush;
                    const auto raspuns = citesteOptiune(in, out, intrebare.getVariante().size());
                    if (!raspuns) {
                        return 0;
                    }
                    raspunsuri.push_back(*raspuns);
                    if (!intrebare.verificaRaspuns(*raspuns)) {
                        lectiiDeParcurs.push_back(cod);
                    }
                }
                const auto durata = Ceas::now() - start;
                const int scor = nivel.rezolvaQuiz(raspunsuri);
                const auto secunde = std::chrono::duration_cast<std::chrono::seconds>(durata).count();
                out << "Scor: " << scor << " puncte. Timp: " << secunde << " s.\n";
                for (std::size_t i = 0; i < raspunsuri.size(); ++i) {
                    const auto& intrebare = nivel.getIntrebari()[i];
                    if (!intrebare.verificaRaspuns(raspunsuri[i])) {
                        afiseazaTextPeRanduri(out, "Lectia " + modul.subiecte()[i] + ": " +
                            textPentruConsola(intrebare.getIndiciu()));
                    }
                }
                const auto timpRaportat = static_cast<int>(std::min<std::chrono::seconds::rep>(
                    secunde, std::numeric_limits<int>::max()));
                if (!nivel.finalizeazaNivel(scor, timpRaportat, static_cast<int>(lectiiDeParcurs.size()))) {
                    out << "Pragul este " << nivel.getScorMinimPromovare()
                        << " puncte. Traseu INAPOI: recapituleaza lectiile capitolului.\n";
                    recapitulare = true;
                    continue;
                }
                lectiiDeConsolidat.insert(lectiiDeParcurs.begin(), lectiiDeParcurs.end());
                afiseazaTextPeRanduri(out, modul.mentor() + " iti ofera un indiciu pentru piesa: " +
                    textPentruConsola(indicii.at(curenta).get<std::string>()));
                if (curenta < ultimulNivelPiesa) {
                    const auto timpLimita = timpAccelerat * static_cast<std::chrono::seconds::rep>(raspunsuri.size());
                    const bool accelerat = lectiiDeParcurs.empty() && durata < timpLimita;
                    const auto urmator = std::min(curenta + (accelerat ? 2 : 1), ultimulNivelPiesa);
                    if (urmator > curenta + 1) {
                        out << "Traseu SUPER-INAINTE: sari la capitolul " << urmator + 1 << ".\n";
                    } else {
                        out << "Traseu INAINTE: continui la capitolul " << urmator + 1 << ".\n";
                    }
                    curenta = urmator;
                    break;
                }
                auto recompensa = nivel.getComponentaRecompensa()->clone();
                out << "Recompensa castigata: " << recompensa->getDenumire() << ".\n";
                if (!recompensa->getEsteFunctionala()) {
                    out << modul.mentor() << " conduce proba de reparare.\n";
                    const auto proba = selecteazaProba(manual, studiate, intrebariReparareFolosite, lectiiDeConsolidat);
                    const auto rezultat = ruleazaProbaReparare(proba, bancaReparatii,
                        intrebariReparareFolosite, parcurs, dictionar, directorTeorie, in, out);
                    if (rezultat == RezultatReparatie::Esuata) {
                        out << "GAME OVER. Ai pierdut toate componentele. Misiunea s-a incheiat.\n";
                        return 0;
                    }
                    if (rezultat == RezultatReparatie::Abandonata) {
                        return 0;
                    }
                    recompensa->reparaSauCalibreaza();
                    out << "Componenta a fost reparata.\n";
                }
                monteazaRecompensa(std::move(recompensa), piesaCurenta, circuit, out);
                curenta = ultimulNivelPiesa + 1;
                break;
            }
        }
        out << '\n' << ucenic << ", ai reabilitat sera inteligenta in simulator!\n" << circuit;
        simuleazaCircuitulMontat(circuit, in, out);
        return 0;
    } catch (const std::exception& eroare) {
        erori << "Misiunea nu poate continua: " << textPentruConsola(eroare.what()) << '\n';
        return 1;
    }
}

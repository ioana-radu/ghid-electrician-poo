#include "HartaSera.h"

#include <istream>
#include <map>
#include <string>

#include "EroriCircuit.h"

HartaSera::Regiune::Regiune(int x1, int y1, int x2, int y2, Zona zona)
    : stanga(x1), sus(y1), dreapta(x2), jos(y2), tip(zona) {
    if (x1 < 0 || y1 < 0 || x2 >= 480 || y2 >= 246 || x1 > x2 || y1 > y2) {
        throw ConfiguratieInvalidaException("Limite invalide pe harta.");
    }
}

HartaSera::Zona HartaSera::Regiune::zonaLa(int px, int py) const {
    return px >= stanga && px <= dreapta && py >= sus && py <= jos ? tip : Zona::Blocata;
}

HartaSera::HartaSera(std::istream& date) {
    const std::map<std::string, Zona> tipuri{
        {"drum", Zona::Drum}, {"pod", Zona::Pod}, {"atelier", Zona::Atelier},
        {"laborator", Zona::Laborator}, {"sera", Zona::Sera}
    };
    if (!(date >> x >> y)) {
        throw ConfiguratieInvalidaException("Lipseste pozitia de pornire din traseu.txt.");
    }
    std::string tip;
    while (date >> tip) {
        int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
        const auto gasit = tipuri.find(tip);
        if (gasit == tipuri.end() || !(date >> x1 >> y1 >> x2 >> y2)) {
            throw ConfiguratieInvalidaException("Regiune invalida in traseu.txt: " + tip);
        }
        regiuni.emplace_back(x1, y1, x2, y2, gasit->second);
    }
    if (zonaCurenta() == Zona::Blocata) {
        throw ConfiguratieInvalidaException("Pozitia de pornire este blocata.");
    }
}

int HartaSera::pozitieX() const { return x; }
int HartaSera::pozitieY() const { return y; }

HartaSera::Zona HartaSera::zonaLa(int px, int py) const {
    for (const auto& regiune : regiuni) {
        const auto zona = regiune.zonaLa(px, py);
        if (zona != Zona::Blocata) {
            return zona;
        }
    }
    return Zona::Blocata;
}

HartaSera::Zona HartaSera::zonaCurenta() const {
    return zonaLa(x, y);
}

void HartaSera::pas(int dx, int dy) {
    if (dx < -1 || dx > 1 || dy < -1 || dy > 1) {
        throw ConfiguratieInvalidaException("Un pas poate avea cel mult un pixel pe fiecare axa.");
    }
    // Verificam axele separat pentru a putea aluneca de-a lungul unui obstacol.
    if (zonaLa(x + dx, y) != Zona::Blocata) {
        x += dx;
    }
    if (zonaLa(x, y + dy) != Zona::Blocata) {
        y += dy;
    }
}

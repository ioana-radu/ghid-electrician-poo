#include "FereastraSera.h"
#include "HartaSera.h"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

namespace {
using Zona = HartaSera::Zona;

bool esteIntrare(Zona zona) {
    return zona == Zona::Atelier || zona == Zona::Laborator || zona == Zona::Sera;
}

sf::String indicatie(Zona zona) {
    switch (zona) {
        case Zona::Atelier: return U"E   Atelier";
        case Zona::Laborator: return U"E   Laborator";
        case Zona::Sera: return U"E   Sera inteligentă";
        case Zona::Pod: return U"Pod   →   Seră";
        default: return U"WASD / Săgeți   Mers";
    }
}

void deplaseaza(HartaSera& traseu, float secunde, float& rest) {
    using Tasta = sf::Keyboard::Key;
    const auto apasata = [](Tasta a, Tasta b) {
        return sf::Keyboard::isKeyPressed(a) || sf::Keyboard::isKeyPressed(b);
    };
    const int dx = apasata(Tasta::D, Tasta::Right) - apasata(Tasta::A, Tasta::Left);
    const int dy = apasata(Tasta::S, Tasta::Down) - apasata(Tasta::W, Tasta::Up);
    if (dx == 0 && dy == 0) {
        rest = 0.f;
        return;
    }
    constexpr float viteza = 62.f;
    rest += viteza * std::min(secunde, 0.1f) / (dx != 0 && dy != 0 ? std::sqrt(2.f) : 1.f);
    while (rest >= 1.f) {
        traseu.pas(dx, dy);
        rest -= 1.f;
    }
}

std::filesystem::path cautaFont() {
    for (const auto* cale : {"C:/Windows/Fonts/segoeuib.ttf",
                             "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
                             "/System/Library/Fonts/Supplemental/Arial Bold.ttf"}) {
        if (std::filesystem::exists(cale)) {
            return cale;
        }
    }
    throw std::runtime_error("Lipseste un font compatibil cu limba romana.");
}

sf::View vedere(sf::Vector2u marime) {
    const unsigned factor = std::max(1u, std::min(marime.x / 480u, marime.y / 270u));
    const unsigned latime = 480u * factor;
    const unsigned inaltime = 270u * factor;
    const float x = static_cast<float>(std::max(marime.x, latime));
    const float y = static_cast<float>(std::max(marime.y, inaltime));
    sf::View scena(sf::FloatRect({0, 0}, {480, 270}));
    scena.setViewport({{static_cast<float>((std::max(marime.x, latime) - latime) / 2) / x,
                        static_cast<float>((std::max(marime.y, inaltime) - inaltime) / 2) / y},
                       {static_cast<float>(latime) / x, static_cast<float>(inaltime) / y}});
    return scena;
}

void plaseaza(sf::RenderTarget& tinta, const sf::Texture& textura, sf::Vector2f pozitie) {
    sf::Sprite obiect(textura);
    obiect.setPosition(pozitie);
    tinta.draw(obiect);
}

void mesaj(sf::RenderTarget& tinta, const sf::Font& font, const sf::String& continut,
           sf::Vector2f centru, unsigned dimensiune, sf::Color culoare) {
    sf::Text text(font, continut, dimensiune);
    const auto limite = text.getLocalBounds();
    const auto pozitie = centru - limite.getCenter();
    text.setPosition({std::round(pozitie.x), std::round(pozitie.y)});
    text.setFillColor(culoare);
    tinta.draw(text);
}
}

void deschideFereastra(const std::filesystem::path& directorDate) {
    sf::RenderWindow fereastra(sf::VideoMode({960, 540}), "Ghidul Electricianului");
    fereastra.setMinimumSize(sf::Vector2u{480, 270});
    fereastra.setFramerateLimit(60);
    fereastra.setKeyRepeatEnabled(false);
    fereastra.setView(vedere(fereastra.getSize()));
    const auto imagini = directorDate / "grafica";
    const sf::Texture harta(imagini / "harta.png");
    const sf::Texture laborator(imagini / "laborator.png");
    const sf::Texture ucenica(imagini / "ucenica.png");
    const sf::Texture panou(imagini / "panou.png");
    const sf::Texture pompa(imagini / "pompa.png");
    const sf::Texture senzor(imagini / "senzor.png");
    const sf::Font font(cautaFont());
    const sf::Color crem(255, 241, 208);
    const sf::Color galben(255, 182, 39);
    sf::RectangleShape bara({480, 24});
    bara.setPosition({0, 246});
    bara.setFillColor(sf::Color(10, 32, 36, 240));
    std::ifstream fisier(imagini / "traseu.txt");
    HartaSera traseu(fisier);
    Zona interior = Zona::Drum;
    sf::Clock ceas;
    float rest = 0.f;
    while (fereastra.isOpen()) {
        const auto secunde = ceas.restart().asSeconds();
        while (const auto eveniment = fereastra.pollEvent()) {
            if (eveniment->is<sf::Event::Closed>()) {
                return;
            }
            if (const auto* redimensionare = eveniment->getIf<sf::Event::Resized>()) {
                fereastra.setView(vedere(redimensionare->size));
            }
            if (const auto* tasta = eveniment->getIf<sf::Event::KeyPressed>()) {
                if (tasta->code == sf::Keyboard::Key::Escape) {
                    return;
                }
                if (tasta->code == sf::Keyboard::Key::Enter || tasta->code == sf::Keyboard::Key::E) {
                    if (esteIntrare(interior)) {
                        interior = Zona::Drum;
                    } else if (esteIntrare(traseu.zonaCurenta())) {
                        interior = traseu.zonaCurenta();
                    }
                }
            }
        }
        fereastra.clear(sf::Color(8, 24, 28));
        if (fereastra.hasFocus() && !esteIntrare(interior)) {
            deplaseaza(traseu, secunde, rest);
        }
        if (interior == Zona::Laborator) {
            plaseaza(fereastra, laborator, {0, 0});
            mesaj(fereastra, font, U"Legea lui Ohm", {220, 62}, 16, crem);
            mesaj(fereastra, font, U"U = R × I", {220, 90}, 21, galben);
            mesaj(fereastra, font, U"Tensiune, rezistență și curent", {220, 119}, 11, crem);
            plaseaza(fereastra, ucenica, {199, 183});
        } else {
            plaseaza(fereastra, harta, {0, 0});
            plaseaza(fereastra, panou, {394, 142});
            plaseaza(fereastra, pompa, {366, 135});
            plaseaza(fereastra, senzor, {362, 163});
            plaseaza(fereastra, ucenica, {static_cast<float>(traseu.pozitieX() - 9),
                                        static_cast<float>(traseu.pozitieY() - 32)});
            if (interior == Zona::Atelier || interior == Zona::Sera) {
                sf::RectangleShape panouInfo({300, 82});
                panouInfo.setPosition({90, 35});
                panouInfo.setFillColor(sf::Color(10, 32, 36, 245));
                fereastra.draw(panouInfo);
                const bool atelier = interior == Zona::Atelier;
                mesaj(fereastra, font, atelier ? U"Atelier de reparații" : U"Sera inteligentă",
                      {240, 56}, 15, galben);
                mesaj(fereastra, font, atelier ? U"Aici vei repara senzorul și pompa." : U"Aici vei monta piesele circuitului.",
                      {240, 79}, 12, crem);
                mesaj(fereastra, font, U"Studiază lecțiile la laborator.", {240, 98}, 11, crem);
            }
        }
        fereastra.draw(bara);
        mesaj(fereastra, font, interior == Zona::Laborator ? U"Laborator" : U"Harta serei", {72, 258}, 12, galben);
        mesaj(fereastra, font, esteIntrare(interior) ? sf::String(U"E   Înapoi la hartă") : indicatie(traseu.zonaCurenta()),
              {254, 258}, 11, crem);
        mesaj(fereastra, font, U"Esc   Meniu", {429, 258}, 11, crem);
        fereastra.display();
    }
}

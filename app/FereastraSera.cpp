#include "FereastraSera.h"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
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
    bool inLaborator = false;
    while (fereastra.isOpen()) {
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
                if (tasta->code == sf::Keyboard::Key::Enter) {
                    inLaborator = !inLaborator;
                }
            }
        }
        fereastra.clear(sf::Color(8, 24, 28));
        if (inLaborator) {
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
            plaseaza(fereastra, ucenica, {199, 135});
        }
        fereastra.draw(bara);
        mesaj(fereastra, font, inLaborator ? U"Laborator" : U"Sera inteligentă", {72, 258}, 12, galben);
        mesaj(fereastra, font, inLaborator ? U"Enter   Înapoi la hartă" : U"Enter   Intră în laborator",
              {254, 258}, 11, crem);
        mesaj(fereastra, font, U"Esc   Meniu", {429, 258}, 11, crem);
        fereastra.display();
    }
}

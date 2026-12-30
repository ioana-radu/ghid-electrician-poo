#ifndef HARTA_SERA_H
#define HARTA_SERA_H

#include <iosfwd>
#include <vector>

class HartaSera {
public:
    enum class Zona { Blocata, Drum, Pod, Atelier, Laborator, Sera };

private:
    class Regiune {
        int stanga, sus, dreapta, jos;
        Zona tip;

    public:
        Regiune(int x1, int y1, int x2, int y2, Zona zona);
        [[nodiscard]] Zona zonaLa(int px, int py) const;
    };

    std::vector<Regiune> regiuni;
    int x = 0;
    int y = 0;
    [[nodiscard]] Zona zonaLa(int px, int py) const;

public:
    explicit HartaSera(std::istream& date);
    [[nodiscard]] int pozitieX() const;
    [[nodiscard]] int pozitieY() const;
    [[nodiscard]] Zona zonaCurenta() const;
    void pas(int dx, int dy);
};

#endif

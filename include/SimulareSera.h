#ifndef SIMULARE_SERA_H
#define SIMULARE_SERA_H

#include <cmath>
#include <iosfwd>

// The tag prevents mixing power and energy in calculations.
template <typename Unitate>
class MarimeElectrica {
    double valoare;

public:
    explicit constexpr MarimeElectrica(double valoareInitiala) : valoare(valoareInitiala) {}
    [[nodiscard]] constexpr double valoareNumerica() const { return valoare; }
};

class UnitateWatt;
class UnitateWattOra;
using PutereW = MarimeElectrica<UnitateWatt>;
using EnergieWh = MarimeElectrica<UnitateWattOra>;

template <typename Unitate>
[[nodiscard]] bool esteFinita(MarimeElectrica<Unitate> marime) {
    return std::isfinite(marime.valoareNumerica());
}

[[nodiscard]] EnergieWh energiePeDurata(PutereW putere, double minute);

class BilantEnergetic {
    EnergieWh productie;
    EnergieWh consum;

public:
    BilantEnergetic();
    explicit BilantEnergetic(EnergieWh contributie);
    BilantEnergetic(EnergieWh produsa, EnergieWh consumata);
    BilantEnergetic(const BilantEnergetic& altul);
    BilantEnergetic& operator=(const BilantEnergetic& altul);
    ~BilantEnergetic();

    BilantEnergetic& operator+=(const BilantEnergetic& altul);
    [[nodiscard]] double valoareNumerica() const;

    friend std::ostream& operator<<(std::ostream& out, const BilantEnergetic& bilant);
};

std::istream& operator>>(std::istream& in, BilantEnergetic& bilant);
[[nodiscard]] BilantEnergetic operator+(BilantEnergetic total, const BilantEnergetic& interval);

class IntervalSera {
    double radiatie;
    double umiditate;
    double minute;
    double minuteProgramate;

public:
    IntervalSera(double radiatieWmp, double umiditateProcent, double durataMinute,
                 double irigareProgramataMinute);
    [[nodiscard]] static IntervalSera citeste(std::istream& in);
    [[nodiscard]] double radiatieWmp() const;
    [[nodiscard]] double umiditateProcent() const;
    [[nodiscard]] double durataMinute() const;
    [[nodiscard]] double irigareProgramataMinute() const;
};

class SenzorMonitorizare;

// Strategy: the circuit delegates the irrigation decision to a policy selected by the caller.
class PoliticaIrigare {
public:
    virtual ~PoliticaIrigare();
    [[nodiscard]] virtual double decideDurata(const IntervalSera& interval,
                                             const SenzorMonitorizare* senzor) const = 0;
};

class IrigareDupaUmiditate final : public PoliticaIrigare {
public:
    [[nodiscard]] double decideDurata(const IntervalSera& interval,
                                     const SenzorMonitorizare* senzor) const override;
};

class IrigareProgramata final : public PoliticaIrigare {
public:
    [[nodiscard]] double decideDurata(const IntervalSera& interval,
                                     const SenzorMonitorizare* senzor) const override;
};

#endif

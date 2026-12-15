#include "SimulareSera.h"

#include <cmath>
#include <istream>
#include <ostream>

#include "EroriCircuit.h"
#include "SenzorMonitorizare.h"

EnergieWh energiePeDurata(PutereW putere, double minute) {
    if (!esteFinita(putere) || !std::isfinite(minute) || minute < 0) {
        throw ConfiguratieInvalidaException("Puterea trebuie sa fie finita, iar durata finita si nenegativa.");
    }
    return EnergieWh(putere.valoareNumerica() * (minute / 60.0));
}

BilantEnergetic::BilantEnergetic() : BilantEnergetic(EnergieWh(0), EnergieWh(0)) {}

BilantEnergetic::BilantEnergetic(EnergieWh contributie)
    : BilantEnergetic(contributie.valoareNumerica() < 0 ? EnergieWh(0) : contributie,
                     contributie.valoareNumerica() < 0 ? EnergieWh(-contributie.valoareNumerica()) : EnergieWh(0)) {}

BilantEnergetic::BilantEnergetic(EnergieWh produsa, EnergieWh consumata)
    : productie(produsa), consum(consumata) {
    if (!esteFinita(productie) || productie.valoareNumerica() < 0 ||
        !esteFinita(consum) || consum.valoareNumerica() < 0) {
        throw ConfiguratieInvalidaException("Productia si consumul trebuie sa fie valori finite, nenegative.");
    }
}

BilantEnergetic::BilantEnergetic(const BilantEnergetic& altul) = default;
BilantEnergetic& BilantEnergetic::operator=(const BilantEnergetic& altul) = default;
BilantEnergetic::~BilantEnergetic() = default;

BilantEnergetic& BilantEnergetic::operator+=(const BilantEnergetic& altul) {
    *this = BilantEnergetic(EnergieWh(productie.valoareNumerica() + altul.productie.valoareNumerica()),
                          EnergieWh(consum.valoareNumerica() + altul.consum.valoareNumerica()));
    return *this;
}

double BilantEnergetic::valoareNumerica() const {
    return productie.valoareNumerica() - consum.valoareNumerica();
}

std::ostream& operator<<(std::ostream& out, const BilantEnergetic& bilant) {
    return out << "Bilant energetic (productie minus consum): " << bilant.valoareNumerica()
               << " Wh. Productie: " << bilant.productie.valoareNumerica()
               << " Wh. Consum: " << bilant.consum.valoareNumerica() << " Wh.";
}

std::istream& operator>>(std::istream& in, BilantEnergetic& bilant) {
    double produsa = 0;
    double consumata = 0;
    if (in >> produsa >> consumata) {
        if (!std::isfinite(produsa) || !std::isfinite(consumata) || produsa < 0 || consumata < 0) {
            in.setstate(std::ios::failbit);
        } else {
            bilant = BilantEnergetic(EnergieWh(produsa), EnergieWh(consumata));
        }
    }
    return in;
}

BilantEnergetic operator+(BilantEnergetic total, const BilantEnergetic& interval) {
    total += interval;
    return total;
}

IntervalSera::IntervalSera(double radiatieWmp, double umiditateProcent, double durataMinute,
                           double irigareProgramataMinute)
    : radiatie(radiatieWmp), umiditate(umiditateProcent), minute(durataMinute),
      minuteProgramate(irigareProgramataMinute) {
    if (!std::isfinite(radiatie) || radiatie < 0 ||
        !std::isfinite(umiditate) || umiditate < 0 || umiditate > 100 ||
        !std::isfinite(minute) || minute <= 0 ||
        !std::isfinite(minuteProgramate) || minuteProgramate < 0 || minuteProgramate > minute) {
        throw ConfiguratieInvalidaException("Date invalide pentru intervalul de simulare.");
    }
}

double IntervalSera::radiatieWmp() const { return radiatie; }
double IntervalSera::umiditateProcent() const { return umiditate; }
double IntervalSera::durataMinute() const { return minute; }
double IntervalSera::irigareProgramataMinute() const { return minuteProgramate; }

IntervalSera IntervalSera::citeste(std::istream& in) {
    double radiatieCitita = 0;
    double umiditateCitita = 0;
    double durataCitita = 0;
    double irigareMinute = 0;
    if (!(in >> radiatieCitita >> umiditateCitita >> durataCitita >> irigareMinute)) {
        throw ConfiguratieInvalidaException("Introdu patru numere separate prin spatii.");
    }
    in >> std::ws;
    if (!in.eof()) {
        throw ConfiguratieInvalidaException("Intervalul trebuie sa contina exact patru valori.");
    }
    return IntervalSera(radiatieCitita, umiditateCitita, durataCitita, irigareMinute);
}

PoliticaIrigare::~PoliticaIrigare() = default;

double IrigareDupaUmiditate::decideDurata(const IntervalSera& interval,
                                          const SenzorMonitorizare* senzor) const {
    if (!senzor) {
        throw ConfiguratieInvalidaException("Irigarea automata cere un senzor de umiditate.");
    }
    return senzor->necesitaIrigare(interval.umiditateProcent()) ? interval.irigareProgramataMinute() : 0.0;
}

double IrigareProgramata::decideDurata(const IntervalSera& interval, const SenzorMonitorizare*) const {
    return interval.irigareProgramataMinute();
}

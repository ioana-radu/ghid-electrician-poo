#include "SimulareSera.h"

#include <cmath>
#include <istream>

#include "EroriCircuit.h"
#include "SenzorMonitorizare.h"

EnergieWh energiePeDurata(PutereW putere, double minute) {
    return EnergieWh(putere.valoareNumerica() * (minute / 60.0));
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

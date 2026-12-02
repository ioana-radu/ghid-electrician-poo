#include "SenzorMonitorizare.h"

#include <iostream>
#include <utility>

#include "EroriCircuit.h"

void SenzorMonitorizare::valideazaParametriSenzor() const {
    if (marimeMasurata.empty()) {
        throw ConfiguratieInvalidaException("Marimea fizica masurata de senzor nu poate fi vida!");
    }
}

SenzorMonitorizare::SenzorMonitorizare(std::string denumireComp, double tensiuneNominalaComp,
                                       double curentMaximComp, bool functional,
                                       std::string marime, double prag, double calibrareOffset, Rol rolSenzor)
    : ComponentaElectronica(std::move(denumireComp), tensiuneNominalaComp, curentMaximComp, functional),
      marimeMasurata(std::move(marime)),
      pragAlerta(prag),
      valoareCalibrareOffset(calibrareOffset),
      rol(rolSenzor) {
    valideazaParametriSenzor();
}

std::unique_ptr<ComponentaElectronica> SenzorMonitorizare::clone() const {
    return std::make_unique<SenzorMonitorizare>(*this);
}

double SenzorMonitorizare::simuleazaFunctionare(double, double tensiuneAlimentare) {
    if (!getEsteFunctionala()) {
        throw ComponentaDefectaException("Senzorul '" + getDenumire() + "' este defect si genereaza citiri eronate!");
    }
    if (!verificaCompatibilitateTensiune(tensiuneAlimentare)) {
        throw TensiuneInvalidaException("Tensiunea de alimentare a senzorului (" +
                                        std::to_string(tensiuneAlimentare) + " V) este periculoasa!");
    }

    const double consumSemnalW = tensiuneAlimentare * 0.015;
    return consumSemnalW;
}

EnergieWh SenzorMonitorizare::energieInInterval(const IntervalSera& interval, double, double tensiune) {
    const PutereW consum(-simuleazaFunctionare(interval.umiditateProcent(), tensiune));
    return energiePeDurata(consum, interval.durataMinute());
}

bool SenzorMonitorizare::necesitaIrigare(double citire) const {
    if (!getEsteFunctionala()) {
        throw ComponentaDefectaException("Senzorul '" + getDenumire() + "' nu poate comanda irigarea.");
    }
    return citire + valoareCalibrareOffset < pragAlerta;
}

bool SenzorMonitorizare::masoaraUmiditateaSolului() const {
    return rol == Rol::UmiditateSol;
}

std::string SenzorMonitorizare::getTipComponenta() const {
    return "Senzor Monitorizare";
}

void SenzorMonitorizare::afiseazaDetaliiSpecifice(std::ostream& out) const {
    out << "  - Marime monitorizata: " << marimeMasurata << "\n"
        << "  - Prag de alerta: " << pragAlerta << "\n"
        << "  - Offset calibrare: " << valoareCalibrareOffset << "\n";
}

void SenzorMonitorizare::autocalibrare(double referintaZero) {
    valoareCalibrareOffset = -referintaZero;
}

bool SenzorMonitorizare::esteStareCritica(double citireMediu) const {
    return (citireMediu + valoareCalibrareOffset) >= pragAlerta;
}

const std::string& SenzorMonitorizare::getMarimeMasurata() const {
    return marimeMasurata;
}

double SenzorMonitorizare::getPragAlerta() const {
    return pragAlerta;
}

double SenzorMonitorizare::getValoareCalibrareOffset() const {
    return valoareCalibrareOffset;
}

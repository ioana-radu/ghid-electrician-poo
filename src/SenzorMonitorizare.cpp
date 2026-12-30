#include "SenzorMonitorizare.h"

#include <iostream>
#include <cmath>
#include <utility>

#include "EroriCircuit.h"

class SenzorMonitorizare::ProfilCalibrare {
    double pragAlerta;
    double offset;

public:
    ProfilCalibrare(double prag, double corectie);
    [[nodiscard]] bool atingePragul(double citire) const;
    [[nodiscard]] double prag() const;
    [[nodiscard]] double corectie() const;
    void calibreazaLaZero(double referinta);
};

SenzorMonitorizare::ProfilCalibrare::ProfilCalibrare(double prag, double corectie)
    : pragAlerta(prag), offset(corectie) {
    if (!std::isfinite(prag) || !std::isfinite(corectie)) {
        throw ConfiguratieInvalidaException("Pragul si offsetul senzorului trebuie sa fie finite.");
    }
}

bool SenzorMonitorizare::ProfilCalibrare::atingePragul(double citire) const {
    return citire + offset >= pragAlerta;
}

double SenzorMonitorizare::ProfilCalibrare::prag() const {
    return pragAlerta;
}

double SenzorMonitorizare::ProfilCalibrare::corectie() const {
    return offset;
}

void SenzorMonitorizare::ProfilCalibrare::calibreazaLaZero(double referinta) {
    if (!std::isfinite(referinta)) {
        throw ConfiguratieInvalidaException("Referinta de calibrare trebuie sa fie finita.");
    }
    offset = -referinta;
}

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
      calibrare(std::make_unique<ProfilCalibrare>(prag, calibrareOffset)),
      rol(rolSenzor) {
    valideazaParametriSenzor();
}

SenzorMonitorizare::SenzorMonitorizare(const SenzorMonitorizare& altul)
    : ComponentaElectronica(altul), marimeMasurata(altul.marimeMasurata),
      calibrare(std::make_unique<ProfilCalibrare>(*altul.calibrare)), rol(altul.rol) {}

SenzorMonitorizare& SenzorMonitorizare::operator=(const SenzorMonitorizare& altul) {
    if (this != &altul) {
        auto marimeNoua = altul.marimeMasurata;
        auto profilNou = std::make_unique<ProfilCalibrare>(*altul.calibrare);
        ComponentaElectronica::operator=(altul);
        marimeMasurata = std::move(marimeNoua);
        calibrare = std::move(profilNou);
        rol = altul.rol;
    }
    return *this;
}

SenzorMonitorizare::~SenzorMonitorizare() = default;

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
    if (!std::isfinite(citire)) {
        throw ConfiguratieInvalidaException("Citirea senzorului trebuie sa fie finita.");
    }
    return !calibrare->atingePragul(citire);
}

bool SenzorMonitorizare::masoaraUmiditateaSolului() const {
    return rol == Rol::UmiditateSol;
}

std::string SenzorMonitorizare::getTipComponenta() const {
    return "Senzor Monitorizare";
}

void SenzorMonitorizare::afiseazaDetaliiSpecifice(std::ostream& out) const {
    out << "  - Marime monitorizata: " << marimeMasurata << "\n"
        << "  - Prag de alerta: " << calibrare->prag() << "\n"
        << "  - Offset calibrare: " << calibrare->corectie() << "\n";
}

void SenzorMonitorizare::autocalibrare(double referintaZero) {
    calibrare->calibreazaLaZero(referintaZero);
}

bool SenzorMonitorizare::esteStareCritica(double citireMediu) const {
    return calibrare->atingePragul(citireMediu);
}

const std::string& SenzorMonitorizare::getMarimeMasurata() const {
    return marimeMasurata;
}

double SenzorMonitorizare::getPragAlerta() const {
    return calibrare->prag();
}

double SenzorMonitorizare::getValoareCalibrareOffset() const {
    return calibrare->corectie();
}

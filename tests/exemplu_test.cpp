#undef NDEBUG
#include <cassert>
#include <chrono>
#include <cmath>
#include <fstream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "ActuatorSera.h"
#include "AcumulatorLitiu.h"
#include "CircuitElectric.h"
#include "ComponentaElectronica.h"
#include "EroriCircuit.h"
#include "HartaSera.h"
#include "IntrebareQuiz.h"
#include "ModulDeStudiu.h"
#include "ModulTeoretic.h"
#include "NivelTreasureHunt.h"
#include "PanouSolar.h"
#include "SenzorMonitorizare.h"

namespace {
void verificaHarta() {
    using Zona = HartaSera::Zona;
    std::ifstream fisier("assets/grafica/traseu.txt");
    const HartaSera start(fisier);
    const auto mergi = [](HartaSera& harta, int dx, int dy, int pasi) {
        for (int i = 0; i < pasi; ++i) {
            harta.pas(dx, dy);
        }
    };
    auto laborator = start;
    mergi(laborator, 0, -1, 100);
    assert(laborator.zonaCurenta() == Zona::Laborator);
    assert(laborator.pozitieY() == 116);

    auto atelier = start;
    mergi(atelier, 0, -1, 16);
    mergi(atelier, -1, 0, 84);
    mergi(atelier, 0, -1, 4);
    mergi(atelier, -1, 0, 14);
    mergi(atelier, 0, -1, 24);
    assert(atelier.zonaCurenta() == Zona::Atelier);

    auto sera = start;
    mergi(sera, 0, -1, 19);
    mergi(sera, 1, 0, 100);
    assert(sera.zonaCurenta() == Zona::Pod);
    mergi(sera, 0, 1, 50);
    assert(sera.pozitieY() == 151);
    mergi(sera, 0, -1, 50);
    assert(sera.pozitieY() == 145);
    mergi(sera, 1, 0, 37);
    mergi(sera, 0, -1, 8);
    mergi(sera, 1, 0, 20);
    mergi(sera, 0, -1, 25);
    assert(sera.zonaCurenta() == Zona::Sera);
    assert(sera.pozitieX() == 365 && sera.pozitieY() == 124);
    assert(start.pozitieX() == 208 && start.pozitieY() == 167);
    std::istringstream invalid("0 0 drum 10 10 20 20");
    bool respins = false;
    try {
        const HartaSera imposibila(invalid);
    } catch (const ConfiguratieInvalidaException&) {
        respins = true;
    }
    assert(respins);
}

void verificaProgresCapitol() {
    using namespace std::chrono_literals;
    using Traseu = ModulDeStudiu::Traseu;
    const auto capitol = [](int id) {
        const PanouSolar panou("Panou", 24, 2, true, 0.2, 1, 30);
        NivelTreasureHunt nivel(id, "Circuit", ModulTeoretic("Circuit", 1, 0, true), panou, 50);
        nivel.adaugaIntrebare(IntrebareQuiz("Tensiune?", {"V", "A"}, 0, 50, "Volt"));
        nivel.adaugaIntrebare(IntrebareQuiz("Curent?", {"V", "A"}, 1, 50, "Amper"));
        return ModulDeStudiu(nivel, {"tensiune", "curent"}, "Mentor");
    };
    auto modul = capitol(1);
    auto copie = modul;
    const auto esec = modul.evalueaza({1, 0}, 3s, 5s);
    assert(esec == Traseu::Recapitulare);
    assert(modul.scor() == 0 && modul.raspunsuriGresite().size() == 2);
    assert(!modul.nivel().getEsteCompletat());
    const auto reluare = modul.evalueaza({0, 1}, 9s, 5s);
    const auto direct = copie.evalueaza({0, 1}, 9s, 5s);
    assert(reluare == Traseu::Accelerat && direct == reluare);
    assert(modul.scor() == 100 && copie.scor() == modul.scor());
    assert(modul.raspunsuriGresite().empty());
    const auto limita = capitol(1).evalueaza({0, 1}, 10s, 5s);
    assert(limita == Traseu::Inainte);
    auto partial = capitol(2);
    const auto prag = partial.evalueaza({0, 0}, 1s, 5s);
    assert(prag == Traseu::Inainte && partial.scor() == 50);
    assert(partial.subiecte().at(partial.raspunsuriGresite().at(0)) == "curent");
    const auto penultim = capitol(4).evalueaza({0, 1}, 1s, 5s);
    assert(penultim == Traseu::Inainte);
    auto final = capitol(5);
    const auto premiu = final.evalueaza({0, 1}, 1s, 5s);
    assert(premiu == Traseu::Recompensa);
    assert(final.nivel().getComponentaRecompensa()->getDenumire() == "Panou");
    try {
        (void)final.evalueaza({0, 1}, 1s, 5s);
        assert(false && "Un capitol finalizat nu poate acorda din nou recompensa");
    } catch (const ConfiguratieInvalidaException&) {
        assert(final.nivel().getEsteCompletat());
    }
}

void verificaOperatoriBilant() {
    BilantEnergetic primul;
    std::istringstream intrare("100 30");
    intrare >> primul;
    assert(!intrare.fail());
    const BilantEnergetic alDoilea(EnergieWh(10), EnergieWh(20));
    const auto suma = primul + alDoilea;
    assert(primul.valoareNumerica() == 70);
    assert(alDoilea.valoareNumerica() == -10);
    assert(suma.valoareNumerica() == 60);
    primul += alDoilea;
    assert(primul.valoareNumerica() == suma.valoareNumerica());
    std::ostringstream afisare;
    afisare << primul;
    assert(afisare.str().find("Productie: 110 Wh") != std::string::npos);
    assert(afisare.str().find("Consum: 50 Wh") != std::string::npos);
    for (const auto* text : {"-1 5", "5 -1", "3", "7 abc"}) {
        std::istringstream dateInvalide(text);
        dateInvalide >> primul;
        assert(dateInvalide.fail());
        std::ostringstream dupa;
        dupa << primul;
        assert(dupa.str() == afisare.str());
    }
}

void verificaParametriElectrici() {
    const auto verificaRespingere = [](const auto& operatie) {
        const int initial = ComponentaElectronica::getContorComponente();
        try {
            operatie();
        } catch (const EroareSera&) {
            assert(ComponentaElectronica::getContorComponente() == initial);
            return;
        }
        assert(false && "Parametru invalid acceptat");
    };
    const double infinit = std::numeric_limits<double>::infinity();
    const double nanValue = std::numeric_limits<double>::quiet_NaN();
    for (double x : {0.0, -1.0, nanValue, infinit, -infinit}) {
        verificaRespingere([x] { (void)CircuitElectric("Sera", x); });
        verificaRespingere([x] { (void)AcumulatorLitiu("Baterie", x, 2, true, 10); });
        verificaRespingere([x] { (void)AcumulatorLitiu("Baterie", 24, x, true, 10); });
        verificaRespingere([x] { (void)AcumulatorLitiu("Baterie", 24, 2, true, x); });
        verificaRespingere([x] { (void)ActuatorSera("Pompa", 24, 2, true, "Irigare", x); });
        verificaRespingere([x] { (void)PanouSolar("Panou", 24, 2, true, x, 1, 30); });
    }
    PanouSolar panou("Panou", 24, 2, true, 0.2, 1, 0);
    const SenzorMonitorizare senzor("Sol", 24, 0.05, true, "Umiditate", 30, 0);
    for (double x : {nanValue, infinit, -infinit}) {
        verificaRespingere([&] { (void)panou.simuleazaFunctionare(x, 24); });
        verificaRespingere([&] { (void)panou.simuleazaFunctionare(500, x); });
        verificaRespingere([&] { (void)senzor.necesitaIrigare(x); });
    }
    const double noaptea = panou.simuleazaFunctionare(0, 24);
    assert(noaptea == 0);
}
}

int main() {
    verificaHarta();
    verificaProgresCapitol();
    verificaOperatoriBilant();
    verificaParametriElectrici();
    // =========================================================================
    // PARTEA 1: Testare ModulTeoretic
    // =========================================================================
    {
        ModulTeoretic mImplicit;
        assert(mImplicit.getDenumire() == "Necunoscut");
        assert(mImplicit.getDificultate() == 1);
        assert(mImplicit.getPuncte() == 0);
        assert(!mImplicit.getEsteDeblocat());
        assert(mImplicit.esteRecomandatPentruIncepatori());
        assert(ModulTeoretic::limiteazaDificultatea(0) == 1);
        assert(ModulTeoretic::limiteazaDificultatea(22) == 21);

        ModulTeoretic mParam("Circuite Serie-Paralel", 2, 50, true);
        assert(mParam.getDenumire() == "Circuite Serie-Paralel");
        assert(mParam.getDificultate() == 2);
        assert(mParam.getPuncte() == 50);
        assert(mParam.getEsteDeblocat());

        // Constructor de copiere si operator=
        ModulTeoretic copie(mParam);
        assert(copie.getDenumire() == mParam.getDenumire());
        const ModulTeoretic* ptrCopie = &copie;
        copie = *ptrCopie;
        assert(copie.getDenumire() == mParam.getDenumire());

        // Modificari
        mImplicit.setDenumire("Instalatii Domestice");
        mImplicit.setDificultate(4);
        mImplicit.setPuncte(80);
        mImplicit.setEsteDeblocat(true);
        assert(mImplicit.getDenumire() == "Instalatii Domestice");
        assert(mImplicit.getDificultate() == 4);

        // Operator ++
        const ModulTeoretic& ref = ++mImplicit;
        assert(&ref == &mImplicit);
        assert(mImplicit.getPuncte() == 90);

        // Calcul punctaj adaptiv
        assert(mParam.calculeazaPunctajFinal(40, 0) == 115);
        assert(mParam.calculeazaPunctajFinal(80, 50) == 0);

        // Afisare stream
        std::ostringstream oss;
        mParam.afiseazaDetaliiEtapa(oss);
        assert(oss.str().find("Circuite") != std::string::npos);
        std::istringstream dateModul("Comanda_pompei 4 20 1");
        dateModul >> copie;
        assert(!dateModul.fail());
        assert(copie.getDenumire() == "Comanda_pompei");
        assert(mParam < copie);
        std::istringstream dateCuTitluCompus("\"Comanda pompei\" 4 20 1");
        dateCuTitluCompus >> copie;
        assert(!dateCuTitluCompus.fail());
        assert(copie.getDenumire() == "Comanda pompei");
        std::istringstream dateInvalide("Modul_invalid 22 20 1");
        dateInvalide >> copie;
        assert(dateInvalide.fail());
        assert(copie.getDenumire() == "Comanda pompei");
    }

    // =========================================================================
    // PARTEA 2: Testare Membri Statici ComponentaElectronica
    // =========================================================================
    {
        assert(ComponentaElectronica::esteTensiuneInGamaStandard(12.0));
        assert(ComponentaElectronica::esteTensiuneInGamaStandard(24.0));
        assert(ComponentaElectronica::esteTensiuneInGamaStandard(230.0));
        assert(!ComponentaElectronica::esteTensiuneInGamaStandard(1.0));
        assert(!ComponentaElectronica::esteTensiuneInGamaStandard(400.0));
    }

    // =========================================================================
    // PARTEA 3: Testare Derivata 1 - PanouSolar
    // =========================================================================
    {
        const int contorInainte = ComponentaElectronica::getContorComponente();

        PanouSolar panou("Panou Monocristalin 200W", 24.0, 8.5, true, 0.20, 1.5, 30.0);
        assert(ComponentaElectronica::getContorComponente() == contorInainte + 1);

        assert(panou.getDenumire() == "Panou Monocristalin 200W");
        assert(panou.getTensiuneNominala() == 24.0);
        assert(panou.getCurentMaxim() == 8.5);
        assert(panou.getEsteFunctionala());
        assert(panou.getEficientaFotovoltaica() == 0.20);
        assert(panou.getSuprafataMp() == 1.5);
        assert(panou.getUnghiOrientareGrade() == 30.0);
        assert(panou.getTipComponenta() == "Sursa Fotovoltaica");

        // Putere maxima teoretica: 1000 * 1.5 * 0.20 = 300 W
        assert(panou.calculeazaPutereMaximaTeoretica() == 300.0);

        // Simulare functionare la 800 W/m^2
        const double putereProdusa = panou.simuleazaFunctionare(800.0, 24.0);
        assert(putereProdusa > 0.0);

        // Testare marcare defecta si reparare din clasa de baza
        panou.marcheazaDefecta();
        assert(!panou.getEsteFunctionala());
        panou.reparaSauCalibreaza();
        assert(panou.getEsteFunctionala());

        // Optimizare unghi
        panou.optimizeazaUnghiOrientare(45.0);
        assert(panou.getUnghiOrientareGrade() == 45.0);

        // Clonare (Virtual Copy Constructor)
        std::unique_ptr<ComponentaElectronica> clona = panou.clone();
        assert(clona != nullptr);
        assert(clona->getDenumire() == panou.getDenumire());

        // Afisare NVI
        std::ostringstream oss;
        oss << panou;
        assert(oss.str().find("Sursa Fotovoltaica") != std::string::npos);
        assert(oss.str().find("Eficienta celule") != std::string::npos);
    }

    // =========================================================================
    // PARTEA 4: Testare Derivata 2 - SenzorMonitorizare
    // =========================================================================
    {
        SenzorMonitorizare senzor("Senzor Umiditate Sol", 5.0, 0.05, true, "Umiditate Sol", 40.0, 2.0);
        assert(senzor.getDenumire() == "Senzor Umiditate Sol");
        assert(senzor.getMarimeMasurata() == "Umiditate Sol");
        assert(senzor.getPragAlerta() == 40.0);
        assert(senzor.getValoareCalibrareOffset() == 2.0);
        assert(senzor.getTipComponenta() == "Senzor Monitorizare");

        // Simulare functionare si verificare alerta
        const double consum = senzor.simuleazaFunctionare(35.0, 5.0);
        assert(consum > 0.0);
        assert(!senzor.esteStareCritica(35.0)); // 35 + 2 = 37 < 40
        assert(senzor.esteStareCritica(39.0));  // 39 + 2 = 41 >= 40

        // Autocalibrare
        senzor.autocalibrare(5.0);
        assert(senzor.getValoareCalibrareOffset() == -5.0);

        // Clonare
        std::unique_ptr<ComponentaElectronica> clonaSenzor = senzor.clone();
        assert(clonaSenzor != nullptr);
        assert(clonaSenzor->getDenumire() == senzor.getDenumire());

        // Afisare NVI
        std::ostringstream oss;
        oss << senzor;
        assert(oss.str().find("Senzor Monitorizare") != std::string::npos);
        assert(oss.str().find("Prag de alerta") != std::string::npos);
    }

    // =========================================================================
    // PARTEA 5: Testare Derivata 3 - ActuatorSera
    // =========================================================================
    {
        ActuatorSera actuator("Pompa Submersibila", 24.0, 2.5, true, "Irigare", 60.0, 10);
        assert(actuator.getDenumire() == "Pompa Submersibila");
        assert(actuator.getRolSera() == "Irigare");
        assert(actuator.getPutereNominalaW() == 60.0);
        assert(actuator.getTotalCicluriComutare() == 10);
        assert(actuator.getTipComponenta() == "Actuator Executie");

        // Simulare functionare timp de 30 minute -> consum 30 Wh
        const double energieWh = actuator.simuleazaFunctionare(30.0, 24.0);
        assert(energieWh == 30.0);
        assert(actuator.getTotalCicluriComutare() == 11);

        // Testare fortata
        actuator.executaCicluTestareFortata();
        assert(actuator.getTotalCicluriComutare() == 12);

        actuator.reseteazaContorCicluri();
        assert(actuator.getTotalCicluriComutare() == 0);

        // Clonare
        std::unique_ptr<ComponentaElectronica> clonaActuator = actuator.clone();
        assert(clonaActuator != nullptr);
        assert(clonaActuator->getDenumire() == actuator.getDenumire());

        // Afisare NVI
        std::ostringstream oss;
        oss << actuator;
        assert(oss.str().find("Actuator Executie") != std::string::npos);
        assert(oss.str().find("Rol functional: Irigare") != std::string::npos);
    }

    // =========================================================================
    // PARTEA 6: Testare Derivata 4 - AcumulatorLitiu
    // =========================================================================
    {
        AcumulatorLitiu baterie("Banc LiFePO4", 24.0, 50.0, true, 100.0, 80.0, 10);
        assert(baterie.getDenumire() == "Banc LiFePO4");
        assert(baterie.getCapacitateAmperiOra() == 100.0);
        assert(baterie.getNivelIncarcareProcent() == 80.0);
        assert(baterie.getCicluriIncarcare() == 10);
        assert(baterie.getTipComponenta() == "Acumulator Energie");

        // Energie utila la 80% SoC: 100 Ah * 24 V * 0.8 = 1920 Wh
        const double energieDisponibila = baterie.simuleazaFunctionare(500.0, 24.0);
        assert(energieDisponibila == 1920.0);
        assert(baterie.getCicluriIncarcare() == 11);

        // Reincarcare maxima: 100 Ah * 24 V = 2400 Wh
        baterie.reincarcaLaCapacitateMaxima();
        assert(baterie.getNivelIncarcareProcent() == 100.0);
        assert(baterie.calculeazaEnergieTotalaWh() == 2400.0);

        // Clonare
        std::unique_ptr<ComponentaElectronica> clonaBaterie = baterie.clone();
        assert(clonaBaterie != nullptr);
        assert(clonaBaterie->getDenumire() == baterie.getDenumire());

        // Afisare NVI
        std::ostringstream oss;
        oss << baterie;
        assert(oss.str().find("Acumulator Energie") != std::string::npos);
        assert(oss.str().find("Capacitate stocare") != std::string::npos);
    }

    // =========================================================================
    // PARTEA 7: Testare CircuitElectric (Pointer de baza, Copy-and-Swap, Dynamic Cast)
    // =========================================================================
    {
        CircuitElectric circuit("Circuit Sera A1", 24.0);
        assert(circuit.getDenumireCircuit() == "Circuit Sera A1");
        assert(circuit.getTensiuneAlimentare() == 24.0);
        assert(circuit.getComponentaPrincipala() == nullptr);

        PanouSolar panou("Panou Sursa", 24.0, 10.0, true, 0.20, 2.0, 30.0);
        SenzorMonitorizare senzor("Senzor Temperatura", 24.0, 0.05, true, "Temperatura", 35.0, 0.0);
        ActuatorSera pompa("Pompa Picurare", 24.0, 2.0, true, "Irigare", 48.0, 5);

        circuit.conecteazaComponentaPrincipala(panou.clone());
        circuit.adaugaComponentaSecundara(senzor.clone());
        circuit.adaugaComponentaSecundara(pompa.clone());

        assert(circuit.getComponentaPrincipala() != nullptr);
        assert(circuit.numarComponenteSecundare() == 2);

        // Simulare polimorfica prin pointerul de baza
        const IrigareProgramata programata;
        const double bilant = circuit.simuleazaSarcinaCircuit(
            IntervalSera(500.0, 40.0, 30.0, 15.0), programata).valoareNumerica();
        assert(bilant > 0.0);

        // Downcast cu dynamic_cast
        circuit.optimizeazaSauCalibreazaEchipamente();

        // Copy constructor deep-copy
        CircuitElectric copieCircuit(circuit);
        assert(copieCircuit.getDenumireCircuit() == circuit.getDenumireCircuit());
        assert(copieCircuit.getComponentaPrincipala() != nullptr);
        assert(copieCircuit.getComponentaPrincipala() != circuit.getComponentaPrincipala()); // adrese diferite!
        assert(copieCircuit.numarComponenteSecundare() == 2);

        // Copy-and-swap assignment
        CircuitElectric altCircuit("Circuit Nou", 12.0);
        altCircuit = copieCircuit;
        assert(altCircuit.getDenumireCircuit() == "Circuit Sera A1");
        assert(altCircuit.getComponentaPrincipala() != nullptr);
        // cppcheck-suppress knownConditionTrueFalse
        assert(altCircuit.getComponentaPrincipala() != copieCircuit.getComponentaPrincipala());

        // Afisare schema circuit NVI
        std::ostringstream oss;
        oss << circuit;
        assert(oss.str().find("SCHEMA CIRCUIT: Circuit Sera A1") != std::string::npos);
        assert(oss.str().find("Panou Sursa") != std::string::npos);
        assert(oss.str().find("Senzor Temperatura") != std::string::npos);
    }

    // =========================================================================
    // O copie sau o atribuire a senzorului pastreaza un profil independent.
    {
        const auto tip = SenzorMonitorizare::Rol::UmiditateSol;
        const SenzorMonitorizare original("Senzor sol", 24.0, 0.05, true, "Umiditate", 30.0, 0.0, tip);
        SenzorMonitorizare copie(original);
        copie.autocalibrare(5.0);
        assert(copie.necesitaIrigare(32.0));
        assert(!original.necesitaIrigare(32.0));
        SenzorMonitorizare atribuit("Senzor generic", 12.0, 0.1, false, "Temperatura", 50.0);
        atribuit = copie;
        atribuit.autocalibrare(10.0);
        assert(atribuit.masoaraUmiditateaSolului());
        assert(atribuit.getTensiuneNominala() == 24.0);
        assert(atribuit.necesitaIrigare(36.0));
        assert(!copie.necesitaIrigare(36.0));
        assert(original.getValoareCalibrareOffset() == 0.0);
    }

    // Cumularea intervalelor masurate si simulate.
    {
        BilantEnergetic masurat;
        std::istringstream intrare("60 12");
        intrare >> masurat;
        assert(!intrare.fail());
        const BilantEnergetic interval(EnergieWh(-8));
        const auto combinat = masurat + interval;
        assert(combinat.valoareNumerica() == 40);
        assert(masurat.valoareNumerica() == 48);
        std::istringstream invalid("40 -3");
        invalid >> masurat;
        assert(invalid.fail());
        assert(masurat.valoareNumerica() == 48);
    }

    // Bilant in Wh si cele doua politici de irigare
    {
        CircuitElectric circuit("Sera", 24.0);
        circuit.conecteazaComponentaPrincipala(
            std::make_unique<PanouSolar>("Panou", 24.0, 8.0, true, 0.20, 1.0, 0.0));
        circuit.adaugaComponentaSecundara(
            std::make_unique<ActuatorSera>("Pompa", 24.0, 2.0, true, "Irigare", 48.0));
        const IrigareProgramata programata;
        const auto bilant = circuit.simuleazaSarcinaCircuit(IntervalSera(600.0, 20.0, 30.0, 15.0), programata);
        assert(std::abs(bilant.valoareNumerica() - 48.0) < 1e-9);

        circuit.adaugaComponentaSecundara(
            std::make_unique<SenzorMonitorizare>("Senzor", 24.0, 0.05, true, "Umiditate sol",
                                                30.0, 0.0, SenzorMonitorizare::Rol::UmiditateSol));
        const IrigareDupaUmiditate automata;
        const auto solUscat = circuit.simuleazaSarcinaCircuit(IntervalSera(600.0, 20.0, 30.0, 15.0), automata);
        const auto solUmed = circuit.simuleazaSarcinaCircuit(IntervalSera(600.0, 30.0, 30.0, 15.0), automata);
        assert(std::abs(solUscat.valoareNumerica() - 47.82) < 1e-9);
        assert(std::abs(solUmed.valoareNumerica() - 59.82) < 1e-9);
    }

    // PARTEA 8: Testare Ierarhie Excepții
    // =========================================================================
    {
        // 1. TensiuneInvalidaException
        bool prins = false;
        try {
            PanouSolar p("Panou", 24.0, 5.0, true, 0.20, 1.0, 30.0);
            (void)p.simuleazaFunctionare(800.0, 100.0); // 100V pe panou de 24V -> TensiuneInvalidaException
        } catch (const TensiuneInvalidaException& ex) {
            prins = true;
            assert(std::string(ex.what()).find("Eroare Tensiune") != std::string::npos);
        }
        assert(prins && "A prins corect TensiuneInvalidaException");

        // 2. ComponentaDefectaException
        prins = false;
        try {
            ActuatorSera a("Pompa", 24.0, 2.0, false, "Irigare", 50.0); // defecta!
            (void)a.simuleazaFunctionare(10.0, 24.0);
        } catch (const ComponentaDefectaException& ex) {
            prins = true;
            assert(std::string(ex.what()).find("Eroare Componenta Hardware") != std::string::npos);
        }
        assert(prins && "A prins corect ComponentaDefectaException");

        // 3. ConfiguratieInvalidaException
        prins = false;
        try {
            PanouSolar p("Panou", 24.0, 5.0, true, 1.5, 1.0, 30.0); // eficienta 150% -> invalid
            (void)p;
        } catch (const ConfiguratieInvalidaException& ex) {
            prins = true;
            assert(std::string(ex.what()).find("Eroare Configurare Parametri") != std::string::npos);
        }
        assert(prins && "A prins corect ConfiguratieInvalidaException");
    }

    // =========================================================================
    // PARTEA 9: Testare IntrebareQuiz
    // =========================================================================
    {
        IntrebareQuiz q("Ce unitate de masura are rezistenta electrica?",
                        {"Amper", "Ohm", "Volt"}, 1, 25, "Formula U = R * I");
        assert(q.getEnunt() == "Ce unitate de masura are rezistenta electrica?");
        assert(q.getVariante().size() == 3);
        assert(q.getIndexRaspunsCorect() == 1);
        assert(q.getPunctaj() == 25);
        assert(q.getIndiciu() == "Formula U = R * I");
        assert(q.verificaRaspuns(1));
        assert(!q.verificaRaspuns(0));
        assert(q.evalueazaRaspuns(1) == 25);
        assert(q.evalueazaRaspuns(0) == 0);
    }

    // =========================================================================
    // PARTEA 10: Testare NivelTreasureHunt
    // =========================================================================
    {
        ModulTeoretic modul("Sigurante Automate", 2, 40, false);
        PanouSolar recompensa("Panou Recompensa", 24.0, 5.0, true, 0.20, 1.0, 30.0);
        NivelTreasureHunt nivel(2, "Atelierul de Protectii Electrice", modul, recompensa, 90);

        assert(nivel.getIdNivel() == 2);
        assert(nivel.getTitluNivel() == "Atelierul de Protectii Electrice");
        assert(nivel.getModulTeoretic().getDenumire() == "Sigurante Automate");
        assert(nivel.getComponentaRecompensa() != nullptr);
        assert(nivel.getComponentaRecompensa()->getDenumire() == "Panou Recompensa");
        assert(nivel.getScorMinimPromovare() == 90);

        // Adaugare intrebari
        nivel.adaugaIntrebare(IntrebareQuiz("Intrebare 1", {"A", "B"}, 0, 40, "Indiciu"));
        nivel.adaugaIntrebare(IntrebareQuiz("Intrebare 2", {"A", "B"}, 1, 50, "Indiciu"));
        assert(nivel.getIntrebari().size() == 2);

        assert(nivel.rezolvaQuiz({0, 1}) == 90);
        assert(nivel.rezolvaQuiz({0, 0}) == 40);

        // Rutare adaptiva
        assert(nivel.determinaUrmatorulNivelDificultate(160) == 3);
        assert(nivel.determinaUrmatorulNivelDificultate(90) == 2);
        assert(nivel.determinaUrmatorulNivelDificultate(40) == 1);

        // Finalizare nivel
        const bool promovatFaraPuncte = nivel.finalizeazaNivel(0, 1, 2);
        assert(!promovatFaraPuncte);
        assert(!nivel.getEsteCompletat());
        const bool promovat = nivel.finalizeazaNivel(90, 45, 0);
        assert(promovat);
        assert(nivel.getEsteCompletat());

        // Copy-and-swap pe NivelTreasureHunt
        NivelTreasureHunt copieNivel = nivel;
        assert(copieNivel.getComponentaRecompensa() != nullptr);
        // cppcheck-suppress knownConditionTrueFalse
        assert(copieNivel.getComponentaRecompensa() != nivel.getComponentaRecompensa());
        assert(copieNivel.getComponentaRecompensa()->getDenumire() == "Panou Recompensa");
    }

    return 0;
}

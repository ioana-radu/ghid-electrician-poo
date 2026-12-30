# Demonstrația serei

Alege opțiunea 2 din meniu sau pornește aplicația cu `--demo`.

## Ce comparăm?

În [demonstrație](../app/MisiuneSera.cpp), același circuit primește aceleași intervale de lumină și umiditate. Se schimbă doar politica de irigare. Printr-o referință la `PoliticaIrigare`, circuitul apelează implementarea virtuală a metodei `decideDurata` corespunzătoare politicii alese. Acesta este rolul șablonului Strategy.

În datele demonstrative, producția este 145,752 Wh pentru ambele politici. Consumul automat este 15,36 Wh, iar cel programat este 30,36 Wh. Diferența de 15 Wh apare în primul interval. Rezultatul depinde de datele de intrare și nu dovedește că irigarea automată consumă întotdeauna mai puțin.

## Ce se întâmplă cu piesele?

1. **Upcast.** Circuitul poate deține un panou sau o pompă prin `std::unique_ptr<ComponentaElectronica>`. Obiectul își păstrează tipul concret.
2. **Downcast.** În [simularea circuitului](../src/CircuitElectric.cpp), `dynamic_cast` caută un senzor între piesele secundare. Dacă rezultatul este nul, piesa este ignorată. Pentru un senzor se verifică și rolul său.
3. **Prototype.** Metoda virtuală `clone()` creează o copie a tipului concret. O simulare poate modifica, de exemplu, contorul de cicluri al copiei pompei. A doua politică pornește astfel de la aceeași stare a echipamentului instalat.
4. **Excepții.** O tensiune incompatibilă poate declanșa `TensiuneInvalidaException` în panou. Excepția se propagă până la blocul `catch (const EroareSera&)` din demonstrație. Referința la bază permite tratarea mai multor tipuri de erori fără copiere.

## Cum se calculează bilanțul?

[PutereW și EnergieWh](../include/SimulareSera.h) sunt instanțieri distincte ale clasei șablon `MarimeElectrica`. Puterea se măsoară în W. Energia în Wh se obține înmulțind puterea în W cu durata în ore. O pompă de 60 W activă 15 minute consumă 15 Wh.

`operator+=` actualizează totalul, iar `operator+` produce un bilanț nou. Ambele adună separat producția și consumul. Soldul este diferența lor. `operator>>` citește două numere nenegative, în ordinea producție, consum. La o citire invalidă, fluxul semnalează eșecul și obiectul rămâne intact. `operator<<` afișează un raport pentru cititor. [Testele](../tests/exemplu_test.cpp) verifică aceste proprietăți.

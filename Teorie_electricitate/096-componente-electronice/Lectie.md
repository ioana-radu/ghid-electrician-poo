# *096. Componente electronice*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Componente electronice

## *Definiție*

Componentele electronice sunt elementele din care se construiesc circuitele. Printre ele se numără rezistoarele, condensatoarele, bobinele, diodele, tranzistoarele și circuitele integrate.

## *Principiu și teorie*

Rezistorul disipă energie sub formă de căldură. Condensatorul stochează energie într-un câmp electric, iar bobina într-un câmp magnetic. Dioda conduce mai ușor într-un sens, iar tranzistorul permite controlul curentului printr-un semnal de comandă.

## *La ce ajută*

Funcția și valorile nominale ale fiecărei componente te ajută să alegi piesele potrivite pentru un circuit de semnal sau de comandă.

## *Aplicații în viața reală*

Un filtru RC atenuează semnalele de frecvență înaltă, un LED indică starea unui aparat, iar un tranzistor poate comanda un releu.

## *Exemplu de utilizare*

Simulează un filtru trece-jos cu un rezistor de 10 kΩ și un condensator de 100 nF. Ieșirea Vout se măsoară la bornele condensatorului, față de 0 V.

~~~text
Vin ── 10 kΩ ──●── Vout
               │
             100 nF
               │
              0 V
~~~

1. Aplică un semnal sinusoidal și compară raportul amplitudinilor Vout/Vin la 16 Hz, 159 Hz și 1,59 kHz. Valorile sunt aproximativ 0,995, 0,707 și 0,100.

2. Aplică o treaptă de la 0 V la 5 V, cu condensatorul inițial descărcat. După 1 ms, Vout ajunge la aproximativ 3,16 V. În montajul fizic, poți observa tranziția cu un osciloscop.

## *Probleme rezolvate*

1. Ce constantă de timp are filtrul cu R = 10 kΩ și C = 100 nF?
   τ = 10 000 Ω × 0,0000001 F = 0,001 s = 1 ms.
   După o constantă de timp, tensiunea condensatorului atinge aproximativ 63% din valoarea finală la o treaptă pornită de la 0 V.

2. Care este frecvența de tăiere a filtrului dacă instrumentul de măsură are impedanță de intrare mare?
   f_c = 1/(2π × 0,001 s) ≈ 159 Hz.
   La această frecvență, amplitudinea la ieșire este de aproximativ 70,7% din cea de la intrare.

[Înapoi la cuprins](../CUPRINS.md)
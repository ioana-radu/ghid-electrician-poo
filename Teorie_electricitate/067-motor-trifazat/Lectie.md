# *067. Motor trifazat*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Motoare electrice

## *Definiție*

Un motor trifazat este un motor electric alimentat cu trei tensiuni alternative defazate cu 120° între ele.

## *Principiu și teorie*

Curenții trifazați echilibrați creează în stator un câmp magnetic rotitor. În regim sinusoidal echilibrat, puterea activă absorbită este P = √3 × U_linie × I_linie × cos φ, unde U_linie este tensiunea eficace între faze, iar I_linie este curentul eficace printr-un conductor de fază.

## *La ce ajută*

Relația de putere permite estimarea consumului motorului, iar ordinea fazelor determină sensul de rotație al câmpului magnetic.

## *Aplicații în viața reală*

Motoarele trifazate antrenează compresoare, pompe industriale și benzi transportoare.

## *Exemplu de utilizare*

În simulator, observă sensul câmpului magnetic rotitor, apoi inversează între ele două faze ale alimentării. Câmpul se rotește în sens opus.

## *Probleme rezolvate*

1. Ce putere activă absoarbe un motor trifazat în regim echilibrat dacă tensiunea între faze este de 400 V, curentul de linie este de 5 A, iar cos φ = 0,8?
   P_intrare = √3 × 400 V × 5 A × 0,8 ≈ 2,77 kW.
   Factorul de putere permite calcularea puterii active din puterea aparentă.

2. Ce putere mecanică dezvoltă motorul la arbore dacă, în același regim, randamentul este de 85%?
   P_arbore = 0,85 × P_intrare ≈ 2,36 kW.
   La arbore ajung 85% din puterea activă absorbită.

[Înapoi la cuprins](../CUPRINS.md)
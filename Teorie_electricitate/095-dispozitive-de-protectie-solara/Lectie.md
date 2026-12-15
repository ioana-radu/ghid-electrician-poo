# *095. Dispozitive de protecție solară*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Energie solară

## *Definiție*

Dispozitivele de protecție și de separare de pe partea de curent continuu a unei instalații fotovoltaice se aleg în funcție de tensiunea și curenții care pot apărea în circuit.

## *Principiu și teorie*

În curent continuu, arcul electric se poate menține mai mult la întreruperea circuitului. Într-un ansamblu cu șiruri în paralel, șirurile sănătoase pot alimenta un defect din alt șir, producând un curent invers.

## *La ce ajută*

Fuzibilele gPV protejează împotriva supracurenților, separatoarele DC permit izolarea unor porțiuni ale instalației, iar SPD-urile fotovoltaice limitează supratensiunile tranzitorii.

## *Aplicații în viața reală*

Aceste dispozitive se folosesc în tablourile de șiruri și pe partea de curent continuu a invertorului.

## *Exemplu de utilizare*

Pe schema instalației, deschide separatorul DC și marchează porțiunile care rămân conectate la module. Cât timp sunt iluminate, modulele pot menține tensiune pe aceste porțiuni.

## *Probleme rezolvate*

1. Cu cât depășește tensiunea maximă în gol a unui șir, de 480 V, limita unui aparat declarat pentru 400 V DC?
   ΔU = 480 V − 400 V = 80 V.
   Aparatul este subdimensionat pentru tensiunea maximă a șirului.

2. Ce curent invers poate ajunge într-un șir defect dacă fiecare dintre celelalte două șiruri furnizează 9 A către defect?
   I_invers ≈ 9 A + 9 A = 18 A.
   În modelul dat, contribuțiile celor două șiruri conectate în paralel se adună.

[Înapoi la cuprins](../CUPRINS.md)
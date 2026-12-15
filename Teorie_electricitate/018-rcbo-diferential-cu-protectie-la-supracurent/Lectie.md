# *018. RCBO (diferențial cu protecție la supracurent)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Dispozitive de protecție

## *Definiție*

Un RCBO combină protecția diferențială cu protecția la suprasarcină și scurtcircuit.

## *Principiu și teorie*

Funcția diferențială detectează dezechilibrul dintre curenții prin conductoarele active. Funcția de protecție la supracurent poate declanșa și când curentul rezidual este zero, în funcție de intensitatea și durata supracurentului.

## *La ce ajută*

Un RCBO oferă protecție individuală fiecărui circuit și poate limita întreruperea alimentării la circuitul afectat.

## *Aplicații în viața reală*

Un RCBO poate proteja circuitul dedicat unui frigider sau un circuit de prize cu protecție proprie.

## *Exemplu de utilizare*

Pe o schemă monofazată, alocă un RCBO fiecărui circuit. Urmărește faza și neutrul fiecărui circuit prin același dispozitiv.

## *Probleme rezolvate*

1. Ce curent rezidual detectează un RCBO dacă pe fază pleacă 5 A, iar pe neutru se întorc 4,95 A?
   IΔ = 5 A − 4,95 A = 0,05 A = 50 mA.
   Cei 50 mA depășesc valoarea IΔn de 30 mA, iar funcția diferențială declanșează dacă forma de undă este compatibilă și curentul persistă suficient.

2. Ce funcție poate declanșa dacă printr-un RCBO de 16 A trec 24 A, iar curentul rezidual este zero?
   I / In = 24 A / 16 A = 1,5.
   Protecția la suprasarcină poate declanșa, iar intervalul de timp se citește din curba timp–curent la 1,5 × In.

[Înapoi la cuprins](../CUPRINS.md)
# *072. Metode de pornire a motoarelor*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Motoare electrice

## *Definiție*

Metodele de pornire stabilesc cum este alimentat motorul în timpul accelerării și influențează curentul absorbit și cuplul dezvoltat.

## *Principiu și teorie*

Pornirea directă aplică întreaga tensiune a rețelei. La pornirea stea–triunghi, motorul pornește în stea și trece apoi în triunghi. Soft-starterul crește treptat tensiunea, iar convertizorul de frecvență controlează atât frecvența, cât și tensiunea.

## *La ce ajută*

Metoda de pornire se alege în funcție de curentul pe care îl poate furniza rețeaua și de cuplul necesar pentru accelerarea sarcinii.

## *Aplicații în viața reală*

Un soft-starter poate porni progresiv o pompă, iar un convertizor de frecvență poate controla accelerarea și viteza unei benzi transportoare.

## *Exemplu de utilizare*

Simulează pornirea aceluiași motor cu aceeași sarcină, mai întâi direct, apoi cu o rampă de tensiune. Compară curentul maxim de linie și timpul de accelerare.

## *Probleme rezolvate*

1. Ce curent de linie absoarbe la pornirea directă un motor cu In = 10 A, dacă intensitatea la pornire este 6 × In?
   I_pornire = 6 × 10 A = 60 A.
   În acest exemplu, curentul de pornire este de șase ori mai mare decât curentul nominal.

2. Ce curent de linie absoarbe la pornirea în stea același motor, dacă este proiectat să funcționeze în triunghi la tensiunea rețelei și la pornirea directă în triunghi absoarbe 60 A?
   I_stea ≈ 60 A / 3 = 20 A.
   În modelul simplificat, tensiunea pe fiecare înfășurare scade la 1/√3 din valoarea în triunghi, iar curentul de linie și cuplul de pornire scad la aproximativ o treime.

[Înapoi la cuprins](../CUPRINS.md)
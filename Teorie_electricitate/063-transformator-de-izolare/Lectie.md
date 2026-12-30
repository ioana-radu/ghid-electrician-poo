# *063. Transformator de izolare*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Transformatoare

## *Definiție*

Un transformator de izolare are înfășurări separate electric, care asigură separarea galvanică între primar și secundar.

## *Principiu și teorie*

Energia se transferă prin cuplaj magnetic, iar raportul de spire poate fi 1:1. Capacitățile parazite permit un cuplaj electric slab între înfășurări. Atingerea simultană a ambelor borne ale secundarului poate fi periculoasă.

## *La ce ajută*

Separarea galvanică permite circuitelor să aibă referințe electrice independente și poate întrerupe buclele de masă.

## *Aplicații în viața reală*

Transformatoarele de izolare se folosesc pentru cuplarea semnalelor audio și în alimentări proiectate pentru separare galvanică.

## *Exemplu de utilizare*

Compară în simulator un transformator de izolare 1:1 cu un autotransformator 1:1. Urmărește pe fiecare schemă dacă intrarea și ieșirea au o bornă comună.

## *Probleme rezolvate*

1. Ce tensiune eficace apare în secundarul unui transformator ideal 1:1 dacă primarul este alimentat la 6 V eficace?
   U₂ = 6 V × 1/1 = 6 V.
   Cele două înfășurări au același număr de spire, deci tensiunile lor sunt egale în modelul ideal.

2. Ce curent eficace trece printr-un rezistor de 60 Ω conectat la secundarul de 6 V eficace?
   I₂ = 6 V / 60 Ω = 0,1 A.
   Rezistorul închide circuitul secundar, iar curentul circulă prin această buclă.

[Înapoi la cuprins](../CUPRINS.md)
# *058. Transformator*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Transformatoare

## *Definiție*

Un transformator transferă energie electrică între înfășurări prin inducție electromagnetică. Curentul alternativ din primar creează un flux magnetic variabil care induce o tensiune în secundar.

## *Principiu și teorie*

Pentru un transformator ideal, raportul tensiunilor eficace este V₂/V₁ = N₂/N₁, unde N₁ și N₂ sunt numerele de spire din primar și secundar. Sub sarcină, raportul curenților eficace este invers, I₂/I₁ = N₁/N₂. Frecvența rămâne aceeași.

## *La ce ajută*

Transformatorul permite creșterea sau reducerea tensiunii alternative. Înfășurările separate electric pot asigura și izolarea galvanică între circuite.

## *Aplicații în viața reală*

Transformatoarele reduc tensiunea în rețelele de distribuție și adaptează tensiunea de alimentare în unele surse electronice.

## *Exemplu de utilizare*

În simulator, alimentează primarul unui transformator ideal cu 6 V eficace. Alege raportul de spire N₁:N₂ = 2:1, conectează un rezistor de 30 Ω la secundar și măsoară tensiunea și curentul din secundar.

## *Probleme rezolvate*

1. Ce tensiune eficace apare în secundar dacă primarul este alimentat la 6 V eficace, iar raportul de spire N₁:N₂ este de 2:1?
   V₂ = 6 V × 1/2 = 3 V.
   Secundarul are jumătate din numărul de spire al primarului, deci tensiunea lui este la jumătate.

2. Ce curenți eficace trec prin înfășurări dacă la secundarul de 3 V se conectează un rezistor de 30 Ω?
   I₂ = 3 V / 30 Ω = 0,10 A, iar I₁ = 0,10 A × 1/2 = 0,05 A.
   În modelul ideal, curentul din secundar este de două ori mai mare decât cel din primar.

[Înapoi la cuprins](../CUPRINS.md)
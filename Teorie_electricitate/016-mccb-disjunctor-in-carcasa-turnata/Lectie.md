# *016. MCCB (disjunctor în carcasă turnată)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Dispozitive de protecție

## *Definiție*

Un MCCB este un disjunctor în carcasă turnată care protejează circuitele de putere împotriva suprasarcinilor și scurtcircuitelor. Unitatea de declanșare este adesea reglabilă.

## *Principiu și teorie*

În funcție de model, unitatea de declanșare permite reglarea pragurilor și a temporizărilor. Icu este capacitatea ultimă de rupere la scurtcircuit, declarată pentru o anumită tensiune de utilizare.

## *La ce ajută*

Reglajele permit coordonarea protecției din amonte cu cele din aval, astfel încât, la un defect, să poată fi întrerupt doar circuitul afectat.

## *Aplicații în viața reală*

Un MCCB poate proteja alimentarea principală a unui tablou industrial sau circuitul de alimentare al unui motor de putere mare.

## *Exemplu de utilizare*

Pe o schemă unifilară, identifică disjunctorul din amonte și protecția din aval. Compară curbele lor timp–curent pentru a vedea în ce intervale protecția din aval declanșează prima.

## *Probleme rezolvate*

1. Care este reglajul de suprasarcină Ir pentru un disjunctor cu In = 250 A și Ir setat la 0,8 × In?
   Ir = 0,8 × 250 A = 200 A.
   Reglajul Ir este de 80% din curentul nominal In.

2. Este suficient, folosit singur, un MCCB cu Icu = 18 kA dacă la tensiunea de utilizare curentul de scurtcircuit poate ajunge la 22 kA?
   18 kA < 22 kA.
   Capacitatea de rupere este insuficientă, deoarece curentul de scurtcircuit posibil depășește valoarea Icu.

[Înapoi la cuprins](../CUPRINS.md)
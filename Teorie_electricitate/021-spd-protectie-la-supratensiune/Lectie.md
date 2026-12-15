# *021. SPD (protecție la supratensiune)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Dispozitive de protecție

## *Definiție*

Un SPD limitează supratensiunile tranzitorii prin devierea curentului de impuls pe o cale de impedanță redusă.

## *Principiu și teorie*

Într-un SPD cu varistor, rezistența varistorului scade rapid când tensiunea crește suficient. Uc este tensiunea maximă de funcționare continuă, iar Up este nivelul de protecție în tensiune al dispozitivului, stabilit în condiții de încercare.

## *La ce ajută*

Un SPD reduce solicitarea izolației și a echipamentelor la impulsuri produse de trăsnete sau de comutații.

## *Aplicații în viața reală*

Un SPD poate fi montat la intrarea unui tablou electric sau în apropierea unui echipament electronic sensibil.

## *Exemplu de utilizare*

Simulează o alimentare de 5 V cu o diodă TVS în paralel cu sarcina. Aplică un impuls printr-o impedanță serie și compară tensiunea la bornele sarcinii cu și fără dioda TVS.

## *Probleme rezolvate*

1. Ce tensiune de vârf poate apărea la bornele echipamentului dacă Up = 1,5 kV, iar conductoarele de legătură ale SPD-ului adaugă 0,4 kV?
   U ≈ 1,5 kV + 0,4 kV = 1,9 kV.
   În acest model, căderea de tensiune pe conductoare în timpul impulsului se adaugă la Up.

2. Ce marjă rezultă dacă echipamentul suportă un impuls de 2,5 kV, iar tensiunea estimată la borne este de 1,9 kV?
   Marja = 2,5 kV − 1,9 kV = 0,6 kV.
   În acest exemplu, tensiunea estimată este cu 0,6 kV sub nivelul suportat de echipament.

[Înapoi la cuprins](../CUPRINS.md)
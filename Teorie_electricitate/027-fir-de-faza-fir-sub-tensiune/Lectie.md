# *027. Fir de fază (fir sub tensiune)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Fire și cabluri

## *Definiție*

Într-o alimentare monofazată de curent alternativ, conductorul de fază, notat L, se află în mod normal la o tensiune față de conductorul neutru și față de pământ.

## *Principiu și teorie*

Conductorii de fază (L) și neutru (N) formează, împreună cu sarcina, calea curentului. Un întrerupător montat pe fază deconectează sarcina de la L atunci când se deschide.

## *La ce ajută*

Identificarea fazei pe o schemă te ajută să vezi ce conductor întrerupe comutatorul și ce puncte rămân conectate la fază după oprirea sarcinii.

## *Aplicații în viața reală*

Într-un circuit de iluminat, întrerupătorul unipolar comandă lampa prin întreruperea fazei. Într-un tablou, faza alimentează circuitele prin dispozitivele de protecție.

## *Exemplu de utilizare*

Într-o simulare cu o sursă de 5 V și un rezistor, folosește +5 V pentru a reprezenta faza și 0 V pentru neutru. Compară tensiunile la bornele rezistorului față de 0 V când întrerupătorul este deschis, mai întâi cu el pe traseul de +5 V, apoi pe retur.

## *Probleme rezolvate*

1. Ce tensiune are borna rezistorului de după întrerupător, față de 0 V, dacă întrerupătorul de pe traseul de +5 V este deschis?
   U = 0 V în modelul ideal.
   Prin rezistor nu trece curent, deci ambele borne ale lui sunt la potențialul returului.

2. Ce tensiune are borna rezistorului conectată la sursă, față de 0 V, dacă întrerupătorul de pe retur este deschis?
   U = 5 V.
   Curentul este zero, însă borna rămâne conectată la +5 V.

[Înapoi la cuprins](../CUPRINS.md)
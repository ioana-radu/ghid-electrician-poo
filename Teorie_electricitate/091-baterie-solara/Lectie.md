# *091. Baterie solară*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Energie solară

## *Definiție*

Într-un sistem fotovoltaic, bateria este un acumulator care stochează energia produsă de panouri pentru a o furniza mai târziu consumatorilor.

## *Principiu și teorie*

Energia nominală se estimează în Wh înmulțind tensiunea nominală în V cu capacitatea în Ah. Energia disponibilă la borne depinde de adâncimea de descărcare admisă, de temperatură, de curentul de descărcare și de limitele sistemului de gestionare a bateriei (BMS), dacă este prezent.

## *La ce ajută*

Energia disponibilă permite estimarea autonomiei, iar chimia bateriei determină profilul de încărcare pe care trebuie să îl asigure controlerul.

## *Aplicații în viața reală*

O baterie poate alimenta o cabană autonomă sau poate stoca surplusul de energie produs ziua pentru consumul de seară.

## *Exemplu de utilizare*

Estimează energia utilizabilă din datele bateriei și compar-o cu necesarul sarcinii. Dacă folosești un convertor, ia în calcul și randamentul acestuia.

## *Probleme rezolvate*

1. Ce energie nominală are o baterie de 12 V și 20 Ah și cât poți folosi dacă limitezi descărcarea la 50%?
   E_nominală ≈ 12 V × 20 Ah = 240 Wh, iar E_utilizabilă ≈ 240 Wh × 0,50 = 120 Wh.
   La o adâncime de descărcare de 50%, se estimează că poți folosi jumătate din energia nominală.

2. Cât timp poate funcționa o sarcină de 20 W dacă bateria oferă 120 Wh la borne, iar convertorul are un randament de 90%?
   t ≈ (120 Wh × 0,90) / 20 W = 5,4 h.
   După pierderile din convertor, sarcina primește aproximativ 108 Wh.

[Înapoi la cuprins](../CUPRINS.md)
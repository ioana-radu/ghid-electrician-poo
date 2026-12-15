# *090. Controler de încărcare*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Energie solară

## *Definiție*

Un controler de încărcare reglează tensiunea și curentul cu care un panou fotovoltaic încarcă o baterie.

## *Principiu și teorie*

Un controler PWM reglează încărcarea prin conectarea periodică a panoului la baterie. Un controler MPPT folosește un convertor DC–DC pentru a menține panoul aproape de punctul de putere maximă. Profilul de încărcare se adaptează chimiei bateriei.

## *La ce ajută*

Controlerul limitează tensiunea și curentul de încărcare pentru a proteja bateria. La alegerea lui contează și limitele de tensiune și curent ale intrării fotovoltaice.

## *Aplicații în viața reală*

Controlerele de încărcare se folosesc în sisteme solare autonome pentru senzori și iluminat.

## *Exemplu de utilizare*

Simulează încărcarea unei baterii compatibile de la un panou fotovoltaic. Urmărește curentul de încărcare când modifici iluminarea panoului, păstrând aceeași tensiune a bateriei.

## *Probleme rezolvate*

1. Ce curent de încărcare rezultă dacă panoul furnizează 90 W, controlerul MPPT are un randament de 95%, iar bateria este la 12,5 V?
   I ≈ (90 W × 0,95) / 12,5 V = 6,84 A.
   Valoarea rezultă din puterea disponibilă la ieșire, dacă limita de curent a controlerului permite acest regim.

2. Ce putere maximă poate livra un controler limitat la 5 A dacă tensiunea bateriei este de 12,5 V?
   P_max = 12,5 V × 5 A = 62,5 W.
   La această tensiune, limita de curent stabilește puterea maximă de încărcare.

[Înapoi la cuprins](../CUPRINS.md)
# *089. Invertor solar*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Energie solară

## *Definiție*

Un invertor solar transformă energia electrică produsă în curent continuu de panourile fotovoltaice în energie electrică în curent alternativ.

## *Principiu și teorie*

Invertorul folosește comutatoare electronice și filtre pentru a obține o ieșire în curent alternativ. Un invertor conectat la rețea se sincronizează cu aceasta și oprește injecția dacă detectează pierderea rețelei.

## *La ce ajută*

Fișa invertorului permite verificarea compatibilității dintre tensiunea și curentul șirului fotovoltaic, domeniul de urmărire a puterii maxime (MPPT) și puterea nominală la ieșire.

## *Aplicații în viața reală*

Un invertor de șir preia energia de la mai multe module conectate în serie, iar un microinvertor poate deservi un singur modul.

## *Exemplu de utilizare*

Simulează un panou fotovoltaic, un invertor și o sarcină. Compară puterea de la intrarea în curent continuu cu puterea activă livrată la ieșire.

## *Probleme rezolvate*

1. Ce putere livrează un invertor care primește 2 kW și are un randament de 96%? Cât pierde?
   P_ieșire = 2 kW × 0,96 = 1,92 kW, iar P_pierderi = 2 kW − 1,92 kW = 80 W.
   Pierderile reprezintă 4% din puterea de intrare.

2. Cu cât depășește un șir limita invertorului dacă tensiunea în gol calculată la rece este de 520 V, iar tensiunea maximă admisă la intrare este de 500 V?
   ΔU = 520 V − 500 V = 20 V.
   Șirul depășește limita de intrare în condițiile de temperatură analizate.

[Înapoi la cuprins](../CUPRINS.md)
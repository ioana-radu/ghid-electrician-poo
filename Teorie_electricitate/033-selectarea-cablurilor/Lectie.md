# *033. Selectarea cablurilor*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Fire și cabluri

## *Definiție*

Selectarea unui cablu presupune alegerea materialului și a secțiunii conductoarelor, precum și a izolației și a mantalei, în funcție de condițiile circuitului.

## *Principiu și teorie*

La alegerea cablului se verifică valoarea curentului admisibil în condițiile de montaj, căderea de tensiune și comportarea la scurtcircuit. Tensiunea nominală, protecția față de mediu și compatibilitatea cu bornele contează și ele.

## *La ce ajută*

Un cablu ales corect limitează pierderile și încălzirea și menține tensiunea la bornele sarcinii în intervalul admis.

## *Aplicații în viața reală*

La alimentarea în curent continuu pe distanțe mari contează căderea de tensiune. La un circuit exterior, cablul trebuie să fie potrivit și pentru expunerea la umezeală.

## *Exemplu de utilizare*

Pentru o sarcină de 12 V, calculează căderea totală de tensiune pe conductoarele de dus și de întors și pe contacte. Compară rezultatul cu limita admisă de sarcină.

## *Probleme rezolvate*

1. Ce secțiune minimă trebuie să aibă fiecare conductor de cupru dacă sarcina absoarbe 2 A, traseul are 5 m pe sens, iar căderea admisă pe conductoare este de 0,4 V?
   A_min = 0,0175 Ω·mm²/m × (2 × 5 m) × 2 A / 0,4 V = 0,875 mm².
   Calculul folosește lungimea totală de 10 m și stabilește secțiunea minimă pentru criteriul căderii de tensiune.

2. Câtă marjă rămâne pentru contacte din limita totală de 0,4 V dacă fiecare conductor are o secțiune de 1 mm²?
   ΔU_cablu = 2 A × 0,0175 Ω·mm²/m × 10 m / 1 mm² ≈ 0,35 V.
   Marja = 0,4 V − 0,35 V = 0,05 V.
   Căderea de tensiune pe toate contactele din buclă trebuie să se încadreze în cei 0,05 V rămași.

[Înapoi la cuprins](../CUPRINS.md)
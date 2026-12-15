# *005. Forța electromotoare (FEM)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Bazele electricității

## *Definiție*

Într-o sursă electrică, forța electromotoare (FEM) reprezintă energia pe care sursa o furnizează pe unitatea de sarcină transportată. Se notează cu ε și se măsoară în volți (V).

## *Principiu și teorie*

O baterie se poate modela ca o sursă ideală cu FEM ε, conectată în serie cu o rezistență internă r. În gol, tensiunea la borne este egală cu ε. Când bateria alimentează o sarcină, tensiunea la borne scade cu I × r, astfel că U = ε − I × r.

## *La ce ajută*

Cunoscând FEM și rezistența internă a sursei, poți estima tensiunea la borne sub sarcină și verifica dacă aceasta este suficientă pentru alimentarea circuitului.

## *Aplicații în viața reală*

La pornirea unui motor, curentul poate fi mare, iar o baterie cu rezistență internă ridicată poate avea o scădere semnificativă a tensiunii la borne. În generatoarele electrice, FEM se produce prin inducție electromagnetică.

## *Exemplu de utilizare*

Măsoară tensiunea în gol a unei baterii AA. Apoi conectează un rezistor de 100 Ω între bornele bateriei și repetă măsurarea cu rezistorul conectat. Diferența dintre cele două valori arată cât scade tensiunea la borne sub această sarcină.

## *Probleme rezolvate*

1. Ce curent trece printr-un rezistor de 14 Ω conectat la o baterie cu FEM de 1,5 V și rezistență internă de 1 Ω? Ce tensiune are bateria la borne?
   I = 1,5 V / (14 Ω + 1 Ω) = 0,1 A.
   U = 1,5 V − 0,1 A × 1 Ω = 1,4 V.
   Rezistența internă și rezistorul sunt în serie, astfel că același curent trece prin ambele.

2. Ce rezistență internă are o baterie dacă tensiunea sa este de 1,6 V în gol și scade la 1,4 V când furnizează un curent de 0,2 A?
   r = (1,6 V − 1,4 V) / 0,2 A ≈ 1 Ω.
   Rezistența internă se estimează împărțind scăderea tensiunii la curentul furnizat.

[Înapoi la cuprins](../CUPRINS.md)
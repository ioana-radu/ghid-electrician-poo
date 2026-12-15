# *044. Conexiuni baterie*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Circuite în serie și în paralel

## *Definiție*

Celulele unei baterii se conectează în serie, în paralel sau în combinații ale celor două pentru a obține tensiunea, capacitatea și curentul necesare.

## *Principiu și teorie*

În serie, tensiunile se adună, iar capacitatea disponibilă în Ah este limitată de celula care se descarcă prima. În paralel, tensiunea nominală rămâne cea a unei celule, iar capacitățile se adună în modelul ideal. Diferențele de tensiune dintre celule pot produce curenți de egalizare.

## *La ce ajută*

Configurația celulelor se alege în funcție de tensiunea cerută de aparat și de autonomia dorită.

## *Aplicații în viața reală*

O telecomandă poate folosi două celule AA în serie. Un pachet de acumulatori poate combina grupuri în serie și în paralel, supravegheate de un sistem de gestionare a bateriei (BMS).

## *Exemplu de utilizare*

Așază două celule AA identice într-un suport cu legare în serie, respectând polaritatea indicată. Măsoară tensiunea în gol la bornele suportului și studiază conexiunea în paralel prin simulare.

## *Probleme rezolvate*

1. Ce tensiune, capacitate și energie nominală estimată au două celule identice de 1,5 V și 2 Ah conectate în serie?
   U = 1,5 V + 1,5 V = 3 V, iar capacitatea este de 2 Ah.
   E ≈ 3 V × 2 Ah = 6 Wh.
   Tensiunile se adună, iar prin ambele celule trece același curent.

2. Ce valori se obțin dacă aceleași celule sunt conectate în paralel, în modelul ideal?
   U = 1,5 V, iar capacitatea este de 2 Ah + 2 Ah = 4 Ah.
   E ≈ 1,5 V × 4 Ah = 6 Wh.
   Celulele au aceeași tensiune la borne, iar capacitățile lor se adună.

[Înapoi la cuprins](../CUPRINS.md)
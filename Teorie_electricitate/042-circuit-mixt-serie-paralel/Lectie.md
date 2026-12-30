# *042. Circuit mixt (serie-paralel)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Circuite în serie și în paralel

## *Definiție*

Un circuit mixt conține atât conexiuni în serie, cât și conexiuni în paralel.

## *Principiu și teorie*

Nodurile te ajută să identifici grupurile de rezistoare în serie sau în paralel și să le înlocuiești succesiv cu rezistențele lor echivalente. Dacă schema nu se poate reduce astfel, poți aplica legile lui Kirchhoff.

## *La ce ajută*

Simplificarea circuitului permite calcularea curentului total, a tensiunilor la borne și a curenților din ramuri.

## *Aplicații în viața reală*

Când o sursă alimentează mai multe module în paralel, rezistența ei internă se modelează în serie cu grupul de module.

## *Exemplu de utilizare*

Conectează două rezistoare de 2 kΩ în paralel, apoi leagă grupul în serie cu un rezistor de 1 kΩ. Alimentează circuitul la 6 V și măsoară tensiunea la bornele grupului paralel.

## *Probleme rezolvate*

1. Ce rezistență echivalentă are montajul și ce curent furnizează sursa de 6 V?
   R_paralel = 2 kΩ / 2 = 1 kΩ, iar R_total = 1 kΩ + 1 kΩ = 2 kΩ.
   I_total = 6 V / 2 kΩ = 3 mA.
   Rezistența echivalentă a grupului paralel se adună cu rezistența montată în serie.

2. Ce tensiune are grupul paralel la borne și ce curent trece prin fiecare rezistor de 2 kΩ?
   U_paralel = 3 mA × 1 kΩ = 3 V, iar I_ramură = 3 V / 2 kΩ = 1,5 mA.
   Cele două ramuri au aceeași tensiune și rezistențe egale, astfel că împart curentul total în mod egal.

[Înapoi la cuprins](../CUPRINS.md)
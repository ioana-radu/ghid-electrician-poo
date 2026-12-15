# *006. Circuit electric*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Bazele electricității

## *Definiție*

Un circuit electric este un ansamblu de elemente conectate între ele. Într-un circuit alimentat, curentul poate circula dacă are un traseu închis.

## *Principiu și teorie*

Un nod reunește borne conectate direct între ele, iar o ramură leagă două noduri și poate conține unul sau mai multe elemente. O buclă este un traseu închis prin circuit. În modelul ideal, printr-o ramură întreruptă nu circulă curent.

## *La ce ajută*

Identificarea nodurilor și a ramurilor te ajută să citești o schemă și să urmărești traseele curentului. Astfel, poți localiza întreruperile și conexiunile greșite.

## *Aplicații în viața reală*

Într-o lanternă, întrerupătorul închide sau deschide circuitul lămpii. Pe o placă electronică, mai multe ramuri pot alimenta componente diferite de la aceeași sursă.

## *Exemplu de utilizare*

În acest circuit, întrerupătorul S1 controlează aprinderea LED-ului, iar rezistorul de 330 Ω limitează curentul prin el.

~~~text
+5 V ── S1 ── 330 Ω ── LED roșu ── 0 V
~~~

1. Cu sursa oprită, montează componentele în serie pe placa de test. Verifică dacă bornele rezistorului sunt în grupuri de contacte distincte. Leagă anodul LED-ului la rezistor și catodul la 0 V. Poți identifica polaritatea după marcajele LED-ului sau din fișa tehnică.

2. Setează sursa la 5 V, cu o limită de curent de aproximativ 20 mA. Pornește sursa și verifică dacă LED-ul se stinge când S1 este deschis și se aprinde când S1 este închis.

3. Cu S1 închis, măsoară tensiunea continuă la bornele rezistorului. Dacă măsori aproximativ 3 V, curentul este I ≈ 3 V / 330 Ω ≈ 9 mA. Dacă LED-ul nu se aprinde, oprește sursa și verifică polaritatea LED-ului, conexiunile pe placa de test și continuitatea întrerupătorului în poziția închisă.

## *Probleme rezolvate*

1. Ce curent trece prin circuit și ce tensiune cade pe rezistorul de 330 Ω când S1 este deschis?
   I = 0 A, iar U = 0 A × 330 Ω = 0 V.
   În modelul ideal, întrerupătorul deschis întrerupe singurul traseu al curentului.

2. Ce curent trece prin circuit când S1 este închis, sursa furnizează 5 V, iar tensiunea la bornele LED-ului este de 2 V?
   I = (5 V − 2 V) / 330 Ω ≈ 9,1 mA.
   Ceilalți 3 V cad pe rezistor, prin care trece același curent ca prin LED.

[Înapoi la cuprins](../CUPRINS.md)
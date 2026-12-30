# *023. Relee*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Dispozitive de protecție

## *Definiție*

Un releu folosește un semnal de comandă pentru a conecta sau deconecta un circuit.

## *Principiu și teorie*

La un releu electromagnetic cu contact comutator, alimentarea bobinei mută contactul comun (COM) de la contactul normal închis (NC) la cel normal deschis (NO). La întreruperea curentului printr-o bobină de curent continuu, dioda de roată liberă limitează impulsul de tensiune.

## *La ce ajută*

Un releu permite comanda unei sarcini dintr-un circuit separat. Bobina și contactele sunt izolate electric între ele în limitele specificate în fișa tehnică.

## *Aplicații în viața reală*

Releele comută sarcini în termostate, automatizări și module de comandă.

## *Exemplu de utilizare*

Comandă un releu de 5 V cu un modul cu driver și diodă integrate sau cu un MOSFET cu canal N care conduce suficient la tensiunea de comandă disponibilă. În varianta de mai jos, circuitul de comandă și sursa de 5 V au punctul de 0 V comun.

~~~text
+5 V ── bobină ── drenă MOSFET
                  sursă MOSFET ── 0 V
Semnal de comandă ── poartă MOSFET
Poartă MOSFET ── 10 kΩ ── 0 V
Diodă în paralel cu bobina: catod la +5 V, anod la drenă
+5 V ── COM/NO ── 330 Ω ── LED roșu ── 0 V
~~~

Rezistorul de 10 kΩ menține MOSFET-ul blocat când semnalul de comandă nu este aplicat. Anodul LED-ului se leagă la rezistorul de 330 Ω, iar catodul la 0 V.

## *Probleme rezolvate*

1. Ce curent absoarbe o bobină de 70 Ω alimentată la 5 V și poate fi conectată direct la o ieșire GPIO limitată la 10 mA?
   I = 5 V / 70 Ω ≈ 71 mA.
   Bobina necesită un driver, deoarece curentul ei depășește limita ieșirii GPIO.

2. Când se aprinde LED-ul din schema de mai sus?
   LED-ul se aprinde când bobina este alimentată și contactul COM–NO se închide.
   Contactul închis completează circuitul LED-ului, iar rezistorul de 330 Ω limitează curentul.

[Înapoi la cuprins](../CUPRINS.md)
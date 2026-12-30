# 002. Tensiune electrică

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Bazele electricității

## Definiție

Într-un circuit, tensiunea electrică dintre două puncte este diferența dintre potențialele lor electrice. Este măsurată în volți (V), iar un volt este egal cu un joule pe coulomb (1V = J/C).

## Principiu și teorie

Pentru a măsura tensiunea dintre două puncte ale unui circuit, voltmetrul se conectează în paralel, cu câte o bornă la fiecare punct. Dacă se inversează conexiunile voltmetrului, semnul tensiunii măsurate se schimbă.

## La ce ajută

Măsurarea tensiunii în timpul în care circuitul alimentează o sarcină permite verificarea tensiunii de alimentare și a căderilor de tensiune pe componente și conexiuni.

## Aplicații în viața reală

O baterie descărcată poate avea o tensiune apropiată de cea nominală în gol, dar tensiunea la borne poate scădea semnificativ sub sarcină. Un divizor rezistiv furnizează o fracțiune din tensiunea de intrare, care poate servi drept referință dacă tensiunea de intrare este stabilă și curentul preluat de la ieșire este neglijabil.

## Exemplu de utilizare

Două rezistoare de câte 1 kΩ, conectate în serie la o sursă de 5 V, formează un divizor de tensiune. Voltmetrul indică aproximativ 2,5 V cu borna pozitivă la joncțiunea rezistoarelor și borna negativă la borna minus a sursei.

~~~text
+5 V ── 1 kΩ ──●── 1 kΩ ── 0 V
                Vout
~~~

1. Pentru a măsura tensiunea la ieșire, voltmetrul se setează pe modul de tensiune continuă (DC). Sonda neagră se conectează la punctul de 0 V, iar cea roșie la nodul Vout.

2. Cu sursa oprită, se conectează un rezistor de 1 kΩ între Vout și punctul de 0 V. Cele două rezistoare din ramura inferioară sunt astfel în paralel și au o rezistență echivalentă de 500 Ω.

3. După repornirea sursei, voltmetrul ar trebui să indice aproximativ 1,67 V. Tensiunea de ieșire se calculează în volți cu relația Vout = 5 × 500/(1000 + 500) ≈ 1,67 V. Scăderea de la 2,5 V la 1,67 V arată efectul sarcinii asupra tensiunii de ieșire.

## Probleme rezolvate

1. Ce tensiune are la ieșire un divizor fără sarcină, format din două rezistoare de câte 1 kΩ și alimentat la 5 V? 

Vout = 5 V × 1/(1 + 1) = 2,5 V.
Pe fiecare rezistor cade jumătate din tensiunea sursei, deoarece rezistențele sunt egale.

2. Ce tensiune are sarcina la borne dacă sursa furnizează 5 V, iar căderea totală de tensiune pe fire este de 0,4 V? 

5 V − 0,4 V = 4,6 V.
Tensiunea la bornele sarcinii este tensiunea sursei minus căderea de tensiune pe fire.

[Înapoi la cuprins](../CUPRINS.md)

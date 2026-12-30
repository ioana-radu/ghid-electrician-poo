# *040. Conexiune în serie*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Circuite în serie și în paralel

## *Definiție*

Două sau mai multe elemente sunt conectate în serie când sunt legate unul după altul pe aceeași ramură, fără derivații între ele.

## *Principiu și teorie*

Prin toate elementele conectate în serie trece același curent. Rezistența echivalentă este suma rezistențelor, iar căderile de tensiune pe rezistoare însumează tensiunea aplicată la capetele grupului.

## *La ce ajută*

Conectarea rezistoarelor în serie permite obținerea unei rezistențe mai mari și împărțirea tensiunii între ele.

## *Aplicații în viața reală*

Un rezistor în serie cu un LED limitează curentul. Două rezistoare în serie formează un divizor de tensiune dacă ieșirea se ia din punctul lor comun.

## *Exemplu de utilizare*

Conectează în serie două rezistoare de 1 kΩ și 4 kΩ la o sursă de 5 V. Măsoară tensiunea la bornele fiecărui rezistor și verifică dacă suma celor două valori este apropiată de 5 V.

## *Probleme rezolvate*

1. Ce curent trece prin două rezistoare de 1 kΩ și 4 kΩ conectate în serie la 5 V și ce tensiune cade pe fiecare?
   R_echiv = 1 kΩ + 4 kΩ = 5 kΩ, iar I = 5 V / 5 kΩ = 1 mA.
   U₁ = 1 mA × 1 kΩ = 1 V, iar U₂ = 1 mA × 4 kΩ = 4 V.
   Același curent trece prin ambele rezistoare, astfel că pe rezistorul mai mare cade o tensiune mai mare.

2. Ce se întâmplă cu intensitatea curentului dacă scoți unul dintre rezistoare și lași legătura deschisă?
   I = 0 A.
   Scoaterea rezistorului întrerupe singurul traseu al curentului.

[Înapoi la cuprins](../CUPRINS.md)
# *093. Contorizare netă*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Energie solară

## *Definiție*

Contorizarea netă este un mecanism prin care energia livrată în rețea poate compensa energia preluată din rețea, conform regulilor aplicabile.

## *Principiu și teorie*

Contorul bidirecțional înregistrează separat energia importată și energia exportată. Energia produsă și consumată simultan în instalație nu trece prin contorul de la punctul de racordare.

## *La ce ajută*

Valorile înregistrate de contor permit calcularea schimbului net de energie cu rețeaua. Compensarea pe factură depinde de contract și de reglementările aplicabile.

## *Aplicații în viața reală*

Un prosumator poate folosi o parte din producția fotovoltaică în locuință, poate livra surplusul în rețea și poate prelua energie când producția nu acoperă consumul.

## *Exemplu de utilizare*

Într-un tabel, notează producția și consumul pe intervale scurte. Într-un model fără baterie, presupune că puterile sunt constante în fiecare interval. Înregistrează surplusul ca export și deficitul ca import, apoi însumează separat cele două valori.

## *Probleme rezolvate*

1. Câtă energie se exportă dacă panourile produc 10 kWh, din care 6 kWh sunt consumați direct în locuință, iar instalația nu are baterie?
   E_export = 10 kWh − 6 kWh = 4 kWh.
   Energia produsă care nu este folosită local ajunge în rețea.

2. Care este importul net dacă, pe parcursul celor două intervale, contorul înregistrează în total 8 kWh importați și 4 kWh exportați?
   E_import_net = 8 kWh − 4 kWh = 4 kWh.
   Acesta este bilanțul energetic. Factura se calculează conform regulilor de compensare aplicabile.

## *Surse*

- [ANRE — informații pentru prosumatori](https://anre.ro/consumatori/energie-electrica/cum-devin-prosumator/)

[Înapoi la cuprins](../CUPRINS.md)
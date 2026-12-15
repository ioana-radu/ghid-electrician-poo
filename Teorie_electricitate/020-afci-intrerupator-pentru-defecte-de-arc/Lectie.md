# *020. AFCI (întrerupător pentru defecte de arc)*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Dispozitive de protecție

## *Definiție*

Un AFCI detectează arcurile electrice de defect și întrerupe alimentarea circuitului. În standardul IEC 62606, dispozitivele de detectare a defectelor de arc sunt denumite AFDD.

## *Principiu și teorie*

Dispozitivul analizează forma curentului și urmărește variații rapide și tipare repetate pentru a deosebi un arc periculos de variațiile produse la comutarea normală.

## *La ce ajută*

Întreruperea alimentării la detectarea unui arc reduce riscul de incendiu provocat de conexiuni slăbite sau de izolație deteriorată.

## *Aplicații în viața reală*

Un conductor deteriorat sau o bornă slăbită poate produce un arc în serie cu sarcina. Izolația deteriorată poate favoriza apariția unui arc între conductoare.

## *Exemplu de utilizare*

Compară în simulare forma curentului unei sarcini rezistive în regim normal cu cea obținută folosind un model de arc în serie. Urmărește întreruperile și variațiile rapide ale curentului.

## *Probleme rezolvate*

1. Poate funcția de detecție a arcului să declanșeze dacă apare un arc în serie la 4 A într-un circuit protejat de un întrerupător de 16 A?
   Da, dacă dispozitivul recunoaște tiparul caracteristic arcului.
   Deși 4 A < 16 A, detecția arcului se bazează pe forma curentului.

2. Poate declanșa protecția diferențială dacă tot curentul care pleacă pe fază se întoarce pe neutru?
   IΔ ≈ 0 A, deci funcția diferențială rămâne inactivă.
   Curenții se compensează chiar dacă în circuit apare un arc.

## *Surse*

- [IEC 62606 — cerințe pentru dispozitivele AFDD, versiunea consolidată](https://webstore.iec.ch/en/publication/80273)

[Înapoi la cuprins](../CUPRINS.md)
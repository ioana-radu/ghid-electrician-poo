# *070. Motor de curent continuu*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Motoare electrice

## *Definiție*

Un motor de curent continuu transformă energia electrică furnizată de o sursă de curent continuu în energie mecanică. La varianta cu perii, colectorul schimbă sensul curentului prin înfășurările rotorului pe măsură ce acesta se rotește.

## *Principiu și teorie*

La un motor cu perii și magneți permanenți, rotația induce o tensiune E care se opune alimentării. În regim staționar, U ≈ E + I × R, unde R este rezistența înfășurării rotorului. Cuplul electromagnetic este aproximativ proporțional cu intensitatea curentului.

## *La ce ajută*

Curentul de pornire și cel din regim normal ajută la alegerea sursei și a driverului. Driverul trebuie să suporte vârful de curent sau să îl limiteze.

## *Aplicații în viața reală*

Motoarele de curent continuu antrenează roboți mobili, ventilatoare de jucărie și actuatoare.

## *Exemplu de utilizare*

Comandă un motor de 5 V cu o punte H compatibilă cu tensiunea și curentul motorului. Conectează masa circuitului de comandă la masa modulului dacă schema acestuia o cere. Inversează polaritatea la borne prin puntea H pentru a schimba sensul rotației.

## *Probleme rezolvate*

1. Ce curent ar absorbi un motor cu rezistența de 2 Ω dacă arborele ar fi blocat, iar sursa ar menține 5 V la borne?
   I_blocare ≈ 5 V / 2 Ω = 2,5 A.
   Cu arborele blocat, E = 0 V, iar curentul se apropie de 2,5 A după tranzitoriul inductiv.

2. Ce curent absoarbe același motor în mers dacă tensiunea indusă este de 4 V?
   I ≈ (5 V − 4 V) / 2 Ω = 0,5 A.
   Tensiunea indusă lasă aproximativ 1 V pe rezistența înfășurării.

[Înapoi la cuprins](../CUPRINS.md)
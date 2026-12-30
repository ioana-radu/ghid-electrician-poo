# *085. Sistem IT*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Sistem de împământare

## *Definiție*

Într-un sistem IT, sursa este izolată față de pământ sau are un punct legat la pământ printr-o impedanță. Carcasele conductoare ale echipamentelor sunt legate la pământ.

## *Principiu și teorie*

La primul defect, curentul este limitat de capacitățile instalației față de pământ și de impedanțele căii de întoarcere. Dispozitivul de monitorizare a izolației semnalizează defectul, iar alimentarea poate continua dacă sunt îndeplinite condițiile de protecție. Un al doilea defect pe alt conductor activ impune deconectarea automată.

## *La ce ajută*

Sistemul IT permite menținerea alimentării la primul defect în condițiile prevăzute de proiect. Alarma permite localizarea și remedierea lui înainte să apară un al doilea defect.

## *Aplicații în viața reală*

Sistemul IT se folosește în anumite spații medicale și în procese industriale unde continuitatea alimentării este importantă.

## *Exemplu de utilizare*

Simulează un prim contact între o fază și o carcasă, folosind o impedanță mare pe calea de întoarcere la sursă. Adaugă un defect pe altă fază, la o carcasă conectată la același PE, și urmărește noua buclă de curent.

## *Probleme rezolvate*

1. Ce curent apare la primul defect dacă tensiunea aplicată buclei este de 230 V, iar rezistența echivalentă a buclei este de 23 kΩ?
   I_defect = 230 V / 23 kΩ = 0,010 A = 10 mA.
   În acest model pur rezistiv, rezistența mare a buclei limitează curentul.

2. Ce se întâmplă dacă apar defecte pe două faze diferite, la carcase legate prin același conductor PE?
   Cele două defecte pot închide o buclă între faze prin carcase și PE.
   Bucla poate avea o impedanță mult mai mică decât la primul defect, astfel că prin ea poate trece un curent mult mai mare.

[Înapoi la cuprins](../CUPRINS.md)
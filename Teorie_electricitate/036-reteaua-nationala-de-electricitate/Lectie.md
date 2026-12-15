# *036. Rețeaua națională de electricitate*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Generarea energiei

## *Definiție*

Rețeaua națională de electricitate cuprinde liniile și stațiile de transport și distribuție care leagă producătorii de consumatori și permit schimburi cu rețelele altor țări.

## *Principiu și teorie*

Pentru ca frecvența să rămână stabilă, producția și importurile trebuie să acopere consumul, exporturile și pierderile. Într-un sistem sincron, un deficit de putere tinde să reducă frecvența, iar un surplus tinde să o crească.

## *La ce ajută*

Bilanțul de putere explică de ce operatorul ajustează producția și menține rezerve pentru variații de consum sau opriri neprevăzute.

## *Aplicații în viața reală*

Importurile pot contribui la acoperirea vârfului de consum de seară, iar rezervele pot compensa pierderea bruscă a unei centrale.

## *Exemplu de utilizare*

Într-un tabel, notează pentru fiecare oră producția a trei centrale, importul, consumul și pierderile, toate ca puteri medii în MW. Calculează bilanțul fiecărei ore și identifică intervalele cu deficit sau surplus.

## *Probleme rezolvate*

1. Care este bilanțul de putere dacă producția este de 7 000 MW, importul de 400 MW, consumul de 7 300 MW și pierderile de 100 MW, fără exporturi?
   Bilanț = 7 000 MW + 400 MW − 7 300 MW − 100 MW = 0 MW.
   Producția și importul acoperă exact consumul și pierderile.

2. Ce deficit apare imediat dacă, din acest regim echilibrat, se oprește o sursă care furniza 200 MW, iar celelalte valori rămân constante?
   Bilanț = 0 MW − 200 MW = −200 MW.
   Deficitul inițial este de 200 MW, înainte ca rezervele să compenseze pierderea.

[Înapoi la cuprins](../CUPRINS.md)
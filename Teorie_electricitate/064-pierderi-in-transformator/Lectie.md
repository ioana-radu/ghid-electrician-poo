# *064. Pierderi în transformator*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Transformatoare

## *Definiție*

Pierderile într-un transformator reprezintă diferența dintre puterea activă absorbită la intrare și puterea activă livrată sarcinii. Această diferență se disipă în principal sub formă de căldură.

## *Principiu și teorie*

Pierderile în înfășurări apar prin efect Joule și cresc cu pătratul curentului dacă rezistența rămâne constantă. Pierderile în miez, cauzate de histerezis și de curenți turbionari, apar și când transformatorul funcționează în gol.

## *La ce ajută*

Cunoașterea pierderilor permite estimarea randamentului, a încălzirii și a puterii absorbite în gol.

## *Aplicații în viața reală*

Miezurile laminate reduc pierderile prin curenți turbionari. La transformatoarele alimentate permanent, pierderile în gol contribuie la consum chiar în lipsa sarcinii.

## *Exemplu de utilizare*

În simulator, adaugă câte o rezistență în serie cu fiecare înfășurare pentru a modela pierderile în cupru. Adaugă o rezistență în paralel cu primarul transformatorului ideal pentru a modela pierderile în miez.

## *Probleme rezolvate*

1. Ce pierderi și ce randament are un transformator care absoarbe 50 W și livrează 46 W sarcinii?
   P_pierderi = 50 W − 46 W = 4 W, iar η = (46 W / 50 W) × 100% = 92%.
   Randamentul arată ce procent din puterea absorbită ajunge la sarcină.

2. Câtă putere se pierde într-o înfășurare la 2 A dacă pierderea la 1 A este de 2 W, iar rezistența rămâne constantă?
   P_pierderi = 2 W × (2 A / 1 A)² = 8 W.
   Dublarea curentului mărește pierderile prin efect Joule de patru ori.

[Înapoi la cuprins](../CUPRINS.md)
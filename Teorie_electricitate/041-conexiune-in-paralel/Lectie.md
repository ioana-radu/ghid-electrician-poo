# *041. Conexiune în paralel*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Circuite în serie și în paralel

## *Definiție*

Două sau mai multe elemente sunt conectate în paralel când au bornele legate la aceeași pereche de noduri.

## *Principiu și teorie*

Toate ramurile au aceeași tensiune la borne, iar curentul total este suma curenților din ramuri. Pentru două rezistoare în paralel, 1/R_echiv = 1/R₁ + 1/R₂.

## *La ce ajută*

Conexiunea în paralel permite alimentarea mai multor sarcini la aceeași tensiune. Dacă o ramură se întrerupe, celelalte pot rămâne alimentate.

## *Aplicații în viața reală*

Corpurile de iluminat și modulele unui aparat pot fi alimentate în paralel de la aceeași sursă.

## *Exemplu de utilizare*

Conectează la o sursă de 5 V două ramuri în paralel, fiecare cu un LED roșu și un rezistor de 330 Ω în serie.

~~~text
        ┌── 330 Ω ── LED1 ──┐
+5 V ───┤                   ├── 0 V
        └── 330 Ω ── LED2 ──┘
~~~

1. Leagă anodul fiecărui LED la rezistorul din ramura sa și catodul la 0 V. Fiecare rezistor limitează curentul prin LED-ul său.

2. Măsoară tensiunea la bornele fiecărui rezistor și calculează curentul împărțind tensiunea măsurată la 330 Ω.

3. Oprește sursa, deconectează o ramură și repornește montajul. Celălalt LED rămâne aprins. Dacă pe fiecare LED cad aproximativ 2 V, curentul total scade de la aproximativ 18 mA la 9 mA.

## *Probleme rezolvate*

1. Ce rezistență echivalentă au două rezistoare de 1 kΩ în paralel și ce curent total absorb la 5 V?
   R_echiv = 1 kΩ / 2 = 500 Ω, iar I_total = 5 V / 500 Ω = 10 mA.
   Prin fiecare rezistor trec 5 mA, iar cei doi curenți se adună.

2. Ce rezistență și ce curent rămân dacă deconectezi unul dintre rezistoare?
   R_echiv = 1 kΩ, iar I_total = 5 V / 1 kΩ = 5 mA.
   Sursa alimentează doar ramura rămasă, care are în continuare 5 V la borne.

[Înapoi la cuprins](../CUPRINS.md)
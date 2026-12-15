# *061. Transformator coborâtor de tensiune*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Transformatoare

## *Definiție*

Un transformator coborâtor furnizează în secundar o tensiune alternativă mai mică decât cea aplicată în primar.

## *Principiu și teorie*

Secundarul are mai puține spire decât primarul. În modelul ideal, V₂/V₁ = N₂/N₁, iar sub sarcină I₂/I₁ = N₁/N₂. Curentul din secundar este astfel mai mare decât cel din primar, la aceeași putere aparentă.

## *La ce ajută*

Transformatorul permite alimentarea unui circuit la o tensiune alternativă mai mică. Dacă circuitul necesită tensiune continuă, la secundar se pot adăuga un redresor și un filtru.

## *Aplicații în viața reală*

Transformatoarele coborâtoare sunt folosite la sonerii, în unele surse de laborator și în posturile de distribuție.

## *Exemplu de utilizare*

Simulează o punte redresoare cu sarcină rezistivă, alimentată de la un secundar cu tensiune sinusoidală de 6 V eficace. Compară vârful tensiunii din secundar cu vârful tensiunii redresate.

## *Probleme rezolvate*

1. Ce tensiune eficace apare în secundar dacă primarul este alimentat la 12 V eficace, iar raportul de spire N₁:N₂ este de 2:1?
   V₂ = 12 V / 2 = 6 V.
   În modelul ideal, tensiunea se înjumătățește odată cu numărul de spire.

2. Care este tensiunea de vârf în secundar și cât rămâne după punte dacă fiecare diodă are o cădere directă de aproximativ 0,7 V?
   V_vârf = 6 V × √2 ≈ 8,49 V, iar V_redresată,vârf ≈ 8,49 V − 2 × 0,7 V ≈ 7,1 V.
   În fiecare alternanță conduc două diode, iar căderile lor de tensiune se adună.

[Înapoi la cuprins](../CUPRINS.md)
# *043. Circuite RLC*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Circuite în serie și în paralel

## *Definiție*

Un circuit RLC conține un rezistor, o bobină și un condensator, caracterizate prin rezistența R, inductanța L și capacitatea C.

## *Principiu și teorie*

În regim sinusoidal, impedanța unui circuit RLC serie este Z = R + j × (ωL − 1/(ωC)), unde ω = 2πf. La frecvența de rezonanță f₀ = 1/(2π × √(L × C)), reactanțele bobinei și condensatorului se compensează. O rezistență mai mare reduce vârful de curent la rezonanță.

## *La ce ajută*

Analiza unui circuit RLC permite alegerea frecvenței de rezonanță și estimarea tensiunilor pe bobină și condensator, care pot depăși tensiunea sursei.

## *Aplicații în viața reală*

Circuitele RLC se folosesc în filtre și la selectarea frecvențelor în receptoarele radio.

## *Exemplu de utilizare*

Simulează un circuit serie cu R = 100 Ω, L = 10 mH și C = 100 nF, alimentat de o sursă sinusoidală de 1 V eficace. Trasează tensiunea la bornele rezistorului în funcție de frecvență și identifică maximul.

## *Probleme rezolvate*

1. Care este frecvența de rezonanță pentru L = 10 mH și C = 100 nF?
   f₀ = 1/(2π × √(0,01 H × 0,0000001 F)) ≈ 5,03 kHz.
   La această frecvență, reactanțele bobinei și condensatorului sunt egale în modul și au semne opuse.

2. Ce curent eficace trece prin circuit la rezonanță dacă sursa furnizează 1 V eficace, iar rezistența totală este de 100 Ω?
   I = 1 V / 100 Ω = 10 mA.
   La rezonanță, impedanța circuitului serie este egală cu rezistența totală.

[Înapoi la cuprins](../CUPRINS.md)
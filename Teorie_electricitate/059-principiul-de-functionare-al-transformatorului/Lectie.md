# *059. Principiul de funcționare al transformatorului*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Transformatoare

## *Definiție*

Transformatorul funcționează prin inducție reciprocă. Fluxul magnetic variabil produs în miez induce o tensiune în înfășurarea secundară.

## *Principiu și teorie*

Curentul de magnetizare din primar creează fluxul magnetic comun, iar conectarea unei sarcini la secundar mărește curentul absorbit de primar. Alimentarea primarului obișnuit la tensiune continuă poate satura miezul și supraîncălzi înfășurarea.

## *La ce ajută*

Relația dintre tensiune, frecvență și flux explică de ce un transformator trebuie folosit în intervalul de frecvențe pentru care a fost proiectat.

## *Aplicații în viața reală*

Transformatoarele de semnal cuplează etaje electronice, iar cele de alimentare adaptează tensiunea alternativă.

## *Exemplu de utilizare*

Simulează un transformator cu rezistență în primar. Compară tensiunea din secundar la alimentare sinusoidală cu cea obținută la conectarea unei tensiuni continue. În al doilea caz, tensiunea indusă apare doar cât timp fluxul se schimbă.

## *Probleme rezolvate*

1. Ce impedanță se vede din primarul unui transformator ideal cu raportul de spire N₁/N₂ = 3 și un rezistor de 100 Ω în secundar?
   Z_primar = 3² × 100 Ω = 900 Ω.
   Impedanța sarcinii se reflectă în primar înmulțită cu pătratul raportului de spire.

2. Cum se schimbă fluxul magnetic de vârf dacă frecvența se înjumătățește, iar tensiunea sinusoidală și numărul de spire rămân aceleași?
   Φ_vârf,nou ≈ 2 × Φ_vârf,inițial.
   Fluxul de vârf este aproximativ invers proporțional cu frecvența, astfel că miezul ajunge mai ușor la saturație.

[Înapoi la cuprins](../CUPRINS.md)
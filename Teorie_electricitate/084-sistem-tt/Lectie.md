# *084. Sistem TT*

[Mergi direct la problemele rezolvate](#probleme-rezolvate)

Categorie — Sistem de împământare

## *Definiție*

Într-un sistem TT, un punct al sursei este legat direct la pământ, iar carcasele conductoare ale echipamentelor sunt conectate prin PE la o priză de pământ locală, independentă de cea a sursei.

## *Principiu și teorie*

La un defect între fază și carcasă, curentul revine la sursă prin prizele de pământ și prin sol. Impedanța acestei bucle poate limita curentul la o valoare prea mică pentru declanșarea disjunctorului. Protecția diferențială detectează curentul care se întoarce pe altă cale decât neutrul.

## *La ce ajută*

Schema TT arată cum se coordonează rezistența prizei de pământ locale cu sensibilitatea protecției diferențiale.

## *Aplicații în viața reală*

Sistemul TT se întâlnește în locuințe și în alte instalații care au o priză de pământ proprie pentru conectarea conductorului PE.

## *Exemplu de utilizare*

Pe o schemă TT, urmărește bucla de defect de la fază la carcasă, apoi prin PE, electrodul local, sol și electrodul sursei.

## *Probleme rezolvate*

1. Ce valoare are produsul R_A × IΔn dacă rezistența prizei locale și a legăturii de protecție este de 100 Ω, iar curentul diferențial nominal de declanșare este de 30 mA?
   R_A × IΔn = 100 Ω × 0,030 A = 3 V.
   Produsul reprezintă căderea de tensiune pe R_A la curentul IΔn și se folosește la verificarea coordonării protecției.

2. Ce curent de defect apare la 230 V dacă impedanța totală a buclei este de 115 Ω?
   I_defect ≈ 230 V / 115 Ω = 2 A.
   Cei 2 A sunt sub curentul nominal al unui disjunctor de 16 A, astfel că protecția la supracurent nu declanșează pe baza acestui curent de defect singur.

[Înapoi la cuprins](../CUPRINS.md)
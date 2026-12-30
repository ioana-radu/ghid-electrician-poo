# Ghidul Electricianului • Etapa 3

![Răscrucea dintre atelier, laborator și seră](previzualizari/harta-2x.png)

## Cum se construiește scena

Decorul ocupă 480 × 270 px. Peste el desenăm piesele vizibile și apoi ucenica. Imaginile de mai sus și de mai jos sunt probe statice. În joc folosim [cele șase texturi PNG](../assets/grafica), pentru ca fiecare obiect să poată fi mutat sau ascuns independent.

| Fișier | Dimensiuni în px | Colț stânga sus în exemplu (x, y) |
|---|---:|---|
| harta.png | 480 × 270 | 0, 0 |
| laborator.png | 480 × 270 | 0, 0 |
| ucenica.png | 18 × 32 | 199, 135 afară sau 199, 183 în laborator |
| panou.png | 48 × 36 | 394, 142 |
| pompa.png | 32 × 28 | 366, 135 |
| senzor.png | 12 × 24 | 362, 163 |

Originea este colțul de sus din stânga. Pentru mișcare folosim punctul dintre bocanci, la (9, 32) față de colțul personajului. Pe hartă acesta pornește la (208, 167).

## Grila și afișarea

![Grila de poziționare](previzualizari/harta-grila.png)

Grila este un reper pentru poziționare, separat de desen. Cele 30 de coloane și 16 rânduri de câte 16 px încep la (0, 7). Rămân 7 px de decor sus și jos. Conturul podului și obstacolele se vor defini separat în #19.

Desenăm întâi la rezoluția de bază. Alegem cel mai mare factor întreg care încape în fereastră, centrăm scena și dezactivăm filtrarea liniară. De exemplu, la 1280 × 720 folosim 2×, adică 960 × 540. La 1920 × 1080 folosim 4×. Proba de export a verificat prin eșantionare culorile pixelilor la 1×, 2×, 3× și 4×. Fereastra reală se testează în #18.

## Laboratorul

![Tabla pregătită pentru lecții](previzualizari/laborator-2x.png)

Rezervăm dreptunghiul de la (110, 45) cu dimensiunea 200 × 80 px pentru formule sau titluri scurte. Lecțiile lungi vor avea pagini dedicate. [Verifică zona pe grilă](previzualizari/laborator-grila.png).

## Paleta de referință

| Culoare | Cod | Rol |
|---|---|---|
| Verde brad | `#103E32` | Tabla și umbrele |
| Turcoaz | `#108C89` | Salopeta, senzorul și pompa |
| Chihlimbar | `#FFB627` | Casca și indicațiile pentru interacțiune |
| Crem | `#FFF1D0` | Text pe fundal închis |
| Bleumarin | `#152438` | Contururi și text pe fundal deschis |

Paleta ghidează accentele și interfața. Asociem stările pieselor cu pictograme și text, ca să poată fi distinse și fără culoare.

Ilustrațiile au fost generate cu OpenAI ImageGen după conceptul vizual ales pentru proiect și exportate la dimensiunile de joc. Ucenica are momentan un singur cadru de repaus. Animațiile sunt planificate în #20.

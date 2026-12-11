/*
  SpectrumStart : visualiseur de spectre, version de départ du TP7.1
  Licence CC BY-SA 4.0.

  But : afficher le niveau du son capté par le micro dans l'octave
  la plus forte (bandes de fréquences 1 à 7), ainsi que le rang de
  cette octave.

  Rôles :
  - acquisition.ino : acquisition du micro, 256 conversions, centrage ;
  - traitement.ino : spectre par octave, octave la plus forte et niveau ;
  - affichage.ino : afficheur LCD1602 et texte.

  Cet onglet est le rôle Intégrateur : contrat entre les rôles,
  setup() et loop(). Les variables partagées sont déclarées ici.

  Montage :
  - micro MAX9814 : OUT sur A1, VDD sur 3V3, GAIN à la masse ;
  - AREF relié au 3V3 : référence EXTERNAL ;
  - LCD1602 : RS = 2, E = 3, DB4 = 4, DB5 = 5, DB6 = 6, DB7 = 7.
*/

#define FHT_SAMPLES_N 256  // Nombre d'échantillons, à définir avant les includes.
#define OCT_NORM 1          // Énergie de chaque octave divisée par son nombre de raies.

#include <AvrFHT.h>
#include <fht_window.h>
#include <fht_reorder.h>
#include <fht_mag_octave.h>
#include <LiquidCrystal.h>

// 0 : fonctionnement normal.
// Tests d'un seul rôle, au moniteur ou au traceur série (115200 bauds) :
// 1 : Acquisition ; 2 : Traitement ; 3 : Affichage ; 4 : Traitement au traceur série.
#define TEST 2

// ---- Contrat entre les rôles ----
const byte NB_OCTAVES = 7;  // Octaves 1 à 7 ; l'octave 0 (composante continue) est ignorée.

byte octaveForte;   // Rang de l'octave de plus haut niveau : 1 à 7.
byte niveauOctave;  // Niveau de cette octave : 0 à 255.

void setup() {
  Serial.begin(115200);
  initAcquisition();
  initAffichage();
}

void loop() {
#if TEST == 1
  acquerir();
  testerAcquisition();

#elif TEST == 2
  acquerir();
  analyser();
  testerTraitement();

#elif TEST == 4
  acquerir();
  analyser();
  testerTraitementTraceur();

#elif TEST == 3
  testerAffichage();
  afficher();

#else
  acquerir();
  analyser();
  afficher();
#endif
}

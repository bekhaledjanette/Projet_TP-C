// ===== Rôle Traitement =====
// Entrée : fht_input[0..255] (signal centré).
// Sorties : octaveForte (1 à 7) et niveauOctave (0 à 255).

// Fourni : ne pas modifier.
// Calcule le spectre, puis le niveau de chaque octave dans fht_oct_out[0..7].
void __attribute__((noinline)) calculerSpectre() {
  fht_window();
  fht_reorder();
  fht_transform();
  fht_mag_octave();

  // Signale au compilateur que r11 est modifié par fht_mag_octave().
  // Cela force sa sauvegarde à l'entrée de la fonction.
  asm volatile ("" : : : "r11", "memory");
}

// Recherche l'octave ayant le niveau le plus élevé.
// L'octave 0 (composante continue) est ignorée.
// Comparer les octaves 2 à 7 à la meilleure octave trouvée.
// Récupérer le niveau de l'octave la plus forte.
void analyser() {
  calculerSpectre();

  octaveForte = 1;

  for (byte k = 2; k <= NB_OCTAVES; k++) {
    if (fht_oct_out[k] > fht_oct_out[octaveForte]) {
      octaveForte = k;
    }
  }

  niveauOctave = fht_oct_out[octaveForte];
}

// Fourni. TEST 2 : niveaux des octaves, puis octave la plus forte et son niveau.
void testerTraitement() {
  for (byte k = 1; k <= NB_OCTAVES; k++) {
    Serial.print(fht_oct_out[k]);
    Serial.print(' ');
  }

  Serial.print("-> octave ");
  Serial.print(octaveForte);
  Serial.print(", niveau ");
  Serial.println(niveauOctave);
}

// Fourni. TEST 4 : niveau au traceur série, une ligne par trame.
void testerTraitementTraceur() {
  Serial.print("niveau:");
  Serial.println(niveauOctave);
}

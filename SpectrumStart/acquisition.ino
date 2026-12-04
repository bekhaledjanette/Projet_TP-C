// ===== Rôle Acquisition =====
// Entrée : tension du micro sur A1.
// Sortie : fht_input[0..255], signal centré (moyenne retirée).

const byte micPin = A1;
const int ECHELLE = 8;  // Amplification numérique du signal centré.

int micMoy;  // Valeur moyenne du signal dans la trame (0 à 1023).

// Fourni : ne pas modifier.
void initAcquisition() {
  // AREF est relié au 3V3 : la référence EXTERNAL est obligatoire.
  // Cette instruction doit être exécutée avant tout analogRead().
  analogReference(EXTERNAL);

  // Première conversion jetée : la référence vient d'être modifiée.
  analogRead(micPin);
}

// Acquisition de 256 échantillons, calcul de la moyenne et centrage du signal.
// 1. Lire les échantillons et calculer leur somme.
// 2. Calculer la moyenne de la trame.
// 3. Retirer la composante continue et appliquer l'échelle.

void acquerir() {
  long somme = 0;
  
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = analogRead(micPin);
    somme += fht_input[i];
  }

  micMoy = somme / FHT_SAMPLES_N;

  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    fht_input[i] = (fht_input[i] - micMoy) * ECHELLE;
  }
}

// Fourni. TEST 1 : signal centré, une valeur par ligne (Traceur série).
// En silence : courbe plate autour de 0 ; en sifflant : une sinusoïde.
void testerAcquisition() {
  for (int i = 0; i < FHT_SAMPLES_N; i++) {
    Serial.print("micro:");
    Serial.println(fht_input[i] / ECHELLE);
  }
}

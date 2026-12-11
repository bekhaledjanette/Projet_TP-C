# Projet_TP-C
Projet µC, création d'un visualiseur de fréquence en arduino


---------------------------------------------------------------------------------------
Role affichage :



Role acquisition : 
1. Brancher le microphone MAX9814 à l'Arduino.
2. Récupérer le son grâce à la fonction analogRead().
3. Prendre 256 mesures du signal sonore.
4. Calculer la moyenne (micMoy) puis recentrer les valeurs autour de zéro.

- les notions importantes seront que Le microphone capte le sifflement , l'Arduino récupère les variations électriques et L'acquisition transforme ces variations en nombres.
```C
// ===== Rôle Acquisition =====
// Entrée : signal du microphone sur A1
// Sortie : fht_input[0..255], signal centré autour de zéro

const byte micPin = A1;

const int ECHELLE = 8;

int micMoy;

// Initialisation de l'acquisition
void initAcquisition() {

  // On utilise la référence externe de 3.3V
  analogReference(EXTERNAL);

  // Première conversion ignorée
  analogRead(micPin);
}


// Acquisition des 256 échantillons
void acquerir() {

  // Variable pour additionner les valeurs
  long somme = 0;

  // Étape 1 : récupérer les 256 valeurs du microphone
  for (int i = 0; i < FHT_SAMPLES_N; i++) {

    fht_input[i] = analogRead(micPin);

    somme += fht_input[i];
  }

  // Étape 2 : calculer la moyenne
  micMoy = somme / FHT_SAMPLES_N;

  // Étape 3 : recentrer le signal autour de zéro
  for (int i = 0; i < FHT_SAMPLES_N; i++) {

    fht_input[i] =
      (fht_input[i] - micMoy) * ECHELLE;
  }
}


// Test de l'acquisition
// Affichage du signal dans le Traceur série
void testerAcquisition() {

  for (int i = 0; i < FHT_SAMPLES_N; i++) {

    Serial.print("micro:");

    Serial.println(fht_input[i] / ECHELLE);
  }
}
```
Test 2 :

les octaves sont visible en changeant de note, avec un générateur de fréquence la modulation est visible encore plus clairement avec une octave vraiment visible par note

Test 4 :


Role traitement : 

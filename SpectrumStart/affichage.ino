// ===== Rôle Affichage =====
// Entrées : octaveForte (1 à 7) et niveauOctave (0 à 255).
// Sortie : texte sur l'afficheur LCD1602.

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);  // RS, E, DB4, DB5, DB6, DB7.

// Initialise l'afficheur et écrit le titre sur la première ligne.
void initAffichage() {
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("octave niveau");
}

// Affiche le rang de l'octave et le niveau sur la deuxième ligne.
void afficher() {
  // Rang de l'octave, sous le mot "octave".
  lcd.setCursor(3, 1);
  lcd.print(octaveForte);

  // Niveau, sous le mot "niveau".
  lcd.setCursor(11, 1);
  lcd.print(niveauOctave);

  // Efface les éventuels anciens chiffres si le niveau diminue.
  lcd.print("   ");
}

// Fourni. TEST 3 : valeurs fictives, une par demi-seconde.
void testerAffichage() {
  static byte k = 1;

  octaveForte = k;
  niveauOctave = 5 * k * k;

  k = k % NB_OCTAVES + 1;
  delay(500);
}












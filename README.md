# Projet_TP-C
Projet µC, création d'un visualiseur de fréquence en arduino


---------------------------------------------------------------------------------------
Role affichage :

Cablage + compilation du code pour afficher “ Hello, World !”+ modif sur les pins directement sur le code: 

```C
/*
 LiquidCrystal Library - Hello World


Demonstrates the use a 16x2 LCD display.  The LiquidCrystal
library works with all LCD displays that are compatible with the
Hitachi HD44780 driver. There are many of them out there, and you
can usually tell them by the 16-pin interface.


This sketch prints "Hello World!" to the LCD
and shows the time.


 The circuit:
* LCD RS pin to digital pin 12
* LCD Enable pin to digital pin 11
* LCD D4 pin to digital pin 5
* LCD D5 pin to digital pin 4
* LCD D6 pin to digital pin 3
* LCD D7 pin to digital pin 2
* LCD R/W pin to ground
* LCD VSS pin to ground
* LCD VCC pin to 5V
* 10K resistor:
* ends to +5V and ground
* wiper to LCD VO pin (pin 3)


Library originally added 18 Apr 2008
by David A. Mellis
library modified 5 Jul 2009
by Limor Fried (http://www.ladyada.net)
example added 9 Jul 2009
by Tom Igoe
modified 22 Nov 2010
by Tom Igoe
modified 7 Nov 2016
by Arturo Guadalupi


This example code is in the public domain.


https://docs.arduino.cc/learn/electronics/lcd-displays


*/


// include the library code:
#include <LiquidCrystal.h>


// initialize the library by associating any needed LCD interface pin
// with the arduino pin number it is connected to
const int rs = 2, en = 3, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);


void setup() {
 // set up the LCD's number of columns and rows:
 lcd.begin(16, 2);
 // Print a message to the LCD.
 lcd.print("hello, world!");
}


void loop() {
 // set the cursor to column 0, line 1
 // (note: line 1 is the second row, since counting begins with 0):
 lcd.setCursor(0, 1);
 // print the number of seconds since reset:
 lcd.print(millis() / 1000);
```

![Montage de l'afficheur](IMG_3052.HEIC)


Role acquisition : 

Test 2 :

les octaves sont visible en changeant de note, avec un générateur de fréquence la modulation est visible encore plus clairement avec une octave vraiment visible par note

Test 4 :


Role traitement : 

Objet et société, Usages et public: 

Nous avons choisi de destiner notre visualiseur de spectre principalement aux personnes sourdes ou malentendantes. L'objectif est de rendre les sons visibles grâce à l'afficheur LCD, en indiquant l'octave la plus forte et son niveau sonore.

Cet outil pourrait aussi être utile aux musiciens et aux chanteurs pour observer les différentes fréquences de leur voix ou de leurs instruments. Il permettrait ainsi de mieux comprendre les sons qui nous entourent en les transformant en informations visuelles.

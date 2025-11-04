#include <hcsr04.h>

#define TRIG_PIN 12
#define ECHO_PIN 13

HCSR04 hcsr04(TRIG_PIN, ECHO_PIN, 20, 4000);

// Funkcja do wyświetlania pojedynczej cyfry (0-9) lub wygaszenia (10)
void digit(int number) {
  switch (number) {
    case 0:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, HIGH); // B
      digitalWrite(6, HIGH); // E
      digitalWrite(7, LOW);  // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 1:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, LOW);  // F 
      digitalWrite(5, HIGH); // B
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, LOW);  // G 
      digitalWrite(8, LOW);  // A 
      digitalWrite(9, LOW);  // D 
      break;
    case 2:
      digitalWrite(3, LOW);  // C 
      digitalWrite(4, LOW);  // F 
      digitalWrite(5, HIGH); // B
      digitalWrite(6, HIGH); // E
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 3:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, LOW);  // F 
      digitalWrite(5, HIGH); // B
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 4:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, HIGH); // B
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, HIGH); // G
      digitalWrite(8, LOW);  // A 
      digitalWrite(9, LOW);  // D 
      break;
    case 5:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, LOW);  // B 
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 6:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, LOW);  // B 
      digitalWrite(6, HIGH); // E
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 7:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, LOW);  // F 
      digitalWrite(5, HIGH); // B
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, LOW);  // G 
      digitalWrite(8, HIGH); // A
      digitalWrite(9, LOW);  // D 
      break;
    case 8:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, HIGH); // B
      digitalWrite(6, HIGH); // E
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 9:
      digitalWrite(3, HIGH); // C
      digitalWrite(4, HIGH); // F
      digitalWrite(5, HIGH); // B
      digitalWrite(6, LOW);  // E 
      digitalWrite(7, HIGH); // G
      digitalWrite(8, HIGH); // A
      digitalWrite(9, HIGH); // D
      break;
    case 10: // Wszystkie segmenty wyłączone (wygaszenie wyświetlacza)
      digitalWrite(3, LOW);
      digitalWrite(4, LOW);
      digitalWrite(5, LOW);
      digitalWrite(6, LOW);
      digitalWrite(7, LOW);
      digitalWrite(8, LOW);
      digitalWrite(9, LOW);
      break;
  }
}

// Funkcja do wyświetlania dwucyfrowej liczby (0-99)
void showTwoDigits(int number) {
  int dziesiatki = number / 10;
  int jednosci = number % 10;
  
  // Technika multipleksowania dla wyświetlacza 2-cyfrowego
  for (int i = 0; i < 20; i++) { // Powtórz wielokrotnie dla trwałości obrazu
    // Wyświetl cyfrę dziesiątek na skrajnie lewej pozycji (cyfra 1)
    digitalWrite(10, LOW);   // Włącz skrajnie lewą cyfrę (cyfra 1)
    digitalWrite(11, HIGH);  // Wyłącz drugą cyfrę od lewej (cyfra 2)
    digit(dziesiatki);
    delay(5); // Krótkie opóźnienie dla multipleksowania
    
    // Wyświetl cyfrę jedności na drugiej pozycji od lewej (cyfra 2)
    digitalWrite(10, HIGH);  // Wyłącz skrajnie lewą cyfrę (cyfra 1)
    digitalWrite(11, LOW);   // Włącz drugą cyfrę od lewej (cyfra 2)
    digit(jednosci);
    delay(5); // Krótkie opóźnienie dla multipleksowania
  }
  
  // Wyłącz wszystkie cyfry po wyświetleniu
  digitalWrite(10, HIGH);
  digitalWrite(11, HIGH);
  digit(10); // Wygaś wyświetlacz
}

// Funkcja do wyświetlania jednocyfrowej liczby na skrajnie lewej pozycji
void showSingleDigit(int number) {
  for (int j = 0; j < 30; j++) { // Pokaż cyfrę przez około 300ms
    digitalWrite(10, LOW);  // Włącz skrajnie lewą cyfrę (cyfra 1)
    digitalWrite(11, HIGH); // Wyłącz pozostałe cyfry
    digit(number);
    delay(10);
  }
  digitalWrite(10, HIGH);
  digitalWrite(11, HIGH);
  digit(10); // Wyczyść wyświetlacz
}

void setup() {
  // Inicjalizacja wszystkich pinów segmentów i pinów wyboru cyfry
  for (int i = 3; i <= 9; i++) {
    pinMode(i, OUTPUT);
  }
  pinMode(10, OUTPUT); // Pin wyboru skrajnie lewej cyfry (cyfra 1)
  pinMode(11, OUTPUT); // Pin wyboru drugiej cyfry od lewej (cyfra 2)
  
  // Uruchom komunikację szeregową do wyświetlania odległości
  Serial.begin(9600);
  
  // Część 1: Wyświetl cyfry 0-9 na skrajnie lewej cyfrze
  for (int i = 0; i <= 9; i++) {
    for (int j = 0; j < 30; j++) { // Pokaż każdą cyfrę przez około 300ms
      digitalWrite(10, LOW);  // Włącz skrajnie lewą cyfrę (cyfra 1)
      digitalWrite(11, HIGH); // Wyłącz pozostałe cyfry
      digit(i);
      delay(10);
    }
    digit(10); // Wyczyść wyświetlacz
    delay(300);
  }
  
  // Część 6: Wyświetl sekwencje na dwóch cyfrach
  showTwoDigits(1);  delay(500);
  showTwoDigits(23); delay(500);
  showTwoDigits(34); delay(500);
  showTwoDigits(56); delay(500);
  showTwoDigits(78); delay(500);
  
  // Wyświetl 9 tylko na skrajnie lewej cyfrze
  showSingleDigit(9); delay(500);
  
  // Wyświetl mój numer indeksu 55227
  showTwoDigits(55); delay(500);
  showTwoDigits(22); delay(500);
  
  // Wyświetl 7 tylko na skrajnie lewej cyfrze
  showSingleDigit(7); delay(500);
}

void loop() {
  // Pomiar odległości w centymetrach
  int odleglosc = hcsr04.distanceInMillimeters() / 10;
  if (odleglosc > 99) odleglosc = 99; // Ograniczenie do 99cm dla wyświetlacza dwucyfrowego
  
  // Wyświetlenie odległości na monitorze szeregowym (Zadanie 2)
  Serial.println(odleglosc);
  
  if (odleglosc < 20) {
    // Zadanie 4 - Miganie z częstotliwością 2Hz (co 250ms) gdy obiekt jest zbyt blisko
    showTwoDigits(odleglosc);
    delay(250);
    digit(10);  // Wygaszenie cyfr
    delay(250);
  } else {
    // Zadanie 3/5/6 - Wyświetlanie odległości bez migania
    // Zamiast jednorazowego wyświetlenia i czekania, wykonujemy kilka cykli wyświetlania
    // bez całkowitego wygaszania wyświetlacza między pomiarami
    for (int i = 0; i < 5; i++) {
      int dziesiatki = odleglosc / 10;
      int jednosci = odleglosc % 10;
      
      // Multipleksowanie - 20 cykli dla stabilnego obrazu
      for (int j = 0; j < 20; j++) {
        digitalWrite(10, LOW);   // Włącz skrajnie lewą cyfrę
        digitalWrite(11, HIGH);  // Wyłącz drugą cyfrę
        digit(dziesiatki);
        delay(5);
        
        digitalWrite(10, HIGH);  // Wyłącz skrajnie lewą cyfrę
        digitalWrite(11, LOW);   // Włącz drugą cyfrę
        digit(jednosci);
        delay(5);
      }
    }
    // Dodajemy krótkie opóźnienie dla stabilizacji pomiaru
    delay(100);
  }
}

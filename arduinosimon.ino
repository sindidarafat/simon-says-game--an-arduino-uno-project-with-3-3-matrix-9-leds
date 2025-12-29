/*
 * Purpose: Interactive simon says game! User gets to imitate pattern displayed through
 *          blinking of LEDs. Version with 9 LEDs and 9 buttons.
 */

// LED pin definitions (9 LEDs using digital pins 2-10)
#define LED1 2
#define LED2 3
#define LED3 4
#define LED4 5
#define LED5 6
#define LED6 7
#define LED7 8
#define LED8 9
#define LED9 10

// Button pin definitions (9 buttons: digital pins 11-13 + analog pins A0-A5)
#define pb_button1 11
#define pb_button2 12
#define pb_button3 13
#define pb_button4 A0  // Analog pin as digital
#define pb_button5 A1  // Analog pin as digital
#define pb_button6 A2  // Analog pin as digital
#define pb_button7 A3  // Analog pin as digital
#define pb_button8 A4  // Analog pin as digital
#define pb_button9 A5  // Analog pin as digital

void off(void)
{ // turns off all 9 LEDs
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  digitalWrite(LED4, LOW);
  digitalWrite(LED5, LOW);
  digitalWrite(LED6, LOW);
  digitalWrite(LED7, LOW);
  digitalWrite(LED8, LOW);
  digitalWrite(LED9, LOW);
}

void start_game(void)
{ // turning on all LEDs for 2 secs when game starts
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, HIGH);
  digitalWrite(LED4, HIGH);
  digitalWrite(LED5, HIGH);
  digitalWrite(LED6, HIGH);
  digitalWrite(LED7, HIGH);
  digitalWrite(LED8, HIGH);
  digitalWrite(LED9, HIGH);
  delay(2000);
  off();
  delay(2000);
}

void display_LED(int num)
{ // displaying LED sequence to the user (0-8 for 9 LEDs)
  int led_pin;
  
  // Map number to LED pin
  switch(num) {
    case 0: led_pin = LED1; break;
    case 1: led_pin = LED2; break;
    case 2: led_pin = LED3; break;
    case 3: led_pin = LED4; break;
    case 4: led_pin = LED5; break;
    case 5: led_pin = LED6; break;
    case 6: led_pin = LED7; break;
    case 7: led_pin = LED8; break;
    case 8: led_pin = LED9; break;
    default: return; // Invalid number
  }
  
  digitalWrite(led_pin, HIGH);
  delay(1000);
  digitalWrite(led_pin, LOW);
  delay(1000);
}

int button_press(void)
{ // checking if any of the 9 buttons are pressed
  if (digitalRead(pb_button1) == HIGH || digitalRead(pb_button2) == HIGH || 
      digitalRead(pb_button3) == HIGH || digitalRead(pb_button4) == HIGH ||
      digitalRead(pb_button5) == HIGH || digitalRead(pb_button6) == HIGH ||
      digitalRead(pb_button7) == HIGH || digitalRead(pb_button8) == HIGH ||
      digitalRead(pb_button9) == HIGH)
  {
    return 1; // button pressed
  }
  return 0; // no button pressed
}

int push_button(void)
{
  int user_button = 9;  // default to invalid (9) if timeout
  int overtime = 0;      // verifier that will be one to initiate timeout sequence
  
  if (button_press() == 0)
  { // if user doesn't press button for 10 secs, user loses
    unsigned long startmillis = millis(); // record start time
    while (button_press() == 0 && overtime == 0)
    {
      if (millis() - startmillis > 10000)
      { // comparing time elapsed with the given condition
        user_button = 9; // allocating a number other than 0-8 so that user loses
        overtime = 1;
      }
    }
  }
  
  // Check each button in order
  if (digitalRead(pb_button1) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button1) == HIGH)
    {
      digitalWrite(LED1, HIGH);
    }
    user_button = 0;
  }
  else if (digitalRead(pb_button2) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button2) == HIGH)
    {
      digitalWrite(LED2, HIGH);
    }
    user_button = 1;
  }
  else if (digitalRead(pb_button3) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button3) == HIGH)
    {
      digitalWrite(LED3, HIGH);
    }
    user_button = 2;
  }
  else if (digitalRead(pb_button4) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button4) == HIGH)
    {
      digitalWrite(LED4, HIGH);
    }
    user_button = 3;
  }
  else if (digitalRead(pb_button5) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button5) == HIGH)
    {
      digitalWrite(LED5, HIGH);
    }
    user_button = 4;
  }
  else if (digitalRead(pb_button6) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button6) == HIGH)
    {
      digitalWrite(LED6, HIGH);
    }
    user_button = 5;
  }
  else if (digitalRead(pb_button7) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button7) == HIGH)
    {
      digitalWrite(LED7, HIGH);
    }
    user_button = 6;
  }
  else if (digitalRead(pb_button8) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button8) == HIGH)
    {
      digitalWrite(LED8, HIGH);
    }
    user_button = 7;
  }
  else if (digitalRead(pb_button9) == HIGH && overtime == 0)
  {
    while (digitalRead(pb_button9) == HIGH)
    {
      digitalWrite(LED9, HIGH);
    }
    user_button = 8;
  }
  
  off();
  return user_button; // returns 0-8 for valid button, 9 for timeout/invalid
}

// initialization
void setup()
{
  // Configure all 9 LED pins as OUTPUT
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(LED5, OUTPUT);
  pinMode(LED6, OUTPUT);
  pinMode(LED7, OUTPUT);
  pinMode(LED8, OUTPUT);
  pinMode(LED9, OUTPUT);
  
  // Configure all 9 button pins as INPUT
  pinMode(pb_button1, INPUT);
  pinMode(pb_button2, INPUT);
  pinMode(pb_button3, INPUT);
  pinMode(pb_button4, INPUT);
  pinMode(pb_button5, INPUT);
  pinMode(pb_button6, INPUT);
  pinMode(pb_button7, INPUT);
  pinMode(pb_button8, INPUT);
  pinMode(pb_button9, INPUT);
  
  randomSeed(analogRead(A5)); // to generate random numbers (using analog pin for seed)
}

// main program loop
void loop()
{
  int condition = 0;
  int start = 0;
  int check_array[5]; // 5 random numbers stored in this array (for 5 levels)

  // Generate random sequence (0-8 for 9 LEDs)
  for (int index1 = 0; index1 < 5; index1++)
  {
    check_array[index1] = random(0, 9);
  }

  start_game(); // start game sequence

  while (start < 5 && condition == 0)
  { // loop runs for 5 levels or until user makes mistake

    int level = 0; // level will increment each time until all LEDs blinked in the current level
    while (level <= start && button_press() == 0)
    { // second condition so that user can press button while LED sequence displaying, thus stopping the sequence
      display_LED(check_array[level]); // displayed LED according to number in the list that corresponds to the buttons
      level++;
    }

    int index2 = 0;
    while(index2 <= start && condition == 0)
    {
      int user_array[] = {10, 10, 10, 10, 10}; // array stores user input; dummy values (10) other than 0-8 to ensure user doesn't make mistake each level
      user_array[index2] = push_button(); // button number that user pressed is inserted to the array
      if (check_array[index2] != user_array[index2])
      { // if user_array doesn't match check_array user made a mistake
        condition = 1; // condition 1 so user lost
      }
      index2++;
    }
    delay(1000); // delays 1 sec before while loop continues again
    start++;
  }
  
  // Game over - restart after delay
  delay(2000); // gives user time before next game starts
}


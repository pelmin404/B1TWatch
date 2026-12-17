// firmware is still in development and contains pseudo code until

// on-time in milliseconds after the wake trigger
const int on_duration = 5000;

// column pin state left to right, with true being active and false being in state of animation
bool column[6];

// first and last column pins
int first_c;
int last_c;

// row pins top to bottom
int h; // 17 at default orientation
int m = 16;
int s; // 15 at default orientation

// matrix variables
const int refresh_rate = (30 * 3); // desired refresh rate in Hz multiplied by the amount of rows
unsigned long last_refresh;
int refresh_row; // equal to h at default orientation
int row_value;
int bit = 1; // variable used to check if a bit (column) should be 1 or 0 (on or off)

// animation variables
unsigned long last_ms;
int speed = 100; // time it takes to update the matrix animation step in milliseconds
int current_column;

// brighness control variables
const int photoresistor_pin = 0;
int ambient_light;
int brightness;

// rotary encoder variables
int sw = 18;
int encoder_A = 13;
int encoder_B = 14;

// time variables
int hours;
int minutes;
int seconds;
unsigned long wake_ms;

int direction;

void setup() {
  pinMode(1, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);
  pinMode(17, OUTPUT);
}

void loop() {
  if (wake()) {
    for (int i = 0; i < 6; i++) {
      column[i] = false;
    }
  all_columns(HIGH);
// set matrix orientation
    if (orientation()) {
      direction = 1;
      h = 17;
      s = 15;
      first_c = 1;
      last_c = 6;
    }
    else {
      direction = -1;
      h = 15;
      s = 17;
      first_c = 6;
      last_c = 1;
    }
    refresh_row = h; // starting refresh row assignment

// display time
    wake_ms = millis();

    // set up animation
    last_ms = millis();
    current_column = 0;

    while ((millis() - wake_ms) < on-time) {
      animation();
      display();
    }
  }
}

bool wake() {
// detect specific watch movement to wake the matrix
}

bool orientation() {
// detect accelerometer orientation and apply it to the matrix
}

void animation() {
// matrix action animation
    if (millis() - last_ms >= speed && current_column < 6) {
      column[current_column] = true;
      current_column++;
      last_ms = millis();
  }
}

void all_columns(int state) {
  for (int i = 0; i < 6; i++) {
    digitalWrite(i + 1, state);
  }
}

void display() {
// record RTC time into time variables


// set refresh row
  if (refresh_row == s) refresh_row = h;
  else refresh_row += direction;

  if (refresh_row == h) row_value = hours;
  else if (refresh_row == m) row_value = minutes;
  else if (refresh_row == s) row_value = seconds;

// enable the row and display value in binary
  digitalWrite(refresh_row, HIGH);
  for (int c = first_c; c != last_c + direction; c += direction) {
    if (row_value & bit && column[c - 1]) {
      digitalWrite(c, HIGH);
    }
    bit *= 2;
  }

// erase and disable the row
  for (int c = first_c; c != last_c + direction; c += direction) {
    digitalWrite(c, LOW);
  }
  digitalWrite(refresh_row, LOW);

// reset the bit checked
  bit = 1;
}
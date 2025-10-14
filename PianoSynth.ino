/*  Example changing the gain of a sinewave,
    using Mozzi sonification library.

    Demonstrates the use of a control variable to influence an
    audio signal.

    Circuit: Audio output on digital pin 9 on a Uno or similar, or
    DAC/A14 on Teensy 3.1, or
    check the README or http://sensorium.github.io/Mozzi/

    Mozzi documentation/API
    https://sensorium.github.io/Mozzi/doc/html/index.html

    Mozzi help/discussion/announcements:
    https://groups.google.com/forum/#!forum/mozzi-users

    Copyright 2012-2024 Tim Barrass and the Mozzi Team

    Mozzi is licensed under the GNU Lesser General Public Licence (LGPL) Version 2.1 or later.
*/
#define MOZZI_CONTROL_RATE 128 // quite fast, keeps modulation smooth

#include <Tone.h>
#include <Mozzi.h>
#include <Oscil.h>                // oscillator template
#include <tables/sin2048_int8.h>  // sine table for oscillator

// use: Oscil <table_size, update_rate> oscilName (wavetable), look in .h file of table #included above
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> aSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> bSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> cSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> dSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> eSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> fSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> gSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> hSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> iSin(SIN2048_DATA);
Oscil<SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> jSin(SIN2048_DATA);


// control variable, use the smallest data size you can for anything used in audio
byte gain = 0;
byte gain_b = 0;
byte gain_c = 0;
byte gain_d = 0;
byte gain_e = 0;
byte gain_f = 0;
byte gain_g = 0;
byte gain_h = 0;
byte gain_i = 0;
byte gain_j = 0;





int decay = 4;

// const int BUTTON_PIN = 13;  // set the digital input pin for the button
// const int BUTTON_PIN_B = 12;  // set the digital input pin for the button
// const int BUTTON_PIN_C = 11;  // set the digital input pin for the button
// const int BUTTON_PIN_D = 10;  // set the digital input pin for the button
// const int BUTTON_PIN_E = 7;  // set the digital input pin for the button
// const int BUTTON_PIN_F = 6;  // set the digital input pin for the button
// const int BUTTON_PIN_G = 5;  // set the digital input pin for the button
// const int BUTTON_PIN_H = 4;  // set the digital input pin for the button
// const int BUTTON_PIN_I = 3;  // set the digital input pin for the button
// const int BUTTON_PIN_J = 2;  // set the digital input pin for the button

const int BUTTON_PIN = 12;    // set the digital input pin for the button
const int BUTTON_PIN_B = 11;  // set the digital input pin for the button
const int BUTTON_PIN_C = 10;  // set the digital input pin for the button
const int BUTTON_PIN_D = 8;   // set the digital input pin for the button
const int BUTTON_PIN_E = 7;   // set the digital input pin for the button
const int BUTTON_PIN_F = 6;   // set the digital input pin for the button
const int BUTTON_PIN_G = 5;   // set the digital input pin for the button
const int BUTTON_PIN_H = 4;   // set the digital input pin for the button
const int BUTTON_PIN_I = 3;   // set the digital input pin for the button
const int BUTTON_PIN_J = 2;   // set the digital input pin for the button

const int POT = A0;

const int LED0 = 13;
const int LED1 = A1;
const int LED2 = A2;
const int LED3 = A3;

char button_state, previous_button_state;      // variable for reading the pushbutton status
char button_state_b, previous_button_state_b;  // variable for reading the pushbutton status
char button_state_c, previous_button_state_c;  // variable for reading the pushbutton status
char button_state_d, previous_button_state_d;  // variable for reading the pushbutton status
char button_state_e, previous_button_state_e;  // variable for reading the pushbutton status
char button_state_f, previous_button_state_f;  // variable for reading the pushbutton status
char button_state_g, previous_button_state_g;  // variable for reading the pushbutton status
char button_state_h, previous_button_state_h;  // variable for reading the pushbutton status
char button_state_i, previous_button_state_i;  // variable for reading the pushbutton status
char button_state_j, previous_button_state_j;  // variable for reading the pushbutton status



int current_scale = 2;
int lastCount = 0;

int scales[7][10] = {
  { NOTE_A3, NOTE_B3, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5 },     // c major
  { NOTE_B3, NOTE_CS4, NOTE_D4, NOTE_E4, NOTE_FS4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_CS5, NOTE_D5 },  // D major
  { NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_AS4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5 },    // f major
  { NOTE_E4, NOTE_FS4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5, NOTE_FS5, NOTE_G5 },   // G major
  { NOTE_F3, NOTE_G3, NOTE_A3, NOTE_B3, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4 },     // A Minor
  { NOTE_C4, NOTE_D4, NOTE_E4, NOTE_FS4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5, NOTE_D5, NOTE_E5 },    // E Minor
  { NOTE_G3, NOTE_A3, NOTE_B3, NOTE_CS4, NOTE_D4, NOTE_E4, NOTE_FS4, NOTE_G4, NOTE_A4, NOTE_B4 },   // B Minor
};
String scaleNames[7] = { "C Major", "D Major", "F Major", "G Major", "A Minor", "E Minor", "B Minor" };

void setup() {
  startMozzi();  // start with default control rate of 64
  Serial.begin(9600);
  selectScale();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN_B, INPUT_PULLUP);
  pinMode(BUTTON_PIN_C, INPUT_PULLUP);
  pinMode(BUTTON_PIN_D, INPUT_PULLUP);
  pinMode(BUTTON_PIN_E, INPUT_PULLUP);
  pinMode(BUTTON_PIN_F, INPUT_PULLUP);
  pinMode(BUTTON_PIN_G, INPUT_PULLUP);
  pinMode(BUTTON_PIN_H, INPUT_PULLUP);
  pinMode(BUTTON_PIN_I, INPUT_PULLUP);
  pinMode(BUTTON_PIN_J, INPUT_PULLUP);

  pinMode(LED0, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  // turn LED0 on 
  digitalWrite(LED0, HIGH);
}

void selectScale() {
  String currentScaleName = scaleNames[current_scale];
  Serial.println("Current Scale: " + currentScaleName);

  aSin.setFreq(scales[current_scale][0]);  // set the frequency
  bSin.setFreq(scales[current_scale][1]);
  cSin.setFreq(scales[current_scale][2]);
  dSin.setFreq(scales[current_scale][3]);
  eSin.setFreq(scales[current_scale][4]);
  fSin.setFreq(scales[current_scale][5]);
  gSin.setFreq(scales[current_scale][6]);
  hSin.setFreq(scales[current_scale][7]);
  iSin.setFreq(scales[current_scale][8]);
  jSin.setFreq(scales[current_scale][9]);
}


void lightLED(int count) {
  if(count != lastCount) {
    lastCount = count;

    Serial.print(count);
    Serial.println(" total buttons pressed");

    if(count < 1) {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);     
    } else if( count == 1) {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);     
    } else if( count == 2) {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, LOW);     
    } else {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, HIGH);     
    }

  } 
}

void checkButtons() {
  // read the state of the pushbutton value:
  button_state = digitalRead(BUTTON_PIN);
  button_state_b = digitalRead(BUTTON_PIN_B);
  button_state_c = digitalRead(BUTTON_PIN_C);
  button_state_d = digitalRead(BUTTON_PIN_D);
  button_state_e = digitalRead(BUTTON_PIN_E);
  button_state_f = digitalRead(BUTTON_PIN_F);
  button_state_g = digitalRead(BUTTON_PIN_G);
  button_state_h = digitalRead(BUTTON_PIN_H);
  button_state_i = digitalRead(BUTTON_PIN_I);
  button_state_j = digitalRead(BUTTON_PIN_J);


  // has the button state changed?
  if (button_state != previous_button_state) {
    // if the latest change was a press, pitch up, else pitch down
    if (button_state == HIGH) {
      gain = 255;
    }
  }

  if (button_state_b != previous_button_state_b) {
    if (button_state_b == HIGH) {
      gain_b = 255;
    }
  }

  if (button_state_c != previous_button_state_c) {
    if (button_state_c == HIGH) {
      gain_c = 255;
    }
  }

  if (button_state_d != previous_button_state_d) {
    if (button_state_d == HIGH) {
      gain_d = 255;
    }
  }

  if (button_state_e != previous_button_state_e) {
    if (button_state_e == HIGH) {
      gain_e = 255;
    }
  }

  if (button_state_f != previous_button_state_f) {
    if (button_state_f == HIGH) {
      gain_f = 255;
    }
  }
  if (button_state_g != previous_button_state_g) {
    if (button_state_g == HIGH) {
      gain_g = 255;
    }
  }
  if (button_state_h != previous_button_state_h) {
    if (button_state_h == HIGH) {
      gain_h = 255;
    }
  }
  if (button_state_i != previous_button_state_i) {
    if (button_state_i == HIGH) {
      gain_i = 255;
    }
  }

  if (button_state_j != previous_button_state_j) {
    if (button_state_j == HIGH) {
      gain_j = 255;
    }
  }


  previous_button_state = button_state;
  previous_button_state_b = button_state_b;
  previous_button_state_c = button_state_c;
  previous_button_state_d = button_state_d;
  previous_button_state_e = button_state_e;
  previous_button_state_f = button_state_f;
  previous_button_state_g = button_state_g;
  previous_button_state_h = button_state_h;
  previous_button_state_i = button_state_i;
  previous_button_state_j = button_state_j;

}


void updateControl() {
  checkButtons();

  // int decayReading = analogRead(POT);
  // decay = map(decayReading, 0, 1024, 1, 10);

  int scaleMap = map(analogRead(POT), 0, 1024, 0, 7);
  if (scaleMap != current_scale) {
    current_scale = scaleMap;
    selectScale();
  }

  int bcount = 0;

  // as byte, this will automatically roll around to 255 when it passes 0
  if (gain >= decay) {
    gain = gain - decay;
    bcount++;
  } else {
    gain = 0;
  }

  if (gain_b >= decay) {
    gain_b = gain_b - decay;
    bcount++;
  } else {
    gain_b = 0;
  }

  if (gain_c >= decay) {
    gain_c = gain_c - decay;
    bcount++;
  } else {
    gain_c = 0;
  }

  if (gain_d >= decay) {
    gain_d = gain_d - decay;
    bcount++;
  } else {
    gain_d = 0;
  }

  if (gain_e >= decay) {
    gain_e = gain_e - decay;
    bcount++;
  } else {
    gain_e = 0;
  }

  if (gain_f >= decay) {
    gain_f = gain_f - decay;
    bcount++;
  } else {
    gain_f = 0;
  }

  if (gain_g >= decay) {
    gain_g = gain_g - decay;
    bcount++;
  } else {
    gain_g = 0;
  }

  if (gain_h >= decay) {
    gain_h = gain_h - decay;
    bcount++;
  } else {
    gain_h = 0;
  }

  if (gain_i >= decay) {
    gain_i = gain_i - decay;
    bcount++;
  } else {
    gain_i = 0;
  }

  if (gain_j >= decay) {
    gain_j = gain_j - decay;
    bcount++;
  } else {
    gain_j = 0;
  }

  lightLED(bcount);
}


AudioOutput updateAudio() {
  long asig = 0;

  

  if (gain > 0) asig += aSin.next() * gain;
  if (gain_b > 0) asig += bSin.next() * gain_b;
  if (gain_c > 0) asig += cSin.next() * gain_c;
  if (gain_d > 0) asig += dSin.next() * gain_d;
  if (gain_e > 0) asig += eSin.next() * gain_e;
  if (gain_f > 0) asig += fSin.next() * gain_f;
  if (gain_g > 0) asig += gSin.next() * gain_g;
  if (gain_h > 0) asig += hSin.next() * gain_h;
  if (gain_i > 0) asig += iSin.next() * gain_i;
  if (gain_j > 0) asig += jSin.next() * gain_j;



  // aSin.next()*gain +
  // bSin.next()*gain_b +
  // cSin.next()*gain_c +
  // dSin.next()*gain_d +
  // eSin.next()*gain_e +
  // fSin.next()*gain_f +
  // gSin.next()*gain_g +
  // hSin.next()*gain_h;

  return MonoOutput::fromAlmostNBit(17, asig).clip();
}


void loop() {
  audioHook();  // required here
}

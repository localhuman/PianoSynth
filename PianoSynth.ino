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

// control variable, use the smallest data size you can for anything used in audio
byte gain = 0;
byte gain_b = 0;
byte gain_c = 0;
byte gain_d = 0;


int decay = 3;

const int BUTTON_PIN = 2;    // set the digital input pin for the button
const int BUTTON_PIN_B = 3;  // set the digital input pin for the button
const int BUTTON_PIN_C = 4;  // set the digital input pin for the button
const int BUTTON_PIN_D = 5;   // set the digital input pin for the button

const int LED0 = 6;
const int LED1 = 7;
const int LED2 = 8;
const int LED3 = 10;
const int LED4 = 11;

const int POT = A1;

char button_state, previous_button_state;      // variable for reading the pushbutton status
char button_state_b, previous_button_state_b;  // variable for reading the pushbutton status
char button_state_c, previous_button_state_c;  // variable for reading the pushbutton status
char button_state_d, previous_button_state_d;  // variable for reading the pushbutton status


int current_scale = 0;
int lastCount = 0;

int scales[6][4] = {
  { NOTE_C4,  NOTE_E4, NOTE_G4, NOTE_C5 },     // c major
  { NOTE_D4, NOTE_G4, NOTE_B4, NOTE_D5},   // g major
  { NOTE_C4, NOTE_F4, NOTE_A4, NOTE_C5 },   // F major
  { NOTE_A3, NOTE_C4, NOTE_E4, NOTE_A4 },   // A Minor
  { NOTE_D4, NOTE_F4, NOTE_A4, NOTE_D5 },   // D Minor
  { NOTE_C4,NOTE_E4, NOTE_G4, NOTE_B4 },  // c major seventh


};
String scaleNames[6] = { "C Major", "C Major Seventh", "G Major", "F Major", "A Minor", "D Minor"};

void setup() {
  //Serial.begin(9600);
  selectScale();
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN_B, INPUT_PULLUP);
  pinMode(BUTTON_PIN_C, INPUT_PULLUP);
  pinMode(BUTTON_PIN_D, INPUT_PULLUP);

  pinMode(LED0, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  digitalWrite(LED0, HIGH);
  delay(1000);
  startMozzi();  // start with default control rate of 64

}

void selectScale() {
  String currentScaleName = scaleNames[current_scale];
  //Serial.println("Current Scale: " + currentScaleName);

  aSin.setFreq(scales[current_scale][0]);  // set the frequency
  bSin.setFreq(scales[current_scale][1]);
  cSin.setFreq(scales[current_scale][2]);
  dSin.setFreq(scales[current_scale][3]);
}



void checkButtons() {
  // read the state of the pushbutton value:
  button_state = digitalRead(BUTTON_PIN);
  button_state_b = digitalRead(BUTTON_PIN_B);
  button_state_c = digitalRead(BUTTON_PIN_C);
  button_state_d = digitalRead(BUTTON_PIN_D);


  // has the button state changed?
  if (button_state != previous_button_state) {
    // if the latest change was a press, pitch up, else pitch down
    if (button_state == LOW) {
      gain = 255;
    }
  }

  if (button_state_b != previous_button_state_b) {
    if (button_state_b == LOW) {
      gain_b = 255;
    }
  }

  if (button_state_c != previous_button_state_c) {
    if (button_state_c == LOW) {
      gain_c = 255;
    }
  }

  if (button_state_d != previous_button_state_d) {
    if (button_state_d == LOW) {
      gain_d = 255;
    }
  }


  previous_button_state = button_state;
  previous_button_state_b = button_state_b;
  previous_button_state_c = button_state_c;
  previous_button_state_d = button_state_d;


}


void updateControl() {
  checkButtons();

  // int decayReading = analogRead(POT);
  // decay = map(decayReading, 0, 1024, 1, 10);

  int scaleMap = map(analogRead(POT), 0, 1024, 0, 6);
  if (scaleMap != current_scale) {
    current_scale = scaleMap;
    selectScale();
  }

  // as byte, this will automatically roll around to 255 when it passes 0
  if (gain >= decay) {
    if(button_state != LOW) gain = gain - decay;
  } else {
    gain = 0;
  }

  if (gain_b >= decay) {
    if(button_state_b != LOW) gain_b = gain_b - decay;
  } else {
    gain_b = 0;
  }

  if (gain_c >= decay) {
    if(button_state_c != LOW) gain_c = gain_c - decay;
  } else {
    gain_c = 0;
  }

  if (gain_d >= decay) {
    if(button_state_d != LOW) gain_d = gain_d - decay;
  } else {
    gain_d = 0;
  }

  if(gain > 0 ) digitalWrite(LED1, HIGH);
  else digitalWrite(LED1, LOW);
  if(gain_b > 0 ) digitalWrite(LED2, HIGH);
  else digitalWrite(LED2, LOW);
  if(gain_c > 0 ) digitalWrite(LED3, HIGH);
  else digitalWrite(LED3, LOW);
  if(gain_d > 0 ) digitalWrite(LED4, HIGH);
  else digitalWrite(LED4, LOW);

}


AudioOutput updateAudio() {
  long asig = 0;

  if (gain > 0) asig += aSin.next() * gain;
  if (gain_b > 0) asig += bSin.next() * gain_b;
  if (gain_c > 0) asig += cSin.next() * gain_c;
  if (gain_d > 0) asig += dSin.next() * gain_d;

  return MonoOutput::fromAlmostNBit(17, asig).clip();
}


void loop() {
  audioHook();  // required here
}

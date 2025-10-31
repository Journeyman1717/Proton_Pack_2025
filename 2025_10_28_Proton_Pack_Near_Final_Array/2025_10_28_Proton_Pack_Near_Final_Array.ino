// Trying to create a class of objects within the Adafruit class so each pack and Wand LED object can be controlled individually.
// This file now contains all of the new Stream Segment Elements.
// The Pack Segment has been renamed to stream segment
// ---------------------------------------------------------------------------------------------------------------------------------

// ********************************************************************************
// -------------------------------- LED Parameters --------------------------------
// ********************************************************************************
#include <Adafruit_NeoPixel.h>  // Add the NeoPixel Library.
#include "StringSegment.h"      // include file is in quotes becasue the file the program is looking for is in the file.

// These are for the Pack LED String
#define PACK_LED_PIN 2     // The pin that the LED data line is connected too.
#define PACK_LED_COUNT 48  // The number of LED's on the pack (not cyclotron)

// These are for the Wand LED String
#define WAND_LED_PIN 3     // the pin that the LED data line is connected too.
#define WAND_LED_COUNT 19  // the number of LEDs on the wand

// These are for the Cyclotron LED String
#define CYC_LED_PIN 10    // the pin that the LED data line is connected too.
#define CYC_LED_COUNT 50  // the number of LEDs on the cyclotron

// ***************************************************************************
// -------------------------------- Pack LEDS --------------------------------
// ***************************************************************************
// PowerCell LEDs
byte powercellPosition = 0;
int powercellUpdateInterval;  // the time delay between animation updates in milliseconds
byte powercellLEDStart = 23;  // The position of the first LED of the powercell
byte powercellLEDCount = 16;  // The number of LEDs in the powercell
// HGA LEDs
int hgaUpdateInterval;  // the time delay between animation updates in milliseconds
byte hgaLEDStart = 0;   // The position of the first LED of the HGA
byte hgaLEDCount = 7;   // The number of LEDS in the HGA
// Booster Tube LEDs
int boostertubeUpdateInterval;  // the time delay between animation updates in milliseconds
byte boostertubeLEDStart = 7;   // The position of the first LED of the boostertube
byte boostertubeLEDCount = 16;  //The number of LEDS in the boostertube
//N Filter
int nfilterUpdateInterval;  // the time delay between animation updates in milliseconds
byte nfilterLEDStart = 39;  // The position of the first LED of the nfilter
byte nfilterLEDCount = 9;   // The number of LEDS in the nfilter

// ***************************************************************************
// -------------------------------- Wand LEDs --------------------------------
// ***************************************************************************
// White Top LED
int whiteLEDTopUpdateInterval;  // the time delay between animation updates in milliseconds
byte whiteLEDTopStart = 0;      // The position of the first LED of the White Top LED
byte whiteLEDTopCount = 1;      // The number of LEDS in the White Top LED
// Theme LED
int themeLEDUpdateInterval;  // the time delay between animation updates in milliseconds
byte themeLEDStart = 1;      // The position of the first LED of the Theme LED
byte themeLEDCount = 1;      // The number of LEDS in the Theme LED
// Vent LEDs
int ventLEDUpdateInterval;  // the time delay between animation updates in milliseconds
byte ventLEDStart = 2;      // The position of the first LED of the Wand Vent
byte ventLEDCount = 7;      // // The number of LEDS in the Wand Vent
// Orange Hat LED
int orangeHatLEDUpdateInterval;  // the time delay between animation updates in milliseconds
byte orangeHatLEDStart = 9;      // The position of the first LED of the Orange Hat LED
byte orangeHatLEDCount = 1;      // The number of LEDS in the Orange Hat LED
// White Bottom LED
int whiteLEDBottomUpdateInterval;  // the time delay between animation updates in milliseconds
byte whiteLEDBottomStart = 10;     // The position of the first LED of the White Top LED
byte whiteLEDBottomCount = 1;      // The number of LEDS in the White Top LED
// Slo Blo LED
int slobloLEDUpdateInterval;  // the time delay between animation updates in milliseconds
byte slobloLEDStart = 11;     // The position of the first LED of the SloBlo LED
byte slobloLEDCount = 1;      // The number of LEDS in the SloBlo LED
// Fire LEDs
int fireLEDUpdateInterval;  // the time delay between animation updates in milliseconds
byte fireLEDStart = 12;     // The position of the first LED of the Firing Tube
byte fireLEDCount = 7;      // The number of LEDS in the Firing Tube

// ********************************************************************************
// -------------------------------- Cyclotron LEDs --------------------------------
// ********************************************************************************
byte cycPosition = 0;
int cyclotronUpdateInterval;  // the time delay between animation updates in milliseconds
byte cyclotronLEDStart = 0;   // The position of the first LED of the Cyclotron
byte cyclotronLEDCount = 50;  // The number of LEDS in the Cyclotron

// Timing veriable used for many items
unsigned long currentMillis;            // Current running time in milliseconds
int stateChangeInternval = 500;         // Used to delay the state change from Booting to running to allow the DF player to start playing the start up sound
unsigned long statePreviousMillis = 0;  //
unsigned long firingMillis = 0;         // This is to track the duration of firing
unsigned long ventingMillis = 0;
int warningMillis = 10000;        // Duration of firing before warning
float fastWarningMillis = 15000;  // Duration of firing before fast warning / venting required
int ventInterval = 5000;          // How long is the venting sequence

int cyclotronUpdateAfterlife = 20;
int cyclotronUpdateAfterlifeBooting = 20;
int cyclotronUpdateMovie = 112;
int cyclotronUpdateMovieBooting = 112;
int cyclotronUpdateStasis = 20;
int cyclotronUpdateSlime = 112;
int cyclotronUpdateMeson = 20;
int cyclotronUpdateWhite = 112;
int cyclotronUpdateRainbow = 112;
int cyclotronUpdateChristmas = 112;
int cyclotronUpdateVenting = 30;

int powercellUpdateAfterlife = 75;
int powercellUpdateAfterlifeBooting = 75;
int powercellUpdateMovie = 75;
int powercellUpdateMovieBooting = 75;
int powercellUpdateStasis = 75;
int powercellUpdateSlime = 75;
int powercellUpdateMeson = 75;
int powercellUpdateWhite = 75;
int powercellUpdateRainbow = 75;
int powercellUpdateChristmas = 75;

int hgaUpdateAfterlife = 300;
int hgaUpdateAfterlifeBooting = 300;
int hgaUpdateMovie = 300;
int hgaUpdateMovieBooting = 300;
int hgaUpdateStasis = 50;
int hgaUpdateSlime = 40;
int hgaUpdateMeson = 300;
int hgaUpdateWhite = 300;
int hgaUpdateRainbow = 300;
int hgaUpdateChristmas = 300;

// *****************************************************************************************
// -------------------------------- LED Classed and Objects --------------------------------
// *****************************************************************************************

// Create a parent class object for all of the Pack LEDs
Adafruit_NeoPixel packLEDS(PACK_LED_COUNT, PACK_LED_PIN, NEO_GRBW + NEO_KHZ800);  // creating the pack object in the Adafruit_NeoPixel class
// The StringSegment is a class created within the packLEDS object.
StringSegment powercell(packLEDS, powercellLEDStart, powercellLEDCount);        // Create an object within the StringSegment Class for the powercell
StringSegment hga(packLEDS, hgaLEDStart, hgaLEDCount);                          // create an object within the StringSegment Class for the hga
StringSegment boostertube(packLEDS, boostertubeLEDStart, boostertubeLEDCount);  // create an object within the StringSegment Class for the bootstertube
StringSegment nfilter(packLEDS, nfilterLEDStart, nfilterLEDCount);              // create an object within the StringSegment Class for the nfilter
// Create a parent class object for all of the Wand LEDs

Adafruit_NeoPixel wandLEDS(WAND_LED_COUNT, WAND_LED_PIN, NEO_GRBW + NEO_KHZ800);  // creating the wand object in the Adafruit_NeoPixel class
// The StringSegment is a class created within the wandLEDS object
// These objects are created under the string segment and allow for individual control.
StringSegment whiteledtop(wandLEDS, whiteLEDTopStart, whiteLEDTopCount);           // Create an object within the StringSegment Class for the whiteledtop
StringSegment themeled(wandLEDS, themeLEDStart, themeLEDCount);                    // Create an object within the StringSegment Class for the themeled
StringSegment ventled(wandLEDS, ventLEDStart, ventLEDCount);                       // Create an object within the StringSegment Class for the ventled
StringSegment orangehatled(wandLEDS, orangeHatLEDStart, orangeHatLEDCount);        // Create an object within the StringSegment Class for the orangehatled
StringSegment whiteledbottom(wandLEDS, whiteLEDBottomStart, whiteLEDBottomCount);  // Create an object within the StringSegment Class for the whiteledbottom
StringSegment slobloled(wandLEDS, slobloLEDStart, slobloLEDCount);                 // Create an object within the StringSegment Class for the slobloled
StringSegment fireled(wandLEDS, fireLEDStart, fireLEDCount);                       // Create an object within the StringSegment Class for the fireled
// Create a parent class object for the Cyclotron

Adafruit_NeoPixel cycLEDS(CYC_LED_COUNT, CYC_LED_PIN, NEO_GRB + NEO_KHZ800);  // creating the cycLEDS object in the Adafruit_NeoPixel class
// The StringSegment is a class created within the cycLEDS object
StringSegment cyclotron(cycLEDS, cyclotronLEDStart, cyclotronLEDCount);  //Create an object within the StringSegment Class for the cyclotron

// ***************************************************************************************
// -------------------------------- Input and Output PINS --------------------------------
// ***************************************************************************************

const byte STARTWAND_SWITCH = 5;  // High is on and Low is off, bottom face swtich
const byte STARTPACK_SWITCH = 8;  // High is on and Low is off, Activate switch
const byte MUSIC_SWITCH = 7;      // High is on and Low is off, top face swtich
const byte FIRE_BUTTON = 4;       // High is on and Low is off, Intensify button
const byte FIRE_BUTTON2 = 6;      // High is on and Low is off, front fire button
const byte VENTING = 9;           // High is on and Low is off, relay to turn on the vent fans and smoke machine, low == on
const byte ISPLAYING_OUT = 13;    // High is on and Low is off, input from the DF Player to determine if it is currently playing something

// **************************************************************************************************************
// -------------------------------- Veriables to track Input and Output Switches --------------------------------
// **************************************************************************************************************

bool startpack = false;         // veriable to store the start pack switch posotion
bool startwand = false;         // veriable to store the start wand switch position
bool packidle = false;          // I dont think this is used
bool musicmode = false;         // veriable to stpre the music mode switch position
bool musicmodestart = false;    // I think this puts the pack into music mode, so music keeps playing after the switch is turned off
bool fire = false;              // The regular fire button, Intensify
bool fireButtonState = false;   //???
bool fire2 = false;             // The alternate fire button, front near the Orange Hat LED
bool fire2ButtonState = false;  //???

// ******************************************************************************
// -------------------------------- Setup States --------------------------------
// ******************************************************************************

enum PackState { OFF,
                 BOOTING,
                 RUNNING,
                 POWERDOWN };
enum PackState STATUS;

enum WandState { WANDOFF,
                 ON,
                 ON_PACK };
enum WandState WANDSTATUS;

enum WandSLEDState { ALLOFF,
                     WANDONLY,
                     NORMAL,
                     FIRING,
                     WARNING,
                     FASTWARNING,
                     VENTSTATE,
                     STREAMCROSS };
enum WandSLEDState WANDLEDSTATUS;

enum PackTheme { AFTERLIFE,  // the default theme is Afterlife
                 MOVIE,
                 STASIS,
                 SLIME,
                 MESON,
                 WHITE,
                 RAINBOW,
                 CHRISTMAS };
enum PackTheme THEME;

byte currentTheme = 0;  // these are used to track the Theme and detect when it has changed.
byte newTheme = 0;

// ********************************************************************************************************
// -------------------------------- Veriables to track Pack and Wand state --------------------------------
// ********************************************************************************************************

bool PowerOff = true;
bool PowerBooted = false;
bool IsFiring = false;
bool shouldWarn = false;
bool shuttingDown = false;
bool warning = false;
bool venting = false;
bool shouldVent = false;
bool IsPlaying = false;

// *************************************************************************************
// -------------------------------- Theme Selector Dial --------------------------------
// *************************************************************************************

#define DATA_PIN A1   //Pin connected to serial data output
#define CLOCK_PIN A2  //Pin connected to clock input (CLK)
#define LATCH_PIN A3  // Pin connected to the Latch
byte dialVar = 0;     // 00000000
byte currentDialValue = 1;
byte newDialValue = 1;

// *******************************************************************************
// -------------------------------- Wand Bargraph --------------------------------
// *******************************************************************************

#include <BGSequence.h>
BGSequence BarGraph;
enum BarGraphSequences { START,
                         ACTIVE,
                         FIRE1,
                         FIRE2,
                         BGVENT };
BarGraphSequences BGMODE;
// the veriables for the I/O pins are hard coded deeper into the code and I do not know where to change them
// i do not need to change them

// ***************************************************************************
// -------------------------------- DF Player --------------------------------
// ***************************************************************************

#include <DFPlayerMini_Fast.h>
#include <SoftwareSerial.h>

SoftwareSerial mySoftwareSerial(12, 11);  // RX, TX (was 11, 12)
DFPlayerMini_Fast myDFPlayer;

// Audio Tracks - Note DFPlayer is sensitive to file order
byte StartupTrack = 1;
byte AfterlifeStartup = 37;       // Added for afterlife startup track.
byte AfterlifeStartupShort = 38;  // Added for Afterlidfe statup after venting
byte ThemeSWTrack = 3;
byte SlimeSWTrack = 32;
byte MesonSWTrack = 31;
byte ChristmasSWTrack = 26;

byte FireMovie = 11;
byte FireCrossStreams = 12;
byte FireStasis = 13;  // Not referenced, has become FireAfterlife
byte FireSlime = 14;
byte FireMeson = 15;
byte FireChristmas = 21;
byte FireAfterlife = 34;

byte MovieTail = 4;
byte StasisTail = 22;  // Not referenced, new reference for AfterlifeTail
byte SlimeTail = 23;
byte MesonTail = 24;
byte ChristmasTail = 25;
byte AfterlifeTail = 36;

byte shutdownTrack = 10;
byte IdleMovieLoopVolume = 5;  // Not referenced
byte IdleMovieLoop = 2;
byte IdleSlimeStart = 27;
byte IdleSlimeLoop = 28;
byte IdleMesonStart = 29;
byte IdleMesonLoop = 30;
byte IdleAfterlifeLoop = 35;

byte clickTrack = 8;
byte chargeTrack = 7;
byte ventTrack = 9;
byte SlimeRefillTrack = 33;

byte warnMovie = 16;
byte warnStasis = 17;  // Not referenced
byte warnSlime = 18;
byte warnMeson = 19;
byte warnCrossStreams = 20;
byte warnAfterlife = 16;  // Same file as WarnMovie

byte currenttrack = 1;


// -------------------------------- Setup Function --------------------------------
void setup() {

  // Set pin modes Input or output and inital settings.
  pinMode(STARTWAND_SWITCH, INPUT);
  //digitalWrite(STARTWAND_SWITCH, HIGH); // Do I need this?
  pinMode(STARTPACK_SWITCH, INPUT);
  //digitalWrite(STARTPACK_SWITCH, HIGH); // Do I need this?
  pinMode(MUSIC_SWITCH, INPUT);
  //digitalWrite(MUSIC_SWITCH, HIGH); // Do I need this?
  pinMode(FIRE_BUTTON, INPUT);
  //digitalWrite(FIRE_BUTTON, HIGH); // Do I need this?
  pinMode(FIRE_BUTTON2, INPUT);
  //digitalWrite(FIRE_BUTTON2, HIGH); // Do I need this?
  pinMode(VENTING, OUTPUT);       // Venting = Smoke Machine and Fans
  digitalWrite(VENTING, HIGH);    // ensure that the venting fans and smoke are off (High = OFF, Low = ON)
  pinMode(ISPLAYING_OUT, INPUT);  // This is to know if the DF player is currently playing a track

  currentMillis = 0;  // Need to be able to measure the time difference to determine when to update.

  // Set the timing veriable values for the lighting animations, these will probably not be required
  powercellUpdateInterval = 125;  // the number of milliseconds inbetween updates
  hgaUpdateInterval = 250;
  boostertubeUpdateInterval = 50;
  nfilterUpdateInterval = 50;
  cyclotronUpdateInterval = 20;  // For afterlife 20 - 25 is good for firing, this can go down to 10 ms

  // -------------------------------- Start the LED String Lights --------------------------------
  packLEDS.begin();    // INITIALIZE NeoPixel strip object (REQUIRED)
  packLEDS.show();     // Turn OFF all pixels ASAP
  wandLEDS.begin();    // INITIALIZE NeoPixel strip object (REQUIRED)
  wandLEDS.show();     // Turn OFF all pixels ASAP
  cycLEDS.begin();     // INITIALIZE NeoPixel strip object (REQUIRED)
  cycLEDS.show();      // Turn OFF all pixels ASAP
  Serial.begin(9600);  // for debugging
  //nfilter.red();       // for debugging
  //hga.red();           // for debugging
  //boostertube.red();   // for debugging

  // -------------------------------- Set the pin modes for the Selector Dial Shift Register --------------------------------
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(DATA_PIN, INPUT);

  // -------------------------------- Wand Bargraph --------------------------------
  BarGraph.BGSeq();  // Start the Bargraph

  // -------------------------------- DF Player Setup --------------------------------
  mySoftwareSerial.begin(9600);        // Setup serial communication parameters
  myDFPlayer.begin(mySoftwareSerial);  // Setup serial communication with the DF Player
  myDFPlayer.normalMode();
  myDFPlayer.startDAC();
  myDFPlayer.volume(30);
  myDFPlayer.stop();
  myDFPlayer.stopRepeat();
  DetermineTheme();
  delay(500);
}



void loop() {
  // Get the current time in milliseconds
  currentMillis = millis();  // Get the current time in milliseconds.

  // Read the input switches and set the input veriables
  startwand = digitalRead(STARTWAND_SWITCH);
  startpack = digitalRead(STARTPACK_SWITCH);
  musicmode = digitalRead(MUSIC_SWITCH);
  fire = digitalRead(FIRE_BUTTON);
  fire2 = digitalRead(FIRE_BUTTON2);
  IsPlaying = digitalRead(ISPLAYING_OUT);


  // maybe add an if statment around this for the music mode switch to be on?
  // Get the Theme from the dial
  // add an if statement to check the music mode switch state???

  // -------------------------------- Booting --------------------------------
  if (STATUS == OFF) {  // If the pack is off
    packbooting();      // Check the Pack Booting fucntion to see if the pack should be turned on.
                        // Serial.println(myDFPlayer.numSdTracks());
  }

  // -------------------------------- Main State Loop (depends on pack STATUS) --------------------------------
  // Do i need to check to see if the pack is in firing mode?

  switch (STATUS) {
    case OFF:                       // The Pack is off waiting to be turned back on
      powercell.ledsreset();        // reset the LED veriables
      hga.ledsreset();              // reset the LED veriables
      cyclotron.ledsreset();        // reset the LED veriables
      packLEDS.clear();             // turn off Pack LEDS.
      cycLEDS.clear();              // turn off cyclotron LEDS
      digitalWrite(VENTING, HIGH);  // Turn off the relays for fans and smoke machine
      powercellPosition = powercellLEDStart;
      //wandLEDS.clear();  // do not turn off wand LEDS. That is in the Wand Logic??.0

      break;

    case BOOTING:  // Booting the Proton Pack
      // Bargraph Start is in the Wand LEDs area
      // Wand LEDS Start is int he Wand LEDs Area
      switch (THEME) {
        case AFTERLIFE:
          powercell.powercellBootingNormal(currentMillis, powercellUpdateInterval);                          // Start / update the PowerCell booting animation
          cycPosition = cyclotron.cycAfterlifeBooting(currentMillis, cyclotronUpdateInterval, cycPosition);  // Start / update the Cyclotron booting animation
          hga.white_booting(currentMillis, hgaUpdateInterval);                                               // Start / update the HGA booting animation
          //Serial.println(cycPosition);
          break;
        default:
          powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  // Start up sound is very short. so use the normal animation
          cycPosition = cyclotron.cycMovie(currentMillis, cyclotronUpdateInterval, cycPosition);                   // Start / update the Cyclotron booting animation
          break;
      }
      // depending on the theme
      // Play the Booting sound

      if (currentMillis - statePreviousMillis > stateChangeInternval) {
        if (IsPlaying == HIGH) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
          // Booting is complete, set the pack to Running Mode
          STATUS = RUNNING;
          statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          Serial.println("RUNNING!");
          powercell.off();
          powercell.ledsreset();
          powercellPosition = powercellLEDStart;




          hgaUpdateInterval = 300;
          powercellUpdateInterval = 75;
        }
      }

      break;  // Booting
    // -------------------------------- The Proton Pack is Booted And Running --------------------------------
    case RUNNING:

      if (musicmode == false) {  // If the pack is in running mode check to see to see if the theme has changed
        DetermineTheme();        // Determine the Mode Dial position // the Theme global veriable is updated
        // If the value of the new dial is used to determine the THEME Selected
      }

      switch (THEME) {
        case AFTERLIFE:  // Afterlife

          if (IsFiring == false && venting == false) {
            cycPosition = cyclotron.cycAfterlife(currentMillis, cyclotronUpdateInterval, cycPosition);  // Cyclotron

            powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell

            hga.spinwhite(currentMillis, hgaUpdateInterval);  // HGA
          }

          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleAfterlifeLoop);                                                                           // Afterlife Loop #35
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Afterlife

        case MOVIE:  // 1984 Movie Pattern

          if (IsFiring == false && venting == false) {
            cycPosition = cyclotron.cycMovie(currentMillis, cyclotronUpdateInterval, cycPosition);                   // Cyclotron
            powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
            hga.spinwhite(currentMillis, hgaUpdateInterval);
          }

          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleMovieLoopVolume);                                                                         // Afterlife Loop #2
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Movie

        case STASIS:  // Blue
          if (IsFiring == false && venting == false) {
            cyclotronUpdateInterval = 20;
            cycPosition = cyclotron.cycStasis(currentMillis, cyclotronUpdateInterval, cycPosition);                  // Cyclotron
            powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
            hga.spinblue(currentMillis, hgaUpdateInterval);                                                          // HGA
          }

          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleAfterlifeLoop);                                                                           // Afterlife Loop #35
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Stasis

        case SLIME:  // Green
          if (IsFiring == false && venting == false) {
            cycPosition = cyclotron.cycSlime(currentMillis, cyclotronUpdateInterval, cycPosition);                    // Cyclotron
            powercellPosition = powercell.powercellGreen(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
            hga.breathing_green(currentMillis, hgaUpdateInterval);                                                    // HGA
          }

          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleSlimeLoop);                                                                               // Afterlife Loop #28
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Slime

        case MESON:  // Yellow
          if (IsFiring == false && venting == false) {
            cycPosition = cyclotron.cycMeson(currentMillis, cyclotronUpdateInterval, cycPosition);                    // Cyclotron
            powercellPosition = powercell.powercellYellow(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
            hga.breathing_yellow(currentMillis, hgaUpdateInterval);                                                    // HGA
          }
          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleMesonLoop);                                                                               // Afterlife Loop #30
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Meson

        case WHITE:  // White
          // HGA PAttern
          // Cyclotron Pattern
          // Powercell Pattern
          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleMovieLoopVolume);                                                                         // Afterlife Loop #2
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // White

        case RAINBOW:  // Rainbow
          // HGA PAttern
          // Cyclotron Pattern
          // Powercell Pattern
          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleMovieLoopVolume);                                                                         // Afterlife Loop #2
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Rainbow

        case CHRISTMAS:  // Red / Green
          // HGA PAttern
          // Cyclotron Pattern
          // Powercell Pattern
          if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval) && musicmode == false) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
            myDFPlayer.loop(IdleMovieLoopVolume);                                                                         // Afterlife Loop #2
            statePreviousMillis = currentMillis;                                                                          // set the previous state millis to allow for a time delay to detect the DF Player, playing.
          }
          break;  // Christmas
      }
      break;  // RUNNING

    case POWERDOWN:
      powercell.powercellShutdown(currentMillis, powercellUpdateInterval);  // this shutdown animation works with all colours and patterns
      cyclotronUpdateInterval = 20;
      cyclotron.dimmingshutdown(currentMillis, cyclotronUpdateInterval);
      hga.powercellShutdown(currentMillis, hgaUpdateInterval);                                  // HGA shutdown?
      if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval)) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
        STATUS = OFF;                                                                           // set the theme to off when the power down sound is complete
        PowerOff = true;
        Serial.println("Off");
        statePreviousMillis = currentMillis;
        //ventled.off();
        powercell.ledsreset();  // reset the veriables an reset the brightness to full
        cyclotron.ledsreset();
        hga.ledsreset();
      }
      break;  // Powerdown
  }


  // -------------------------------- Firing --------------------------------


  if (musicmode == false) {
    switch (STATUS) {
      case RUNNING:
        // -------------------------------- Main Firing --------------------------------
        if (fire == true || fire2 == true) {      // Firing using the Intensify button
          if (IsFiring == false) {                // firing just started
            statePreviousMillis = currentMillis;  // this is used to delay the check of the DF Player (to let it start playing the new sounds)
            firingMillis = currentMillis;         // track when firing started
            hga.off();                            // clear the HGA for the firing animation
            hga.ledsreset();                      // reset the HGA's veriables to let the pattern start at the beginning
            BarGraph.clearLEDs();                 // clear the BarGraph for the firing animation
            BarGraph.IntervalBG = 50;
          } else {  // firing is on going IsFiring == true
            // Speed up the PowerCell, HGA and Cyclotron animations
            if ((((currentMillis - firingMillis) / fastWarningMillis) + 1) <= 2) {                              // Using how long the pack has been firing, reduce the time inbetween cycloron updates.
              cyclotronUpdateInterval = 20 / (((currentMillis - firingMillis) / fastWarningMillis) + 1);        // this will smoothly reduce the updateInterval to 1/2
              powercellUpdateInterval = 75 / ((((currentMillis - firingMillis) / fastWarningMillis) * 3) + 1);  // 75 is the normal starting PowerCell Update interval for running
              // HGA
            } else {
              cyclotronUpdateInterval = 20 / 2;  // the maximum reduction in update time is 1/2
              powercellUpdateInterval = 75 / 4;  // the maximum reduction in update time is 1/4
              // HGA
            }
          }  // IsFiring

          switch (THEME) {  // What theme is the pack in?
            case AFTERLIFE:
              cycPosition = cyclotron.cycAfterlife(currentMillis, cyclotronUpdateInterval, cycPosition);               // Cyclotron
              powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
              fireled.firingnormal(currentMillis, 40);                                                                 // firing animation

              if (IsFiring == false) {  // firing just started
                if (fire == true && fire2 == false) {
                  myDFPlayer.loop(FireAfterlife);
                  Serial.println("Firing Afterlife");
                  BarGraph.initiateVariables(FIRE1);  // Start the Bargraph for firing animation
                } else if (fire2 == true) {
                  myDFPlayer.loop(FireCrossStreams);
                  Serial.println("Firing Cross Streams");
                  BarGraph.initiateVariables(FIRE2);  // Start the Bargraph for firing animation
                }
              } else {  // firing is on going IsFiring == true
                // Normal Firing
                if (currentMillis - firingMillis < warningMillis) {                                         // If less than the warning time (5 seconds), play normal firing sounds
                  if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval)) {  // IsPlaying is HIGH == Not Playing, LOW == Playing

                    if (fire == true && fire2 == true) {
                      myDFPlayer.loop(FireAfterlife);
                    } else if (fire2 == true) {
                      myDFPlayer.loop(FireCrossStreams);
                    }
                    statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
                  }
                  hgaUpdateInterval = 842;
                  hga.wheel(currentMillis, hgaUpdateInterval);
                  whiteledtop.green();
                  //hgaUpdateInterval = 800;
                }
                // Warning Sound and lighting
                else if ((currentMillis - firingMillis >= warningMillis) && (currentMillis - firingMillis < fastWarningMillis)) {  // Warning firing

                  if (warning == false) {  // if the pack isnt already in warning mode play the warning firing sounds
                    if (fire == true && fire2 == false) {
                      myDFPlayer.loop(warnAfterlife);       // Play the Warning Sound, Set this to loop play
                      Serial.println("Warning Afterlife");  // For debugging
                      warning = true;                       // Set the Warning Flag to True
                    } else if (fire2 == true) {
                      myDFPlayer.loop(warnCrossStreams);                  // Play the Warning Sound, Set this to loop play
                      Serial.println("Warning Afterlife Cross Streams");  // For debugging
                      warning = true;                                     // Set the Warning Flag to True
                    }
                  }
                  hgaUpdateInterval = 250;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_yellow(currentMillis, 500);
                  // add the warning firing patterns
                }
                // Fast Warning, need to vent
                else if (currentMillis - firingMillis >= fastWarningMillis) {  // Fast Warning
                  if (shouldVent == false) {
                    Serial.println("Should Vent Afterlife");
                    shouldVent = true;
                  }
                  hgaUpdateInterval = 125;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_red(currentMillis, 250);
                }
              }
              break;  // Afterlife

            case MOVIE:

              cycPosition = cyclotron.cycMovie(currentMillis, cyclotronUpdateInterval, cycPosition);                   // Cyclotron
              powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
              fireled.firingnormal(currentMillis, 40);

              if (IsFiring == false) {  // firing just started
                if (fire == true && fire2 == false) {
                  myDFPlayer.loop(FireMovie);
                  Serial.println("Firing Movie");
                  BarGraph.initiateVariables(FIRE1);  // Start the Bargraph for firing animation
                } else if (fire2 == true) {
                  myDFPlayer.loop(FireCrossStreams);
                  Serial.println("Firing Cross Streams");
                  BarGraph.initiateVariables(FIRE2);  // Start the Bargraph for firing animation
                }
              } else {  // firing is on going IsFiring == true
                // Normal Firing
                if (currentMillis - firingMillis < warningMillis) {                                         // If less than the warning time (5 seconds), play normal firing sounds
                  if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval)) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
                    if (fire == true && fire2 == false) {
                      myDFPlayer.loop(FireMovie);
                    } else if (fire2 == true) {
                      myDFPlayer.loop(FireCrossStreams);
                    }                                     // Afterlife firing sound
                    statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
                  }
                  hgaUpdateInterval = 842;
                  hga.wheel(currentMillis, hgaUpdateInterval);
                  whiteledtop.green();
                }
                // Warning Sound and lighting
                else if ((currentMillis - firingMillis >= warningMillis) && (currentMillis - firingMillis < fastWarningMillis)) {
                  if (warning == false) {             // if the pack isnt already in warning mode play the warning firing sounds
                    myDFPlayer.loop(warnMovie);       // Play the Warning Sound, Set this to loop play
                    Serial.println("Warning Movie");  // For debugging
                    warning = true;                   // Set the Warning Flag to True
                  }

                  hgaUpdateInterval = 250;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_yellow(currentMillis, 500);  // Flash the top LED in yellow.
                }
                // Fast Warning, need to vent
                else if (currentMillis - firingMillis >= fastWarningMillis) {  // Fast Warning
                  if (shouldVent == false) {
                    Serial.println("Should Vent Movie");
                    shouldVent = true;
                  }
                  hgaUpdateInterval = 125;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_red(currentMillis, 250);  // Flash the top LED in red
                }
              }

              break;  // Movie

            case STASIS:

              cycPosition = cyclotron.cycStasis(currentMillis, cyclotronUpdateInterval, cycPosition);                  // Cyclotron
              powercellPosition = powercell.powercellBlue(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
              fireled.firingstasis(currentMillis, 40);

              if (IsFiring == false) {  // firing just started
                if (fire == true && fire2 == false) {
                  myDFPlayer.loop(FireStasis);
                  Serial.println("Firing Stasis");
                  BarGraph.initiateVariables(FIRE1);  // Start the Bargraph for firing animation
                } else if (fire2 == true) {
                  myDFPlayer.loop(FireStasis);
                  Serial.println("Firing 2 Stasis");
                  BarGraph.initiateVariables(FIRE2);  // Start the Bargraph for firing animation
                }
              } else {  // firing is on going IsFiring == true
                // Normal Firing
                if (currentMillis - firingMillis < warningMillis) {                                         // If less than the warning time (5 seconds), play normal firing sounds
                  if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval)) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
                    if (fire == true || fire2 == false) {
                      myDFPlayer.loop(FireStasis);
                    }
                    statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
                  }
                  hgaUpdateInterval = 842;
                  hga.wheel(currentMillis, hgaUpdateInterval);
                  whiteledtop.green();
                }
                // Warning Sound and lighting
                else if ((currentMillis - firingMillis >= warningMillis) && (currentMillis - firingMillis < fastWarningMillis)) {
                  if (warning == false) {              // if the pack isnt already in warning mode play the warning firing sounds
                    myDFPlayer.loop(warnStasis);       // Play the Warning Sound, Set this to loop play
                    Serial.println("Warning Stasis");  // For debugging
                    warning = true;                    // Set the Warning Flag to True
                  }

                  hgaUpdateInterval = 250;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_yellow(currentMillis, 500);  // Flash the top LED in yellow.
                }
                // Fast Warning, need to vent
                else if (currentMillis - firingMillis >= fastWarningMillis) {  // Fast Warning
                  if (shouldVent == false) {
                    Serial.println("Should Vent Stasis");
                    shouldVent = true;
                  }
                  hgaUpdateInterval = 125;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_red(currentMillis, 250);  // Flash the top LED in red
                }
              }
              break;  // Stasis

            case SLIME:

              cycPosition = cyclotron.cycSlime(currentMillis, cyclotronUpdateInterval, cycPosition);                    // Cyclotron
              powercellPosition = powercell.powercellGreen(currentMillis, powercellUpdateInterval, powercellPosition);  //PowerCell
              fireled.firingslime(currentMillis, 40);

              if (IsFiring == false) {  // firing just started
                myDFPlayer.loop(FireSlime);
                Serial.println("Firing Slime");

                if (fire == true && fire2 == false) {
                  BarGraph.initiateVariables(FIRE1);  // Start the Bargraph for firing animation
                } else if (fire2 == true) {
                  BarGraph.initiateVariables(FIRE2);  // Start the Bargraph for firing animation
                }
              } else {  // firing is on going IsFiring == true
                // Normal Firing
                if (currentMillis - firingMillis < warningMillis) {                                         // If less than the warning time (5 seconds), play normal firing sounds
                  if (IsPlaying == HIGH && (currentMillis - statePreviousMillis > stateChangeInternval)) {  // IsPlaying is HIGH == Not Playing, LOW == Playing
                    if (fire == true || fire2 == false) {
                      myDFPlayer.loop(FireSlime);  // Slime Firing Sound
                    }
                    statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
                  }
                  hgaUpdateInterval = 842;
                  hga.wheel(currentMillis, hgaUpdateInterval);
                  whiteledtop.green();
                }
                // Warning Sound and lighting
                else if ((currentMillis - firingMillis >= warningMillis) && (currentMillis - firingMillis < fastWarningMillis)) {
                  if (warning == false) {             // if the pack isnt already in warning mode play the warning firing sounds
                    myDFPlayer.loop(warnSlime);       // Play the Warning Sound, Set this to loop play
                    Serial.println("Warning Slime");  // For debugging
                    warning = true;                   // Set the Warning Flag to True
                  }

                  hgaUpdateInterval = 250;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_yellow(currentMillis, 500);  // Flash the top LED in yellow.
                }
                // Fast Warning, need to vent
                else if (currentMillis - firingMillis >= fastWarningMillis) {  // Fast Warning
                  if (shouldVent == false) {
                    Serial.println("Should Vent Slime");
                    shouldVent = true;
                  }
                  hgaUpdateInterval = 125;
                  hga.hga_flashing_red(currentMillis, hgaUpdateInterval);
                  whiteledtop.flashing_red(currentMillis, 250);  // Flash the top LED in red
                }
              }

              break;  // Slime

            case MESON:

              break;  // Meson

            case WHITE:
              break;  // White

            case RAINBOW:
              break;  // Rainbow

            case CHRISTMAS:
              break;  // Christmas
          }
          IsFiring = true;  // this has to be put at the end
        }                   // Theme

        // Firing Stopped
        if (IsFiring == true) {
          if (fire == false && fire2 == false) {  // firing just stopped
            // play the fire stopping sound and turn off the firing animations.
            fireled.off();
            //whiteledtop.off();
            orangehatled.orange();
            IsFiring = false;
            Serial.println("Firing Stopped");
            if (shouldVent == true && venting == false) {  // Venting just started
              venting = true;                              // turn on the venting flag
              ventingMillis = currentMillis;
              //warning = false; // turn off the warning flag when the venting stops
              myDFPlayer.play(ventTrack);
              Serial.println("Venting");
              BarGraph.clearLEDs();
              BarGraph.IntervalBG = 80;
              BarGraph.initiateVariables(BGVENT);
              statePreviousMillis = currentMillis;
            } else {  // Firing stopped no venting
              BarGraph.clearLEDs();
              BarGraph.IntervalBG = 50;
              BarGraph.initiateVariables(ACTIVE);  // need to reset the variables for the active pattern

              switch (THEME) {
                case AFTERLIFE:
                  myDFPlayer.play(AfterlifeTail);
                  statePreviousMillis = currentMillis;
                  cyclotronUpdateInterval = cyclotronUpdateAfterlife;
                  powercellUpdateInterval = powercellUpdateAfterlife;
                  hgaUpdateInterval = hgaUpdateAfterlife;
                  break;  // Afterlife

                case MOVIE:
                  myDFPlayer.play(MovieTail);
                  statePreviousMillis = currentMillis;
                  cyclotronUpdateInterval = cyclotronUpdateMovie;  // the Movie Cyclotron Speed is much slower.
                  powercellUpdateInterval = powercellUpdateMovie;
                  hgaUpdateInterval = hgaUpdateMovie;
                  break;  // Movie

                case STASIS:
                  myDFPlayer.play(StasisTail);
                  statePreviousMillis = currentMillis;
                  cyclotronUpdateInterval = cyclotronUpdateStasis;  // the Slime Cyclotron Speed is much slower.
                  powercellUpdateInterval = powercellUpdateStasis;
                  hgaUpdateInterval = hgaUpdateStasis;
                  break;  // Stasis

                case SLIME:
                  myDFPlayer.play(SlimeTail);
                  statePreviousMillis = currentMillis;
                  cyclotronUpdateInterval = cyclotronUpdateSlime;  // the Slime Cyclotron Speed is much slower.
                  powercellUpdateInterval = powercellUpdateSlime;
                  hgaUpdateInterval = hgaUpdateSlime;
                  break;  // Slime

                case MESON:
                  break;  // Meson

                case WHITE:
                  break;  // White

                case RAINBOW:
                  break;  // Rainbow

                case CHRISTMAS:
                  break;  // Christmas

              }                  // THEME
              IsFiring = false;  // When the pack stops firing, turn off the firing flag
              warning = false;   // When the pack stops firing, turn off the warning flag

              //Serial.println("Firing Stopped");
            }  // venting
          }
        }

        // Venting
        if (venting == true) {
          shouldVent = false;
          if (currentMillis - ventingMillis <= ventInterval) {
            // venting animations

            switch (THEME) {
              case AFTERLIFE:
                cyclotronUpdateInterval = 30;
                cyclotron.red_flicker(currentMillis, cyclotronUpdateInterval);
                powercell.blue();

                break;  // Afterlife

              case MOVIE:
                cyclotronUpdateInterval = 30;
                cyclotron.red_flicker(currentMillis, cyclotronUpdateInterval);
                powercell.blue();
                break;  // Movie

              case STASIS:
                cyclotronUpdateInterval = 30;
                cyclotron.blue_flicker(currentMillis, cyclotronUpdateInterval);
                powercell.blue();
                break;  // Stasis

              case SLIME:
                cyclotronUpdateInterval = 30;
                cyclotron.green_flicker(currentMillis, cyclotronUpdateInterval);
                powercell.green();
                break;  // Slime

              case MESON:
                break;  // Meson

              case WHITE:
                break;  // White

              case RAINBOW:
                break;  // Rainbow

              case CHRISTMAS:
                break;  // Christmas
            }
            hga.red();
            nfilterUpdateInterval = 50;
            nfilter.white_fire(currentMillis, nfilterUpdateInterval);
            boostertubeUpdateInterval = 50;
            boostertube.purple_fire(currentMillis, boostertubeUpdateInterval);
            ventled.white_fire(currentMillis, nfilterUpdateInterval);
            whiteledtop.red();
            digitalWrite(VENTING, LOW);  // Turn on the relays for fans and smoke machine

          } else {  // venting completed
            // turn off pack lights
            // reset timing veriables
            venting = false;
            warning = false;
            // boostertube.off();
            // nfilter.off();
            STATUS = POWERDOWN;
            cyclotron.ledsreset();
            powercell.ledsreset();
            ventled.off();
            orangehatled.off();
            whiteledtop.off();
            myDFPlayer.play(shutdownTrack);
            Serial.println("Restart");
            BarGraph.clearLEDs();
            BarGraph.IntervalBG = 50;
            BarGraph.initiateVariables(ACTIVE);  // need to reset the variables for the active pattern
          }
        }
        break;  // RUNNING
    }           // STATUS
  }             // if music mode == false




  // -------------------------------- Music Mode --------------------------------
  switch (STATUS) {
    case RUNNING:
      if (musicmode == true) {
        if (fire2 == true && fire2ButtonState == true) {
          fire2ButtonState = false;
          if (musicmodestart == false) {
            musicmodestart = true;
            Serial.println("Music Mode Start = True");
            myDFPlayer.repeatFolder(1);
            Serial.println("1,1");
          } else {
            myDFPlayer.playNext();
            Serial.println("Next");
          }
        } else {
          if (fire2 == false) {
            fire2ButtonState = true;
          }
        }

        if (fire == true && fireButtonState == true) {
          fireButtonState = false;
          if (musicmodestart == false) {
            musicmodestart = true;
            Serial.println("Music Mode 2 Start = True");
            myDFPlayer.repeatFolder(2);
          } else {
            myDFPlayer.playPrevious();
            Serial.println("Previous");
          }
        } else {
          if (fire == false) {
            fireButtonState = true;
          }
        }

      } else {
        musicmodestart = false;
      }


      break;  // RUNNING

    default:

      if (musicmodestart != false) {
        Serial.println("Music Mode Start = False 2");
        musicmodestart = false;
      }

      break;  // default
  }           // STATUS


  // -------------------------------- Wand Status Actions --------------------------------


  switch (WANDSTATUS) {
    case WANDOFF:
      BarGraph.sequenceShutdown(currentMillis);
      wandLEDS.clear();  // turn off the Wand LEDs
      break;             // Wand Off
    case ON:
      if (STATUS != OFF) {
        //whiteledbottom.white();
        //ventled.whitedim();
      } else {
        //whiteledbottom.off();
        themeled.off();
        ventled.off();
        orangehatled.off();
      }
      //orangehatled.orange();
      whiteledbottom.white();
      BarGraph.sequenceStart(currentMillis);  // Update the Sequence Start Pattern
      slobloled.breathing_red(currentMillis, slobloLEDUpdateInterval);
      break;  // On
    case ON_PACK:
      if (STATUS != OFF) {
        whiteledbottom.white();
        //ventled.whitedim();
      } else {
        whiteledbottom.off();
        ventled.off();
        orangehatled.off();
      }

      if (STATUS == RUNNING && IsFiring == false && venting == false) {
        whiteledtop.flashing_white(currentMillis, 125);  // Top White LED flashing when not firing.
      }

      //orangehatled.orange();
      // need to add a theme selector here to show the right theme LED colour / pattern
      if (IsFiring == true || venting == true) {
        if (fire == true) {
          BarGraph.sequenceFire1(currentMillis);
        } else if (fire2 == true) {
          BarGraph.sequenceFire2(currentMillis);
        }
        if (venting == true) {
          BarGraph.sequenceVent(currentMillis);
        }
      } else if (STATUS != POWERDOWN) {
        BarGraph.sequencePackOn(currentMillis);  // Update the Pack On Pattern
      }
      slobloled.breathing_red(currentMillis, slobloLEDUpdateInterval);
      break;  // On_Pack
  }
  //  switch (THEME) { // determine the branch to be in based on pack state

  // -------------------------------- Determine Wand Status --------------------------------
  if (startwand == true && startpack == true && WANDSTATUS != ON_PACK && STATUS != POWERDOWN) {
    WANDSTATUS = ON_PACK;
    Serial.println("Wand On_Pack");
    // need to add theme breakdowns here for them LED All other LEDs stay the same.
    BarGraph.clearLEDs();
    BarGraph.IntervalBG = 50;            // Set the update interval
    BarGraph.initiateVariables(ACTIVE);  // need to reset the variables for the active pattern

    slobloLEDUpdateInterval = 40;

  } else if (startwand == true && startpack == false && WANDSTATUS != ON) {
    WANDSTATUS = ON;
    Serial.println("Wand On");

    if (STATUS == OFF) {
      myDFPlayer.play(clickTrack);  // Play the click sound
    }
    BarGraph.clearLEDs();               // Clear the BarGraph LEDS
    BarGraph.IntervalBG = 80;           // Set the update interval
    BarGraph.initiateVariables(START);  // need to reset the veriables for the Starting patterm
    slobloLEDUpdateInterval = 40;       // Set the update interval for the SloBlo light
  } else if (startwand == false && startpack == true && WANDSTATUS != WANDOFF) {
    // do nothing
    WANDSTATUS = WANDOFF;
    Serial.println("Wand Off");
  } else if (startwand == false && WANDSTATUS != WANDOFF) {
    WANDSTATUS = WANDOFF;
    Serial.println("Wand Off");
    //BarGraph.clearLEDs();  // Clear the BarGraph LEDS
  }

  // -------------------------------- Determineing Power Down --------------------------------
  if (startwand == false || startpack == false) {  // pack swtich or wand switch turned off
    packpowerdown();
  }

  packLEDS.show();  // this needs to go at the end of the loop to show all of the packLEDS updates, each object does not update individually.
  wandLEDS.show();  // this needs to go at the end of the loop to show all of the packLEDS updates, each object does not update individually.
  cycLEDS.show();   // this needs to go at the end of the loop to show all of the packLEDS updates, each object does not update individually.
}

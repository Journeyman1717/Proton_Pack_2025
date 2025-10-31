// 2025-09-05 This is the Arduino Code to Read the Shift Register for the dial position and set the global ENUM to the correct mode.
// The dial position determines the Pack Operating mode
// This function is required to get the data from the shift register in the selector dial.
// This function needs to be before the Determine Mode function or verification fails.
// The built in Arduino ShiftIn Function does not work correctly with the CD4021B Shift Register That i'm using.
int MyShiftIn(int DATA_PIN, int CLOCK_PIN) {
  // Veriables only required within this function
  int i;
  int temp = 0;
  int pinState;
  byte myDataIn = 0;
  //pinMode(myClockPin, OUTPUT);  These veriables are defined in the main scope and do not need to be repeated here.
  //pinMode(myDataPin, INPUT);
  //Bringing the clock pin high 8 times (0,..,7) at the
  //end of each time through the for loop
  //at the beginning of each loop when we set the clock low, it will
  //be doing the necessary low to high drop to cause the shift
  //register's DataPin to change state based on the value
  //of the next bit in its serial information flow.
  //The register transmits the information about the pins from pin 7 to pin 0
  //so that is why our function counts down
  for (i = 7; i >= 0; i--) {
    digitalWrite(CLOCK_PIN, 0);
    delayMicroseconds(0.2);
    temp = digitalRead(DATA_PIN);
    if (temp) {  // When temp is High it == true so a statement is not required here
      pinState = 1;
      myDataIn = myDataIn | (1 << i);  // This is the bit shift statment to shift the high bit over.
      // The numnber of posotions to shift the data over is by the number that i currently is. That is why
      // this statement isn't needed in the else case.
    } else {
      //turn it off -- only necessary for debugging
      //print statement since myDataIn starts as 0
      pinState = 0;
    }
    digitalWrite(CLOCK_PIN, 1);
  }
  return myDataIn;
}

// Function to capture the position of the dial indicator that is wired to the shift register.
void DetermineTheme() {
  // Need to set the Latch Pin high then low to caputre the data
  digitalWrite(LATCH_PIN, 1);
  delayMicroseconds(20);
  digitalWrite(LATCH_PIN, 0);
  //newDialValue is an integer
  digitalWrite(CLOCK_PIN, LOW);

  newDialValue = MyShiftIn(DATA_PIN, CLOCK_PIN);  // I had to wrire my own shift register function to work with the CD4021B

  if (newDialValue != 0) {
    if (currentDialValue != newDialValue) {  // If the dial value hasn't changed then this if statement can be skipped.

      if (STATUS == RUNNING || STATUS == OFF) {
        currentDialValue = newDialValue;
      }
      if (currentDialValue == 1) {
        THEME = AFTERLIFE;  // First Position THEME = 0
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        // HGA
        hga.off();        // Turn off all of the LEDs
        hga.ledsreset();  // Reset the veriables
        hgaUpdateInterval = 300;
        // Powercell
        powercell.off();        // Turn off all of the LEDs
        powercell.ledsreset();  // Reset the veriables
        powercellUpdateInterval = 75;
        powercellPosition = powercellLEDStart;  // Reset the animation point
        // Cyclotron
        cyclotron.off();
        cyclotronUpdateInterval = 20;
        // Theme LED
        themeled.purple();
        statePreviousMillis = currentMillis;  // Reset the State Change time

      } else if (currentDialValue == 2) {
        THEME = MOVIE;  // Second Position THEME = 1
        // Sound
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        // HGA
        hga.off();        // Turn off all of the LEDs
        hga.ledsreset();  // Reset the veriables
        hgaUpdateInterval = 300;
        // Powercell
        powercell.off();        // Turn off all of the LEDs
        powercell.ledsreset();  // Reset the veriables
        powercellUpdateInterval = 75;
        powercellPosition = powercellLEDStart;  // Reset the animation point
        // Cyclotron
        cyclotron.off();
        cyclotronUpdateInterval = 112;
        // Theme
        themeled.red();
        statePreviousMillis = currentMillis;  // Reset the State Change time

      } else if (currentDialValue == 4) {
        THEME = STASIS;  // Third Position THEME = 2
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        //HGA
        hga.off();        // Turn off all of the LEDs
        hga.ledsreset();  // Reset the veriables
        hgaUpdateInterval = 50;
        //Powercell
        powercell.off();        // Turn off all of the LEDs
        powercell.ledsreset();  // Reset the veriables
        powercellUpdateInterval = 75;
        powercellPosition = powercellLEDStart;  // Reset the animation point
        //Cyclotron
        cyclotron.off();
        cyclotronUpdateInterval = 20;
        //Theme
        themeled.blue();
        statePreviousMillis = currentMillis;  // Reset the State Change time

      } else if (currentDialValue == 8) {
        THEME = SLIME;  // Fourth Position THEME = 3
        if (STATUS == RUNNING) {
          myDFPlayer.play(SlimeSWTrack);
        }
        //HGA
        hga.off();        // Turn off all of the LEDs
        hga.ledsreset();  // Reset the veriables
        hgaUpdateInterval = 40;
        // Power Cell
        powercell.off();        // Turn off all of the LEDs
        powercell.ledsreset();  // Reset the veriables
        powercellUpdateInterval = 150;
        powercellPosition = powercellLEDStart;  // Reset the animation point
        // Cyclotron
        cyclotron.off();
        cyclotronUpdateInterval = 112;
        //theme
        themeled.green();
        statePreviousMillis = currentMillis;  // Reset the State Change time

      } else if (currentDialValue == 16) {
        THEME = MESON;  // Fifth Position THEME = 4
        if (STATUS == RUNNING) {
          myDFPlayer.play(MesonSWTrack);
        }
        hga.off();                              // Turn off all of the LEDs
        hga.ledsreset();                        // Reset the veriables
        hgaUpdateInterval = 40;

        powercell.off();                        // Turn off all of the LEDs
        powercell.ledsreset();                  // Reset the veriables
        powercellPosition = powercellLEDStart;  // Reset the animation point
        powercellUpdateInterval = 40;
        
        cyclotron.off();
        cyclotronUpdateInterval = 20;

        statePreviousMillis = currentMillis;    // Reset the State Change time
        themeled.yellow();

      } else if (currentDialValue == 32) {
        THEME = WHITE;  // Sixth Position THEME = 5
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        hga.off();                              // Turn off all of the LEDs
        hga.ledsreset();                        // Reset the veriables
        powercell.off();                        // Turn off all of the LEDs
        powercell.ledsreset();                  // Reset the veriables
        powercellPosition = powercellLEDStart;  // Reset the animation point
        statePreviousMillis = currentMillis;    // Reset the State Change time
        themeled.white();

      } else if (currentDialValue == 64) {
        THEME = RAINBOW;  // Seventh Position THEME = 6
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        hga.off();                              // Turn off all of the LEDs
        hga.ledsreset();                        // Reset the veriables
        powercell.off();                        // Turn off all of the LEDs
        powercell.ledsreset();                  // Reset the veriables
        powercellPosition = powercellLEDStart;  // Reset the animation point
        statePreviousMillis = currentMillis;    // Reset the State Change time
        themeled.white();

      } else if (currentDialValue == 128) {
        THEME = CHRISTMAS;  // Eighth Position THEME = 7
        if (STATUS == RUNNING) {
          myDFPlayer.play(ChristmasSWTrack);
        }
        hga.off();                              // Turn off all of the LEDs
        hga.ledsreset();                        // Reset the veriables
        powercell.off();                        // Turn off all of the LEDs
        powercell.ledsreset();                  // Reset the veriables
        powercellPosition = powercellLEDStart;  // Reset the animation point
        statePreviousMillis = currentMillis;    // Reset the State Change time
        themeled.white();

      } else {  // If there is an odd error default to AFTERLIFE mode
        THEME = AFTERLIFE;
        if (STATUS == RUNNING) {
          myDFPlayer.play(ThemeSWTrack);
        }
        hga.off();                              // Turn off all of the LEDs
        hga.ledsreset();                        // Reset the veriables
        powercell.off();                        // Turn off all of the LEDs
        powercell.ledsreset();                  // Reset the veriables
        powercellPosition = powercellLEDStart;  // Reset the animation point
        statePreviousMillis = currentMillis;    // Reset the State Change time
        themeled.purple();
      }


      // For troubleshooting output the result
      //Serial.println(THEME);
      // Serial.println("---------------");
    }
  }
}
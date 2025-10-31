
// ********************************************************************************************************************************
// -------------------------------- Based on the input switches and if the music player is playing --------------------------------
// -------------------------------- change the pack status ------------------------------------------------------------------------
// ********************************************************************************************************************************

// -------------------------------- Turning the Pack on and Starting Booting --------------------------------
void packbooting() {
  // Logic routine to determine if the Pack Power had just been turned on
  if (WANDSTATUS == ON_PACK && STATUS == OFF) {  // if this is the Wand Status = Pack_On and the pack is powered off
    if (currentMillis - statePreviousMillis > stateChangeInternval) {
      DetermineTheme();// Detemine the theme to boot
      switch (THEME) {  // depending on the theme play the startup sound and set the timing veriables
        case AFTERLIFE:
          myDFPlayer.play(AfterlifeStartup);  // Play the Start Up Track for Afterlife
          Serial.println("Afterlife Start");
          powercellUpdateInterval = 60;  // Set the update interval for the powercell booting pattern for afterlife
          cyclotronUpdateInterval = 20;  // Set the update interval for the cyclotron booting pattern for afterlife
          hgaUpdateInterval = 250;       // Set the update intercal for the hga booting pattern for after life
          break;                         // Afterlife

        default:
          myDFPlayer.play(StartupTrack);  // Play the Start Up Track for the original Movie
          Serial.println("Movie Start");
          powercellUpdateInterval = 60;  // Set the update interval for the powercell booting pattern for Movie (same as Afterlife)
          cyclotronUpdateInterval = 112;  // Set the update interval for the cyclotron booting pattern for Movie (slower than Afterlife)
          hgaUpdateInterval = 250;       // Set the update intercal for the hga booting pattern for Movie (same as Afterlife)
                                          // Need to add 1984 movie settings
                                          // the pack can only boot in to Afterlife and Movie mode depending on the selector dial.
                                          // if the selector dial is on Afterlife then the pack will boot into Afterlife mode.
                                          // If the selector dial is on any other mode, the pack will boot into movie mode.

          break;  // default
      }
      
      STATUS = BOOTING;  // put the pack into Booting Mode
      Serial.println("Booting");
      statePreviousMillis = currentMillis;  // set the previous state millis to allow for a time delay to detect the DF Player, playing.
      PowerOff = false;                     // The pack is no longer shutdown
      BarGraph.initiateVariables(ACTIVE);   // initalize the bargraph veriables
      powercell.ledsreset();                // reset the LED veriables
      hga.ledsreset();                      // reset the LED veriables
      cyclotron.ledsreset();                // reset the LED veriables
      ventled.whitedim();
      orangehatled.orange();

      //DetermineTheme();// Detemine the theme to boot

      if (currentDialValue == 1) {  // check the position of the selector dial and turn on the themeled
        themeled.purple();
      } else if (currentDialValue == 2) {
        themeled.red();
      } else if (currentDialValue == 4) {
        themeled.blue();
      } else if (currentDialValue == 8) {
        themeled.green();
      } else if (currentDialValue == 16) {
        themeled.yellow();
      } else if (currentDialValue == 32) {
        themeled.white();
      } else if (currentDialValue == 64) {
        themeled.white();
      } else if (currentDialValue == 128) {
        themeled.white();
      }
      // Cyclotron boot will be started in the Booting section.
      // Power Cell boot will be started in the Booting section.
      // HGA boot will be started in the Booting Seection.
      // WAND LEDs will be started in the Wand Section
    }
  }
}

// -------------------------------- Determineing if the pack should Power Down --------------------------------
void packpowerdown() {
  // I could start the LED animations here but I can also call them in the RUNNING branch
  switch (STATUS) {
    case BOOTING:
      // go to powerdown
      STATUS = POWERDOWN;
      Serial.println("POWERDOWN");
      myDFPlayer.play(shutdownTrack);  // Shutdown Track 10
      statePreviousMillis = currentMillis;
      //powercellUpdateInterval = 100;  // set the update interval to allows the shutdown animation to be seen
      //powercell.ledsreset();          // reset all powercell veriables.
      //cyclotron.ledsreset();
      break;

    case RUNNING:
      // go to powerdown
      STATUS = POWERDOWN;
      Serial.println("POWERDOWN");
      myDFPlayer.play(shutdownTrack);  // set the update interval to allows the shutdown animation to be seen
      statePreviousMillis = currentMillis;
      //powercellUpdateInterval = 100;  // set the update interval to allows the shutdown animation to be seen
      //powercell.ledsreset();          // reset all powercell veriables.
      //cyclotron.ledsreset();
      break;
  }
}

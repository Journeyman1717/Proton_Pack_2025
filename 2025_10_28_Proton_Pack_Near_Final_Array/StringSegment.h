#include <Adafruit_NeoPixel.h>
#include <arduino.h>

class StringSegment {
private:
  Adafruit_NeoPixel& _ledString;                         // Pointer to the NeoPixel strip object called "LED String"
  byte _startIndex;                                      // Starting index of the segment
  byte _length;                                          // Length of the segment
  unsigned long _previousMillis = 0;                     // Record the last time the pattern was updated.
  int _patternPosition = _startIndex;                    // current position in the pattern
  int _patternPositionBoot = _startIndex + _length - 1;  // need a second veriable to track a second counter for booting animations.
  /*
  enum _direction { forward,
                    reverse };  // Direction of the pattern
  _direction _Direction;
*/

public:
  // Constructor , creates the PackSegment Class to allow for regions of the LED string to be called individually as if their own object.
  // All of the Functions related to the lighing pack patters need to be in this file to call.
  // "Adafruit_NeoPixel& pack" calls the location in memory where the parent Adafruit_NeoPixel (class), pack (object) is stored. Pack Segment
  // is a class within the Pack object.
  StringSegment(Adafruit_NeoPixel& ledString, byte startIndex, byte length)
    : _ledString(ledString), _startIndex(startIndex), _length(length) {}  // veriables need to be defined this way 'privatevariable(input variable)'

  // This is a function to create the standard, blue, powercell animation. Inputs are the current time in milliseconds and the update frequency. The current position of the powecell animation is stored in the
  // function and is remembered eveytime its called. The position verialble is part of the private class above.

  void red() {
    uint32_t color;
    color = _ledString.Color(50, 0, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to red
    }
  }

  void green() {
    uint32_t color;
    color = _ledString.Color(0, 50, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to green
    }
  }

  void green_flicker(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                           // initalize a color veriable
    uint32_t color2;                          //
    color = _ledString.Color(0, 50, 0, 0);    // green
    color2 = _ledString.Color(0, 100, 0, 0);  // brighter green

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color2);
        }
        _patternPosition++;
      }
      _previousMillis = currentMillis;
    }
  }

  void blue() {
    uint32_t color;
    color = _ledString.Color(0, 0, 50, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to blue
    }
  }

  void blue_flicker(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                           // initalize a color veriable
    uint32_t color2;                          //
    color = _ledString.Color(0, 0, 50, 0);    // red
    color2 = _ledString.Color(0, 0, 100, 0);  // brighter red

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color2);
        }
        _patternPosition++;
      }
      _previousMillis = currentMillis;
    }
  }

  void white() {
    uint32_t color;
    color = _ledString.Color(0, 0, 0, 50);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to white
    }
  }

  void whitedim() {
    uint32_t color;
    color = _ledString.Color(0, 0, 0, 20);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to white
    }
  }

  void gold() {
    uint32_t color;
    color = _ledString.Color(50, 41, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to gold
    }
  }

  void yellow() {
    uint32_t color;
    color = _ledString.Color(25, 25, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to blue
    }
  }

  void breathing_yellow(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                                           // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {   // calculate the time differnece and determine if the HGA animation should be updated
      if (_patternPosition <= 89 && _patternPosition >= 0) {  // the pattern will count up until 10
        _patternPosition++;                                   // Add one to the _patternPosition
        //Serial.print("Forward "); // for debugging
        //Serial.println(15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60); // for debugging
        color = _ledString.Color((15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60), (15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60), 0, 0);  // this generates a sine wave with a range ~15 to ~135 this is used to control the brightness
        for (int n = _startIndex; n <= (_startIndex + _length - 1); n++) {                         // set all of the HGA LEDs to the color
          _ledString.setPixelColor(n, color);                                                      // set all of the hga pixels to green
        }
      } else {
        _patternPosition = 0;  // in the event that the number is beyond the tollerable range 0 - 11 set it to within the range
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void flashing_yellow(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                          // initalize a color veriable
    uint32_t off;                            //
    color = _ledString.Color(50, 50, 0, 0);  // yellow
    off = _ledString.Color(0, 0, 0, 0);      // off

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _patternPosition++;
      }
      if (_patternPosition >= 100) {
        _patternPosition = 0;
      }
      _previousMillis = currentMillis;
    }
  }

  void purple() {
    uint32_t color;
    color = _ledString.Color(50, 0, 50, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to purple
    }
  }

  void orange() {
    uint32_t color;
    color = _ledString.Color(45, 15, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, color);  // set all of the powercell LEDs to orange
    }
  }

  void flashing_red(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                         // initalize a color veriable
    uint32_t off;                           //
    color = _ledString.Color(50, 0, 0, 0);  // red
    off = _ledString.Color(0, 0, 0, 0);     // off

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _patternPosition++;
      }
      if (_patternPosition >= 100) {
        _patternPosition = 0;
      }
      _previousMillis = currentMillis;
    }
  }

  void flashing_white(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                         // initalize a color veriable
    uint32_t off;                           //
    color = _ledString.Color(0, 0, 0, 30);  // off
    off = _ledString.Color(0, 0, 0, 0);     // off

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _patternPosition++;
      }
      _previousMillis = currentMillis;
    }
  }

  void off() {
    uint32_t off;
    off = _ledString.Color(0, 0, 0, 0);
    for (int i = _startIndex; i < (_startIndex + _length); i++) {
      _ledString.setPixelColor(i, off);  // set all of the powercell LEDs to off
    }
  }

  void breathing_green(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                                           // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {   // calculate the time differnece and determine if the HGA animation should be updated
      if (_patternPosition <= 89 && _patternPosition >= 0) {  // the pattern will count up until 10
        _patternPosition++;                                   // Add one to the _patternPosition
        //Serial.print("Forward "); // for debugging
        //Serial.println(15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60); // for debugging
        color = _ledString.Color(0, (15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60), 0, 0);  // this generates a sine wave with a range ~15 to ~135 this is used to control the brightness
        for (int n = _startIndex; n <= (_startIndex + _length - 1); n++) {                         // set all of the HGA LEDs to the color
          _ledString.setPixelColor(n, color);                                                      // set all of the hga pixels to green
        }
      } else {
        _patternPosition = 0;  // in the event that the number is beyond the tollerable range 0 - 11 set it to within the range
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void breathing_red(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                                           // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {   // calculate the time differnece and determine if the HGA animation should be updated
      if (_patternPosition <= 89 && _patternPosition >= 0) {  // the pattern will count up until 10
        _patternPosition++;                                   // Add one to the _patternPosition
        //Serial.print("Forward "); // for debugging
        //Serial.println(15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60); // for debugging
        color = _ledString.Color((15 + (sin(2 * PI * _patternPosition / 90) + 1) * 60), 0, 0, 0);  // this generates a sine wave with a range ~15 to ~135 this is used to control the brightness
        for (int n = _startIndex; n <= (_startIndex + _length - 1); n++) {                         // set all of the HGA LEDs to the color
          _ledString.setPixelColor(n, color);                                                      // set all of the hga pixels to green
        }
      } else {
        _patternPosition = 0;  // in the event that the number is beyond the tollerable range 0 - 11 set it to within the range
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void wheel(unsigned long currentMillis, int updateInterval) {  // this pattern is good for firing as it builds and changes from green to red.
    uint32_t color;                                              // initalize a color veriable
    uint32_t off;
    off = _ledString.Color(0, 0, 0, 0);

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the HGA animation should be updated
      //Serial.print("Pattern Position ");                     // for debugging
      //Serial.println(_patternPosition);                      // for debugging
      if (_patternPosition == 0) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 1) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 2) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 3) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 4) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 5) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 6) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 7) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex + 5, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 8) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex + 5, color);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 9) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex + 5, color);
        _ledString.setPixelColor(_startIndex + 6, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 10) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex + 5, color);
        _ledString.setPixelColor(_startIndex + 6, color);
        _ledString.setPixelColor(_startIndex, color);
      } else if (_patternPosition == 11) {
        color = _ledString.Color((160 * (float(_patternPosition) / 11)), (160 - (160 * (float(_patternPosition) / 11))), 0, 0);
        _ledString.setPixelColor(_startIndex + 2, color);
        _ledString.setPixelColor(_startIndex + 3, color);
        _ledString.setPixelColor(_startIndex + 4, color);
        _ledString.setPixelColor(_startIndex + 5, color);
        _ledString.setPixelColor(_startIndex + 6, color);
        _ledString.setPixelColor(_startIndex + 1, color);
        _ledString.setPixelColor(_startIndex, off);
      } else if (_patternPosition == 12) {
        //color = _ledString.Color(0, 0, 0, 30);
        _ledString.setPixelColor(_startIndex, color);
      } else {  // reached the end of the pattern, so reset to the beginning
        _patternPosition = -1;
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);  // set all of the powercell LEDs to off
        }
      }
      _patternPosition++;
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void spinlightblue(unsigned long currentMillis, int updateInterval) {
    uint32_t color;  // initalize a color veriable
    uint32_t off;
    color = _ledString.Color(0, 0, 50, 5);  // light blue
    off = _ledString.Color(0, 0, 0, 0);
    if (currentMillis - _previousMillis > updateInterval) {                                        // calculate the time differnece and determine if the HGA animation should be updated
      _ledString.setPixelColor(_startIndex, color);                                                // Turn on the middle LED
      if (_patternPosition >= (_startIndex + 1) and _patternPosition < (_startIndex + _length)) {  // copunt from Start Index + 1 to the Start Index + Length (exiting before getting the actual value)
        for (int i = _startIndex + 1; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }
      if (_patternPosition > 6 || _patternPosition < 1) {
        _patternPosition = 1;
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void spinblue(unsigned long currentMillis, int updateInterval) {
    uint32_t color;  // initalize a color veriable
    uint32_t off;
    color = _ledString.Color(0, 0, 50, 0);  // light blue
    off = _ledString.Color(0, 0, 0, 0);
    if (currentMillis - _previousMillis > updateInterval) {                                        // calculate the time differnece and determine if the HGA animation should be updated
      _ledString.setPixelColor(_startIndex, color);                                                // Turn on the middle LED
      if (_patternPosition >= (_startIndex + 1) and _patternPosition < (_startIndex + _length)) {  // copunt from Start Index + 1 to the Start Index + Length (exiting before getting the actual value)
        for (int i = _startIndex + 1; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }
      if (_patternPosition > 6 || _patternPosition < 1) {
        _patternPosition = 1;
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void spinwhite(unsigned long currentMillis, int updateInterval) {
    uint32_t color;  // initalize a color veriable
    uint32_t off;
    color = _ledString.Color(0, 0, 0, 100);  // light blue
    off = _ledString.Color(0, 0, 0, 20);
    if (currentMillis - _previousMillis > updateInterval) {                                        // calculate the time differnece and determine if the HGA animation should be updated
      _ledString.setPixelColor(_startIndex, color);                                                // Turn on the middle LED
      if (_patternPosition >= (_startIndex + 1) and _patternPosition < (_startIndex + _length)) {  // copunt from Start Index + 1 to the Start Index + Length (exiting before getting the actual value)
        for (int i = _startIndex + 1; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, off);
        }
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }
      if (_patternPosition > 6 || _patternPosition < 1) {
        _patternPosition = 1;
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void fast_spin_build(unsigned long currentMillis, int updateInterval) {
    uint32_t color;  // initalize a color veriable
    uint32_t off;
    color = _ledString.Color(50, 0, 0, 0);  // light blue
    off = _ledString.Color(0, 0, 0, 0);     // Turn off
    _ledString.setPixelColor(_startIndex, color);
    // _patternPosition 1 - 30
    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the HGA animation should be updated
      if (_patternPosition <= 259) {
        _patternPosition++;
      }
      if (_patternPosition <= 37) {
        for (int i = _startIndex + 1; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor((i % 6) + 1, off);  // turn all of the pixels off
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);  // turn on the one that the patern position is at (the % calcualtes the remainder and keeps the value in range)
      } else if (_patternPosition <= 74) {                                        // as the counter increases the number of LEDS that are not turned off decreases.
        for (int i = (_startIndex + 2); i < (_startIndex + _length); i++) {       //calculate the LED positions of the LED's tp turn off
          _ledString.setPixelColor((i % 6) + 1, off);                             // i goes from 2 to 6, calculating the remainder this will turn off LEDS 3, 4, 5, 6, and 1, LED #2 stays on
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);  // This function turns on all of the LED's even the ones that are already on
      } else if (_patternPosition <= 111) {
        for (int i = (_startIndex + 3); i < (_startIndex + _length); i++) {
          _ledString.setPixelColor((i % 6) + 1, off);  // i goes from 3 to 7, calculating the remainder this will turn off LEDS 4, 5, 6, and 1, LED #2 and #3 are left on
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);  // This function turns on all of the LED's even the ones that are already on
      } else if (_patternPosition <= 148) {
        for (int i = (_startIndex + 4); i < (_startIndex + _length); i++) {
          _ledString.setPixelColor((i % 6) + 1, off);  // i goes from 4 to 7, calculating the remainder this will turn off LEDS 5, 6, and 1, LED 2, 3 and 4 are left on
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);  // This function turns on all of the LED's even the ones that are already on
      } else if (_patternPosition <= 185) {
        for (int i = (_startIndex + 5); i < (_startIndex + _length); i++) {
          _ledString.setPixelColor((i % 6) + 1, off);  // i goes from 5 to 7, calculating the remainder this will turn off LEDS 6, and 1, LED 2, 3, 4 and 5 are left on
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);
      } else if (_patternPosition <= 222) {
        for (int i = (_startIndex + 6); i < (_startIndex + _length); i++) {
          _ledString.setPixelColor((i % 6) + 1, off);  // i goes from 6 to 7, calculating the remainder this will turn off LEDS 1, LED 2, 3, 4, 5, amd 6 are left on
        }
        _ledString.setPixelColor((_patternPosition % (_length - 1)) + 1, color);
      } else if (_patternPosition <= 259) {
        _ledString.setPixelColor(_startIndex + 1, color);  // Set LED #1 to on. LED 2, 3, 4, 5, amd 6 are already on
      } else if (_patternPosition <= 260) {
        _ledString.setPixelColor(_startIndex, color);  // Turn on the center LED
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void hga_flashing_red(unsigned long currentMillis, int updateInterval) {
    uint32_t color;  // initalize a color veriable
    uint32_t off;
    color = _ledString.Color(160, 0, 0, 0);                  // light red
    off = _ledString.Color(0, 0, 0, 0);                      // Turn off
    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition == 1) {
        for (int i = (_startIndex + 1); i < (_startIndex + _length); i++) {  // turn on all of the lights, except the first one in the pattern
          _ledString.setPixelColor(i, color);
        }
        _ledString.setPixelColor(_startIndex, off);  // turn off the first LED
        _patternPosition = 0;
      } else if (_patternPosition == 0) {
        for (int i = (_startIndex + 1); i < (_startIndex + _length); i++) {  // turn off all of the lights, except the first one in the pattern
          _ledString.setPixelColor(i, off);
        }
        _ledString.setPixelColor(_startIndex, color);  // turn on the first LED
        _patternPosition = 1;
      } else {
        _patternPosition = 0;
      }
      _previousMillis = currentMillis;  // when the pattern us updated record the time so we know when to update again.
    }
  }

  void purple_fire(unsigned long currentMillis, int updateInterval) {
    int randomBrightness;                                    //This determines the overall brightness of the LED strip
    uint32_t color;                                          // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      //Serial.println(random(_startIndex, (_startIndex + _length)));
      for (int i = (_startIndex); i < (_startIndex + _length); i++) {
        randomBrightness = random(0, 230);
        color = _ledString.Color(randomBrightness, 0, randomBrightness, 0);  // applies the random brightness to the entire strip as purple
        _ledString.setPixelColor(i, color);
      }
      _patternPosition = random(_startIndex, (_startIndex + _length));
      _previousMillis = currentMillis;
    }
  }

  void red_fire(unsigned long currentMillis, int updateInterval) {
    int randomBrightness;                                    //This determines the overall brightness of the LED strip
    uint32_t color;                                          // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      //Serial.println(random(_startIndex, (_startIndex + _length)));
      for (int i = (_startIndex); i < (_startIndex + _length); i++) {
        randomBrightness = random(0, 230);
        color = _ledString.Color(randomBrightness, 0, 0, 0);  // applies the random brightness to the entire strip as purple
        _ledString.setPixelColor(i, color);
      }
      _patternPosition = random(_startIndex, (_startIndex + _length));
      _previousMillis = currentMillis;
    }
  }

  void red_flicker(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                           // initalize a color veriable
    uint32_t color2;                          //
    color = _ledString.Color(50, 0, 0, 0);    // red
    color2 = _ledString.Color(100, 0, 0, 0);  // brighter red

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      if (_patternPosition % 2 == 1) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color);
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, color2);
        }
        _patternPosition++;
      }
      _previousMillis = currentMillis;
    }
  }

  void white_fire(unsigned long currentMillis, int updateInterval) {
    int randomBrightness;                                    //This determines the overall brightness of the LED strip
    uint32_t color;                                          // initalize a color veriable
    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated
      for (int i = (_startIndex); i < (_startIndex + _length); i++) {
        randomBrightness = random(0, 230);
        color = _ledString.Color(0, 0, 0, randomBrightness);  // applies the random brightness to the entire strip as white
        _ledString.setPixelColor(i, color);
      }
      _patternPosition = random(_startIndex, (_startIndex + _length));
      _previousMillis = currentMillis;
    }
  }

  void blue_booting(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                         // initalize a color veriable
    uint32_t color2;                        //
    color = _ledString.Color(0, 0, 50, 0);  // red
    color2 = _ledString.Color(0, 0, 0, 0);  // brighter red

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated

      if (_patternPosition % 2 == 0) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, _ledString.Color(0, 0, _patternPosition * 10, 0));
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, _ledString.Color(0, 0, _patternPosition * 5, 0));
        }
        _patternPosition++;
        if (_patternPosition >= 25) {
          _patternPosition = 24;
        }
      }
      _previousMillis = currentMillis;
    }
  }

  void white_booting(unsigned long currentMillis, int updateInterval) {
    uint32_t color;                         // initalize a color veriable
    uint32_t color2;                        //
    color = _ledString.Color(0, 0, 0, 0);   // red
    color2 = _ledString.Color(0, 0, 0, 0);  // brighter red

    if (currentMillis - _previousMillis > updateInterval) {  // calculate the time differnece and determine if the animation should be updated

      if (_patternPosition % 2 == 0) {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, _ledString.Color(0, 0, 0, _patternPosition * 5));
        }
        _patternPosition++;
      } else {
        for (int i = _startIndex; i < (_startIndex + _length); i++) {
          _ledString.setPixelColor(i, _ledString.Color(0, 0, 0, _patternPosition * 3));
        }
        _patternPosition++;
        if (_patternPosition >= 50) {
          _patternPosition = 24;
        }
      }
      _previousMillis = currentMillis;
    }
  }

  // *********************************************************************************************
  // -------------------------------- Cyclotron Specific Patterns --------------------------------
  // *********************************************************************************************

  int cycAfterlife(unsigned long currentMillis, int updateInterval, int position) {
    // the circiling pattern is being called as a function.
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t flash;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(200, 0, 0);   // Red
    color2 = _ledString.Color(100, 0, 0);   // Red, but dimmer
    color3 = _ledString.Color(75, 0, 0);    // Red, but dimmer
    color4 = _ledString.Color(20, 0, 0);    // Red, but dimmer
    flash = _ledString.Color(255, 255, 0);  // Yellow, like a flash
    off = _ledString.Color(0, 0, 0);        //off

    _patternPosition = position;

    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }

      randomPosition = random(_startIndex, (_startIndex + _length));  // pick a random number
      //Serial.println(_patternPosition);
      if (randomPosition == _patternPosition || randomPosition == _patternPosition + 1) {  // if that random number is within the 4 LEDs of the pattern
        _ledString.setPixelColor(randomPosition % _length, flash);                         // turn the LED yellow for a brief second
      }

      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - 7;  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }

  int cycAfterlifeBooting(unsigned long currentMillis, int updateInterval, int position) {
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t flash;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(200, 0, 0);   // Red
    color2 = _ledString.Color(100, 0, 0);   // Red, but dimmer
    color3 = _ledString.Color(75, 0, 0);    // Red, but dimmer
    color4 = _ledString.Color(20, 0, 0);    // Red, but dimmer
    flash = _ledString.Color(255, 255, 0);  // Yellow, like a flash
    off = _ledString.Color(0, 0, 0);        //off

    _patternPosition = position;
    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }

      randomPosition = random(_startIndex, (_startIndex + _length));  // pick a random number
      //Serial.println(_patternPosition);
      if (randomPosition == _patternPosition + 1) {                 // if that random number is within the 4 LEDs of the pattern
        _ledString.setPixelColor(randomPosition % _length, flash);  // turn the LED yellow for a brief second
      }

      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - (_patternPositionBoot % 48);  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
      if (_patternPositionBoot % 48 < 7) {
        _patternPositionBoot = _patternPositionBoot + 1;
      }
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }                           // end of cycAfterlifeBooting

  int cycMovie(unsigned long currentMillis, int updateInterval, int position) {
    // the circiling pattern is being called as a function.
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(100, 0, 0);  // Red
    color2 = _ledString.Color(200, 0, 0);  // Red, but dimmer
    color3 = _ledString.Color(75, 0, 0);   // Red, but dimmer
    color4 = _ledString.Color(25, 0, 0);   // Red, but dimmer
    off = _ledString.Color(0, 0, 0);       //off

    _patternPosition = position;

    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }
      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - 1;  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }

  int cycSlime(unsigned long currentMillis, int updateInterval, int position) {
    // the circiling pattern is being called as a function.
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(0, 100, 0);  // Gree
    color2 = _ledString.Color(0, 200, 0);  // Green, brighter
    color3 = _ledString.Color(0, 75, 0);   // Green, but dimmer
    color4 = _ledString.Color(0, 25, 0);   // Green, but dimmer
    off = _ledString.Color(0, 0, 0);       //off

    _patternPosition = position;

    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }
      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - 1;  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }

  int cycStasis(unsigned long currentMillis, int updateInterval, int position) {
    // the circiling pattern is being called as a function.
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t flash;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(0, 0, 200);   // Red
    color2 = _ledString.Color(0, 0, 100);   // Red, but dimmer
    color3 = _ledString.Color(0, 0, 75);    // Red, but dimmer
    color4 = _ledString.Color(0, 0, 20);    // Red, but dimmer
    flash = _ledString.Color(255, 255, 0);  // Yellow, like a flash
    off = _ledString.Color(0, 0, 0);        //off

    _patternPosition = position;

    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }

      randomPosition = random(_startIndex, (_startIndex + _length));  // pick a random number
      //Serial.println(_patternPosition);
      if (randomPosition == _patternPosition || randomPosition == _patternPosition + 1) {  // if that random number is within the 4 LEDs of the pattern
        _ledString.setPixelColor(randomPosition % _length, flash);                         // turn the LED yellow for a brief second
      }

      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - 7;  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }

  int cycMeson(unsigned long currentMillis, int updateInterval, int position) {
    // the circiling pattern is being called as a function.
    // local veriable definition
    uint32_t color1;  // pattern colours
    uint32_t color2;
    uint32_t color3;
    uint32_t color4;
    uint32_t flash;
    uint32_t off;
    int randomPosition;
    color1 = _ledString.Color(200, 200, 0);  // Red
    color2 = _ledString.Color(100, 100, 0);  // Red, but dimmer
    color3 = _ledString.Color(75, 75, 0);    // Red, but dimmer
    color4 = _ledString.Color(20, 20, 0);    // Red, but dimmer
    flash = _ledString.Color(0, 255, 0);     // Yellow, like a flash
    off = _ledString.Color(0, 0, 0);         //off

    _patternPosition = position;

    // Afterlife Effect
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      _ledString.setPixelColor((_patternPosition % _length), color1);  // Turn on the 4 LEDs for the pattern at the current pattern step.
      _ledString.setPixelColor((_patternPosition + 1) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 2) % _length, color2);
      _ledString.setPixelColor((_patternPosition + 3) % _length, color4);
      for (int i = 4; i <= 12; i++) {
        _ledString.setPixelColor((_patternPosition + i) % _length, off);  // turns off all of the LED's behind the 4 that are used for the pattern
      }

      randomPosition = random(_startIndex, (_startIndex + _length));  // pick a random number
      //Serial.println(_patternPosition);
      if (randomPosition == _patternPosition || randomPosition == _patternPosition + 1) {  // if that random number is within the 4 LEDs of the pattern
        _ledString.setPixelColor(randomPosition % _length, flash);                         // turn the LED yellow for a brief second
      }

      //Serial.println(_patternPosition % _length);  // debugging can be disabled
      _patternPosition = _patternPosition - 7;  // each time the pattern advances, it advanced by 7 LED's. This needs to be an odd number
      //cycLEDS.show();                                   // Show the ligts established above  // This will now be handled by the main loop
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    if (_patternPosition <= 10) {                         // Keep the animation smooth position by carrying over the remaining amout.
      _patternPosition = _patternPosition + _length - 2;  // adding the -2 keeps the pattern advancing "forward"
    }
    return _patternPosition;  // We will return the current position in the pattern to the main loop. This should help with transistion to another theme
  }


  // *********************************************************************************************
  // -------------------------------- Powercell Specific Patterns --------------------------------
  // *********************************************************************************************


  void powercellBootingNormal(unsigned long currentMillis, int updateInterval) {  // power cell booting animation. Fills in from the top down.

    uint32_t color;                          // a veriable to store the colour (defined below as "blue")
    uint32_t color2;                         // a veriable to store the colour (defined below as "dim blue")
    uint32_t off;                            // a variable to store the off colour (defined below as "off")
    color = _ledString.Color(0, 0, 50, 0);   // blue
    color2 = _ledString.Color(0, 0, 20, 0);  // dim blue
    off = _ledString.Color(0, 0, 0, 0);      // off

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation

      if (_patternPosition < _startIndex + _length) {
        for (int i = (_startIndex + _length - 1); i > _patternPosition; i--) {  // blank all of the LEDS above the _patternPositionBoot
          _ledString.setPixelColor(i, off);
        }
        _ledString.setPixelColor(_patternPositionBoot, color);  // turn on the LED that is the current position reduce the Pattern Posotion by 1

        if (_patternPositionBoot <= _patternPosition) {  // if the pattern position is less than the last LED lit,
          _patternPositionBoot = _startIndex + _length;  //  set it back to the top
          _patternPosition++;
          // Serial.print(" Pattern Position "); // for debugging
          // Serial.println(_patternPosition);  // for debugging
        }
        _patternPositionBoot--;  // reduce the position by one.
      } else if (_patternPosition >= _startIndex + _length) {
        if ((_patternPosition % 2) == 0) {
          for (int i = _startIndex; i < _startIndex + _length; i++) {
            _ledString.setPixelColor(i, color2);
          }
          _patternPosition++;
        } else {
          for (int i = _startIndex; i < _startIndex + _length; i++) {
            _ledString.setPixelColor(i, color);
          }
          _patternPosition++;
        }
      }
      _previousMillis = currentMillis;  // re-set the timing veriable
      //Serial.println(currentMillis - _previousMillis);
    }
  }

  int powercellBlue(unsigned long currentMillis, int updateInterval, int position) {

    uint32_t color;                         // a veriable to store the colour (defined below as "blue")
    uint32_t off;                           // a variable to store the off colour (defined below as "off")
    color = _ledString.Color(0, 0, 50, 0);  // blue
    off = _ledString.Color(0, 0, 0, 0);     // off

    _patternPosition = position;

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      if (_patternPosition >= (_startIndex + _length)) {
        _patternPosition = _startIndex;
        for (int i = _startIndex; i < (_startIndex + _length); i++) {  // blank all of the LEDS above the _patternPositionBoot
          _ledString.setPixelColor(i, off);
        }
      } else {
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }

      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    return _patternPosition;
  }  // end of powercellBlue

  int powercellGreen(unsigned long currentMillis, int updateInterval, int position) {

    uint32_t color;                         // a veriable to store the colour (defined below as "blue")
    uint32_t off;                           // a variable to store the off colour (defined below as "off")
    color = _ledString.Color(0, 40, 0, 0);  // blue
    off = _ledString.Color(0, 0, 0, 0);     // off

    _patternPosition = position;
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      if (_patternPosition >= (_startIndex + _length)) {
        _patternPosition = _startIndex;
        for (int i = _startIndex; i < (_startIndex + _length); i++) {  // blank all of the LEDS above the _patternPositionBoot
          _ledString.setPixelColor(i, off);
        }
      } else {
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    return _patternPosition;
  }  // end of powercellGreen

  int powercellYellow(unsigned long currentMillis, int updateInterval, int position) {

    uint32_t color;                          // a veriable to store the colour (defined below as "blue")
    uint32_t off;                            // a variable to store the off colour (defined below as "off")
    color = _ledString.Color(40, 40, 0, 0);  // yellow
    off = _ledString.Color(0, 0, 0, 0);      // off

    _patternPosition = position;
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      if (_patternPosition >= (_startIndex + _length)) {
        _patternPosition = _startIndex;
        for (int i = _startIndex; i < (_startIndex + _length); i++) {  // blank all of the LEDS above the _patternPositionBoot
          _ledString.setPixelColor(i, off);
        }
      } else {
        _ledString.setPixelColor(_patternPosition, color);
        _patternPosition++;
      }
      _previousMillis = currentMillis;  // re-set the timing veriable
    }
    return _patternPosition;
  }  // end of powercellGreen

  // This is also used for the HGA shutdown
  void powercellShutdown(unsigned long currentMillis, int updateInterval) {
    uint32_t off;
    off = _ledString.Color(0, 0, 0, 0);                      // off
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      if (_patternPositionBoot >= _startIndex) {
        _ledString.setPixelColor(_patternPositionBoot, off);
        _patternPositionBoot--;
      }
      _previousMillis = currentMillis;
    }
  }

  void dimmingshutdown(unsigned long currentMillis, int updateInterval) {
    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      if (_patternPositionBoot >= _startIndex) {
        _ledString.setBrightness((_patternPositionBoot - _startIndex) * (255 / _length));
        _patternPositionBoot--;
      }
      _previousMillis = currentMillis;
    }
  }

  void ledsreset() {
    _patternPosition = _startIndex;
    _patternPositionBoot = _startIndex + _length - 1;
    _ledString.setBrightness(255);  // Set the brightness back to full
    _previousMillis = 0;
  }

  // ******************************************************************************************
  // -------------------------------- firing Specific Patterns --------------------------------
  // ******************************************************************************************

  void firingnormal(unsigned long currentMillis, int updateInterval) {  // Update interval = 10 ms

    uint32_t white;
    uint32_t yellow;
    uint32_t blue;
    uint32_t orange;
    uint32_t off;
    int randomColor;
    white = _ledString.Color(0, 0, 0, 55);     // White
    yellow = _ledString.Color(255, 85, 0, 0);  // Red
    blue = _ledString.Color(0, 0, 255, 0);     // Blue
    orange = _ledString.Color(255, 85, 0, 0);  // Orange
    //color4 = _ledString.Color(255, 0, 0, 0); // Red
    //color5 = _ledString.Color(0, 0, 255, 0); // Blue
    off = _ledString.Color(0, 0, 0, 0);  // Off

    uint32_t colorArray[7] = { white, yellow, orange, off, blue, blue, blue };

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      for (int i = _startIndex; i < (_startIndex + _length); i++) {
        randomColor = random(0, 7);  // pick a random number 0, 1, 2, 3, 4, 5, 6)
        _ledString.setPixelColor(i, colorArray[randomColor]);
      }
      _previousMillis = currentMillis;
    }
  }

  void firingslime(unsigned long currentMillis, int updateInterval) {  // Update interval = 10 ms

    int randomColor;
    // White (dim), Green(bright), Green (dimmer)
    uint32_t whitedim;
    uint32_t green;
    uint32_t greendim;
    whitedim = _ledString.Color(0, 0, 0, 50);
    green = _ledString.Color(0, 255, 0, 0);
    greendim = _ledString.Color(64, 128, 0, 0);

    uint32_t colorArray[3] = { whitedim, green, greendim };

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      for (int i = _startIndex; i < (_startIndex + _length); i++) {
        randomColor = random(0, 3);  // pick a random number 0, 1 or 2)
        _ledString.setPixelColor(i, colorArray[randomColor]);
      }
      _previousMillis = currentMillis;
    }
  }

  void firingstasis(unsigned long currentMillis, int updateInterval) {  // Update interval = 10 ms

    int randomColor;
    // White (dim), Green(bright), Green (dimmer)
    uint32_t whitedim;
    uint32_t blue;
    uint32_t bluedim;
    whitedim = _ledString.Color(0, 0, 0, 50);
    blue = _ledString.Color(0, 0, 255, 0);
    bluedim = _ledString.Color(0, 64, 128, 0);

    uint32_t colorArray[3] = { whitedim, blue, bluedim };

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      for (int i = _startIndex; i < (_startIndex + _length); i++) {
        randomColor = random(0, 3);  // pick a random number 0, 1 or 2)
        _ledString.setPixelColor(i, colorArray[randomColor]);
      }
      _previousMillis = currentMillis;
    }
  }

  void firingmeson(unsigned long currentMillis, int updateInterval) {  // Update interval = 10 ms

    int randomColor;
    // White (dim), Green(bright), Green (dimmer)
    uint32_t whitedim;
    uint32_t yellow;
    uint32_t orangedim;
    whitedim = _ledString.Color(0, 0, 0, 50);
    yellow = _ledString.Color(255, 255, 0, 0);
    orangedim = _ledString.Color(128, 64, 0, 0);

    uint32_t colorArray[3] = { whitedim, yellow, orangedim };

    if (currentMillis - _previousMillis > updateInterval) {  // Check to see if its time to update the animation
      for (int i = _startIndex; i < (_startIndex + _length); i++) {
        randomColor = random(0, 3);  // pick a random number 0, 1 or 2)
        _ledString.setPixelColor(i, colorArray[randomColor]);
      }
      _previousMillis = currentMillis;
    }
  }

};  // end of PUBLIC

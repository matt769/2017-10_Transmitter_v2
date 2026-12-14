#include "Receiver.h"

constexpr uint8_t pinRadioCE = 25;  // RF24 enable
constexpr uint8_t pinRadioCSN = 26; // SPI Chip Select
Receiver receiver(pinRadioCE, pinRadioCSN);
uint32_t receiverLast = 0;
constexpr uint32_t receiverFreq = 50;
bool newRxData;

void setup() {
  // The radio uses the default pins for SPI (SPI0)
  //  change them here if required
  // e.g. SPI.setSCK(27);
}

void loop() {
  // Check for data periodically and call the arming procedure if we're receiving data but radio is not armed
  //  or handle the input if radio is armed
  if (millis() - receiverLast >= receiverFreq) {
    receiverLast += receiverFreq;
    newRxData = receiver.checkForNewData(); 
    if (newRxData) {
      if (!receiver.armed()) {
        receiver.armingProcedure();
      } else {
        // Do something with the input
          receiver.getThrottle();
          receiver.getYaw();
          receiver.getControlBit(2);
      }
    }
    newRxData = false;
  }

  if (!receiver.checkHeartbeat()) {
    if (receiver.armed()) {
      // handle loss of radio input here
    }
  }


}













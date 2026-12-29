# Arduino. Smart Cage — Dumb Bird

I built this Arduino Uno prototype to operate my budgie’s cage door with two buttons on an infrared remote. A serial interface lets me test the same movement logic without the remote.

| Production Environment | Enterprise Architecture |
| --- | --- |
| ![Production Environment](Production%20Environment.jpg) | ![Enterprise Architecture](Enterprise%20Architecture.jpg) |

| Product Owner Waiting for Release | Lead QA Engineer |
| --- | --- |
| ![Product Owner Waiting for Release](Product%20Owner%20Waiting%20for%20Release.jpg) | ![Lead QA Engineer](Lead%20QA%20Engineer.jpg) |

## From a button press to motion

The [firmware](CageDoor/CageDoor.ino) accepts NEC frames at address `0x00`. Button **1** (`0x0C`) requests 90° open. Button **0** (`0x16`) requests 0° closed. Repeat frames are ignored.

The loop checks for new commands while moving the SG90 one degree every 10 ms. Reversing direction starts from the current software angle. After 600 ms at the target, the controller detaches the servo signal and drives D9 low.

EEPROM byte 0 records the requested angle as soon as a command arrives. A reset during travel can therefore restore the target before the mechanism reaches it. The prototype has no position or obstruction sensor.

## Bench setup

Open [CageDoor.ino](CageDoor/CageDoor.ino) in Arduino IDE, select Arduino Uno and install IRremote 4.x and Servo. EEPROM comes with the AVR core. The IR receiver output connects to D11 and the servo signal to D9. Use a common ground.

Test with the linkage disconnected and the bird away from the mechanism. Open Serial Monitor at 9600 baud and look for `Ready v3`. Check the travel limits before connecting the linkage.

## Manual test plan

These are expected results for bench verification.

| Input or condition | Expected behavior |
| --- | --- |
| Send `1`, then `0` after travel | Serial prints OPEN then CLOSE. The commanded angle reaches 90° then 0°. |
| Send `0` halfway through opening | Direction reverses on the next scheduled step. |
| Hold a remote button | NEC repeat frames do not restart the motion timer. |
| Send another NEC command or address | Serial reports the other button. The target stays unchanged. |
| Send a decoded non-NEC frame | Serial prints noise. The target stays unchanged. |
| Reset after an open command | The controller commands 90° from EEPROM. |
| Boot with EEPROM byte 0 set to 255 | The servo stays detached until a valid command arrives. |
| Probe D9 after travel | Pulses stop after the 600 ms hold and D9 stays low. |

# Rover & Arm Console

ESP8266-based rover with a geared robotic arm, controlled over WiFi.

### How to use
1. Upload `RoverArm.ino` to ESP8266 (NodeMCU)
2. Connect to WiFi: `RoverArm_AP`
3. Password: `12345678`
4. Open browser: `192.168.4.1`

### Controls
- **Wheels:** Forward / Backward / Left / Right / Stop
- **Arm:** Up / Down / Open / Close / Stop

### Pins
- Wheels: D1, D2, D5, D6
- Arm: D7, D8 (Up/Down), D3, D4 (Gripper)

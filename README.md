# ESP32 Internet Web Radio

## 1. Project Overview

This project aims to develop a simple Internet Web Radio based on the **ESP32-S3 microcontroller**, using an external I2S audio amplifier to drive a passive loudspeaker.

The initial version is designed as a basic, standalone Internet radio device. It connects to a Wi-Fi network, retrieves an Internet audio stream and plays it through an 8-ohm loudspeaker.

The primary goal of this first implementation is to validate the hardware architecture and establish a reliable audio streaming system.

This initial version intentionally does not include any physical user controls.

## 2. Hardware Components

The system is based on the following components:

| Component | Description |
|---|---|
| ESP32 DevKitC-1-N16R8 S3 | Main microcontroller board |
| MAX98357 | I2S digital audio amplifier |
| 8-ohm loudspeaker | Audio output |
| Wi-Fi network | Internet connectivity |
| Power supply | Power source for the electronics |

### 2.1 ESP32 DevKitC-1-N16R8 S3

The ESP32-S3 development board is the main processing unit.

Its responsibilities include:

- Connecting to the configured Wi-Fi network.
- Establishing an Internet connection.
- Receiving and decoding the Internet audio stream.
- Sending digital audio data to the MAX98357 amplifier through the I2S interface.

### 2.2 MAX98357 I2S Amplifier

The MAX98357 is a digital Class-D audio amplifier with an integrated I2S interface.

It receives digital audio samples from the ESP32 and converts them into an amplified analog signal suitable for driving a passive loudspeaker.

The amplifier is connected to an 8-ohm loudspeaker.

### 2.3 Loudspeaker

The audio output device is a passive loudspeaker with an impedance of 8 ohms.

The loudspeaker is connected directly to the MAX98357 output terminals.

## 3. System Architecture

The overall system follows this signal path:

```text
              INTERNET
                  |
                  |
             Wi-Fi Router
                  |
                  |
          ESP32 DevKitC-1
              ESP32-S3
                  |
                  |
             I2S Interface
                  |
                  |
             MAX98357
           Audio Amplifier
                  |
                  |
           8-ohm Speaker
```

The ESP32 handles network connectivity, audio streaming and digital audio processing.

The MAX98357 handles audio amplification, while the loudspeaker converts the amplified electrical signal into sound.

## 4. Software Architecture

The firmware running on the ESP32 is responsible for the complete operation of the radio.

The main software functions are:

1. Initialize the ESP32 hardware.
2. Initialize the I2S audio interface.
3. Connect to the configured Wi-Fi network.
4. Establish a connection to the selected Internet radio stream.
5. Receive the audio stream.
6. Decode the audio data, if required by the selected streaming format.
7. Forward the decoded audio samples to the MAX98357 through I2S.
8. Maintain continuous audio playback.

The firmware should also handle basic connection errors and attempt to reconnect if the Wi-Fi or audio stream connection is interrupted.

## 5. Wi-Fi Configuration

In this initial version, Wi-Fi credentials are embedded directly in the firmware source code.

const char* ssid     = "IntelligentCPS1";
const char* password = "wella123456";
const char* url      = "http://icecast.unitedradio.it/Radio105.mp3"

The ESP32 automatically connects to the configured Wi-Fi network during startup.

No configuration interface, captive portal or external provisioning mechanism is provided.

**Important:** Hardcoding Wi-Fi credentials is acceptable for an initial prototype, but it is not recommended for a production device or for publicly distributed source code.

## 6. Initial Functional Specification

The first version implements a minimal set of functions.

### Supported features

- Automatic startup.
- Automatic Wi-Fi connection.
- Internet radio streaming.
- Digital audio output through the I2S interface.
- Audio amplification through the MAX98357.
- Playback through an 8-ohm loudspeaker.
- Basic error handling and connection recovery.

### Features intentionally excluded

The initial version does not provide:

- Physical ON/OFF control.
- Physical volume adjustment.
- Volume control through buttons or rotary encoders.
- Display or graphical user interface.
- Local web-based configuration.
- Wi-Fi credential configuration at runtime.
- Station selection through physical controls.
- Remote control functionality.

The device is intended to start operating automatically when powered on.

## 7. Startup and Operating Sequence

The expected operating sequence is:

1. The device receives power.
2. The ESP32 starts executing the firmware.
3. The I2S interface is initialized.
4. The ESP32 connects to the predefined Wi-Fi network.
5. The firmware connects to the configured Internet radio stream.
6. Audio data is received and processed.
7. Digital audio is transmitted to the MAX98357.
8. The amplifier drives the 8-ohm loudspeaker.

Once playback starts, the radio operates autonomously without requiring user interaction.

## 8. Hardware Design Considerations

The following aspects must be considered during hardware integration:

- The ESP32 and MAX98357 must share a common ground.
- The I2S signals must be connected to the appropriate GPIO pins.
- The selected GPIO pins must be compatible with the ESP32-S3 board configuration.
- The MAX98357 must receive a suitable power supply.
- The loudspeaker must be connected to the amplifier output.
- The amplifier power supply must be capable of providing sufficient current during audio playback.
- Proper decoupling and power supply filtering should be considered to reduce audio noise.

The exact GPIO assignment and power supply configuration will be defined during the hardware implementation.

## 9. Initial Project Limitations

This first implementation is intended as a proof of concept rather than a finished consumer product.

Its main limitations are:

- Wi-Fi credentials are fixed in the firmware.
- The radio station or streaming URL is predefined.
- There is no physical power switch or dedicated user interface.
- Volume adjustment is not available through manual controls.
- The device requires an external power interruption to be completely switched off.

These limitations are intentional and will be addressed in future development stages.

## 10. Possible Future Developments

Future versions may introduce additional features, including:

- Physical ON/OFF button.
- Rotary encoder or push buttons for volume adjustment.
- Station selection and preset management.
- Small OLED or LCD display.
- Web-based configuration interface.
- Runtime Wi-Fi provisioning.
- Multiple Internet radio stations.
- Remote control through a local web interface.
- Automatic reconnection and improved streaming recovery.
- Persistent configuration storage using ESP32 NVS.

## 11. Project Scope

The scope of this initial project is limited to building a working Internet radio using:

- ESP32 DevKitC-1-N16R8 S3 as the main controller.
- MAX98357 as the I2S audio amplifier.
- An 8-ohm passive loudspeaker as the audio output.
- Wi-Fi connectivity with credentials embedded in the firmware.
- Automatic startup and playback without manual controls.

The main objective is to achieve stable Internet audio streaming and reliable sound reproduction before introducing additional hardware and software features.

---

**Project status:** Initial prototype / Version 1.0

**Development phase:** Hardware validation and basic firmware implementation

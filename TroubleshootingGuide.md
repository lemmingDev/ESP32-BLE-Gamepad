# Based on common issues reported by users:

Controller behaves differently after a library update? Check [Compatibility Options](docs/Compatibility.md): it lists every setting that brings back an earlier release's behaviour.

## Compile Errors After Updating to arduino-esp32 4.x:
Symptom: After updating the "esp32" board package to 4.0.0 or newer, sketches that built fine on 3.x stop compiling, with errors inside NimBLE-Arduino such as ``'struct ble_npl_event' has no member named 'event'`` (in ``ble_hs_periodic_sync.c``).

Cause: arduino-esp32 4.x is built on ESP-IDF 6, which changed the Bluetooth configuration that NimBLE-Arduino relies on. NimBLE-Arduino releases before 2.6.0 do not build against it. ESP32-BLE-Gamepad's own code is unchanged.

Solution:
- Update NimBLE-Arduino to 2.6.0 or newer ("Tools" -> "Manage Libraries..." -> "NimBLE-Arduino" by h2zero). PlatformIO: ``h2zero/NimBLE-Arduino@^2.6.0``.
- NimBLE-Arduino 2.6.0+ still works on arduino-esp32 3.x and 2.x, so you don't need to downgrade the board package.
- If you set ``CONFIG_BT_NIMBLE_EXT_ADV`` yourself (extended advertising), NimBLE-Arduino 2.6.0 renamed it to ``MYNEWT_VAL_BLE_EXT_ADV``. This library doesn't use extended advertising.

## Configuration Changes Not Taking Effect:
Symptom: Updated configurations (e.g., button count, button mappings, device name, HID settings) are not reflected when reconnecting to the host device.  

Cause: Many host operating systems cache Bluetooth device characteristics (e.g., device name, button configurations, and HID descriptors) for faster reconnections. When the ESP32 configuration changes, the cached data may no longer match the updated settings, leading to inconsistencies.  

Solution:
- If you modify the BLE Gamepad configuration, such as device name, device features, button count, axes count or button assignments, you must remove the previously paired connection from the host device (PC, mobile, or console).
- Go to the host's Bluetooth settings, locate the ESP32 device, and select "Remove," "Delete," "Unpair," or "Forget."
- Restart both the ESP32 and the host device, then re-pair them to ensure the updated configuration is applied.
- Ensure you're actually using a custom configuration with ``bleGamepad.begin(&bleGamepadConfig);`` as shown in the CharacteristicsConfiguration.ino example

## Button Mapping Issues:
Symptom: Buttons not responding as expected or incorrect button assignments.  

Solution:
- Review the button mapping configuration in your code.
- Ensure that each button is correctly assigned according to the library's documentation.

## Unity Input System Crashes or Mirrored Hat Switches:
Symptom: Unity crashes when connecting a Generic mode gamepad, or multiple hat switches mirror each other's inputs (Unity Input System versions prior to `1.20.0`).

Solution:
- Update to 0.9.1 or newer, where each hat switch has its own descriptor by default. Check that the sketch doesn't call `setSeparateHatDescriptors(false)` or build with `-DBLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS=0`.
- Because this changes the HID report descriptor, forget/unpair the device on the host OS and re-pair after flashing.

## Hat Switches Wrong After Updating to 0.9.1:
Symptom: After updating from 0.9.0 or earlier, a Generic mode gamepad's hat switches are missing, stuck, or read as the wrong directions.

Cause: 0.9.1 changes the hat switch layout in the HID report descriptor (see [Compatibility Options](docs/Compatibility.md#setseparatehatdescriptors)). Hosts cache the descriptor from the first pairing.

Solution:
- Forget/unpair the device on the host OS and pair it again.
- If the hats are still wrong after pairing again, restore the 0.9.0 layout before calling `bleGamepad.begin(&bleGamepadConfig);`, and [open an issue](https://github.com/lemmingDev/ESP32-BLE-Gamepad/issues) that names the host and the app:
  ```cpp
  bleGamepadConfig.setSeparateHatDescriptors(false);
  ```

## Connection Problems:
Symptom: The ESP32 device does not appear on the PC and/or is visible on mobile devices.  

Solution:
- Verify that your PC's Bluetooth drivers are up to date.
- Additionally, ensure that the ESP32 is not already paired with another device, which might prevent it from appearing on the PC.
  - See ForcePairingMode.ino example for the 3 different methods of dealing with this
- ESP32-S2 Series has no Bluetooth
- ESP32, ESP32-C3 and ESP32-S3 series have been tested to work

## Custom Configuration Challenges:
Symptom: Difficulties in setting up a custom configuration for the gamepad.  

Solution:
- Refer to the library's examples and documentation to understand the correct procedures for custom configurations.
- Ensure that all parameters are set correctly and that there are no conflicts in the configuration.
- Ensure you're actually using a custom configuration with ``bleGamepad.begin(&bleGamepadConfig);`` as shown in the CharacteristicsConfiguration.ino example

## Multiple Device Pairing Issues:
Symptom: Inability to pair multiple devices simultaneously.

Solution:
- Update your ESP32-BLE-Gamepad and NimBLE-Arduino libraries to the latest versions
- Try setting different PID values, though this shouldn't be needed

## Bonded Host Fails to Reconnect:
Symptom: The gamepad pairs and works the first time, but after a disconnect (host or ESP32 rebooted, out of range, turned off and on) the bonded host connects and drops the link again within a few seconds, over and over, until the pairing is removed and redone. Seen with Raspberry Pi (Broadcom) controllers; any host whose Bluetooth controller supports the LL Connection Parameters Request procedure can hit it.

Cause: Earlier releases asked the host for low-latency connection parameters the moment the link came up. On a reconnect, such a host starts link encryption with the stored keys straight away. The two link-layer procedures collide, encryption never completes, and the host gives up on the link (in ``btmon`` on Linux: an encryption timeout, then a disconnect). The ESP32 itself keeps running; nothing crashes.

Fix: The library now asks for the connection parameters only after the link is encrypted. On the HIL rig this took the Raspberry Pi reconnect from failing every time to 9 of 9, with no change on the other hosts tested (Linux/BlueZ with a Realtek dongle, Bluepad32). Found with the HIL rig, see [HilTesting.md](HilTesting.md).

If it now misbehaves for you:
- Symptom after the change: a host keeps its own, slower connection interval (higher input latency), or a host that worked before no longer connects.
- Switch back to the old timing in the sketch, before ``begin()``:
  ```cpp
  bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::OnConnect);   // earlier releases' behaviour
  // or
  bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::Never);       // leave the host's parameters alone
  bleGamepad.begin(&bleGamepadConfig);
  ```
- Or for a whole build (PlatformIO), without touching sketches: ``build_flags = -DBLE_GAMEPAD_CONN_PARAMS_REQUEST=1`` (0 = after encryption, the default; 1 = on connect; 2 = never).
- Please open an issue naming the host (OS, version, Bluetooth chip or dongle) and, if you can, a ``btmon`` capture or the ESP32 log with ``CORE_DEBUG_LEVEL=4``.

A related, separate issue, still being investigated: once the ESP32's bond store is full (several hosts paired over time), a newly paired host may pair but get no input. Deleting the bonds on the ESP32 (``bleGamepad.deleteAllBonds()``, see ForcePairingMode.ino) clears it.

## Slow or Inconsistent Connections:
Symptom: The ESP32 takes a long time to connect or fails to connect intermittently.  

Solution:
- Ensure that the ESP32 is in close proximity to the host device to avoid signal interference.
- Check for any power supply issues; unstable power can affect Bluetooth performance.
- Update the ESP32 firmware and the BLE-Gamepad library to the latest versions, as updates often include connectivity improvements.
- Try setting a stronger TX power level (9 is the highest) as shown in example CharacteristicsConfiguration.ino

## High Latency or Unresponsive Controls:
Symptom: Noticeable delay between input on the gamepad and action on the host device.  

Solution:
- Optimize the code to reduce any delays in the loop handling the gamepad inputs.
- Minimize the use of delay functions in the code, as they can introduce latency.
- Ensure that the BLE connection interval is set appropriately for low-latency communication.

On a Mac, an original ESP32 (not C3 or S3) that reconnected to a bonded Mac can lag about a third of a second on every press, for as long as the connection lasts. 0.9.1 sometimes asks for connection parameters before `onConnect`, and macOS then sets a peripheral latency that the original ESP32 waits out. From 0.9.2 the original ESP32 waits for `onConnect` before it asks (`setConnParamsWaitForConnect()`, on by default there; see [Compatibility Options](docs/Compatibility.md#setconnparamswaitforconnect)). On 0.9.1, disconnecting and reconnecting usually clears it. If a host misbehaves with 0.9.2 on an original ESP32, try `bleGamepadConfig.setConnParamsWaitForConnect(false);` and open an issue.

## Pin Functionality Issues:
Symptom: Certain GPIO pins not working as intended for button inputs or analog readings.  

Solution:
- Consult the ESP32 pinout to ensure that the selected pins support the desired functions.
- Avoid using pins that are reserved or have dual functions that might interfere with input readings.
- Test the pins independently to confirm their functionality before integrating them into the gamepad setup.
- Pinouts:
  - [ESP32](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/gpio.html)
  - [ESP32-C3](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/peripherals/gpio.html)
  - [ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/gpio.html)

## Device Name:
Symptom: Name in testing software is generic such as '8 axis 16 button device with hat switch'.  

Solution: **Linux**:
- Please contribute method if you know how

Solution: **Windows**: You need to change a registry entry if you want that name changed

**Custom display name by means of the Windows registry editor (Windows only)**

- Open the "registry editor" (regedit.exe) with user privileges (not administrator).
- Navigate to the following folder (registry key):
      HKEY_CURRENT_USER\System\CurrentControlSet\Control\MediaProperties\PrivateProperties\Joystick\OEM
- Inside that folder, locate the subfolder (registry key) for your device.
- Those keys are named using this pattern: "VID -hex number- &PID -hex number- ", where "VID" means "vendor identifier" and "PID" means "product identifier". Together, they are a (plug-and-play) hardware identifier (ID). - The default hardware ID set in this project is "VID_E502&PID_BBAB".
- Double-click (edit) the value "OEMName".
- Set a custom display name and hit "enter".
- NOTE: Info taken from [here](https://github.com/afpineda/OpenSourceSimWheelESP32/blob/main/doc/RenameDeviceWin_en.md#why-all-this-mess)

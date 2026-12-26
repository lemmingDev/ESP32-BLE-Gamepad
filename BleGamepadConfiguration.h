#ifndef ESP32_BLE_GAMEPAD_CONFIG_H
#define ESP32_BLE_GAMEPAD_CONFIG_H

#define POSSIBLESPECIALBUTTONS 8
#define POSSIBLEAXES 8
#define POSSIBLESIMULATIONCONTROLS 5

#include <Arduino.h>

#define CONTROLLER_TYPE_JOYSTICK 0x04
#define CONTROLLER_TYPE_GAMEPAD 0x05
#define CONTROLLER_TYPE_MULTI_AXIS 0x08

#define BUTTON_1 0x1
#define BUTTON_2 0x2
#define BUTTON_3 0x3
#define BUTTON_4 0x4
#define BUTTON_5 0x5
#define BUTTON_6 0x6
#define BUTTON_7 0x7
#define BUTTON_8 0x8

#define BUTTON_9 0x9
#define BUTTON_10 0xa
#define BUTTON_11 0xb
#define BUTTON_12 0xc
#define BUTTON_13 0xd
#define BUTTON_14 0xe
#define BUTTON_15 0xf
#define BUTTON_16 0x10

#define BUTTON_17 0x11
#define BUTTON_18 0x12
#define BUTTON_19 0x13
#define BUTTON_20 0x14
#define BUTTON_21 0x15
#define BUTTON_22 0x16
#define BUTTON_23 0x17
#define BUTTON_24 0x18

#define BUTTON_25 0x19
#define BUTTON_26 0x1a
#define BUTTON_27 0x1b
#define BUTTON_28 0x1c
#define BUTTON_29 0x1d
#define BUTTON_30 0x1e
#define BUTTON_31 0x1f
#define BUTTON_32 0x20

#define BUTTON_33 0x21
#define BUTTON_34 0x22
#define BUTTON_35 0x23
#define BUTTON_36 0x24
#define BUTTON_37 0x25
#define BUTTON_38 0x26
#define BUTTON_39 0x27
#define BUTTON_40 0x28

#define BUTTON_41 0x29
#define BUTTON_42 0x2a
#define BUTTON_43 0x2b
#define BUTTON_44 0x2c
#define BUTTON_45 0x2d
#define BUTTON_46 0x2e
#define BUTTON_47 0x2f
#define BUTTON_48 0x30

#define BUTTON_49 0x31
#define BUTTON_50 0x32
#define BUTTON_51 0x33
#define BUTTON_52 0x34
#define BUTTON_53 0x35
#define BUTTON_54 0x36
#define BUTTON_55 0x37
#define BUTTON_56 0x38

#define BUTTON_57 0x39
#define BUTTON_58 0x3a
#define BUTTON_59 0x3b
#define BUTTON_60 0x3c
#define BUTTON_61 0x3d
#define BUTTON_62 0x3e
#define BUTTON_63 0x3f
#define BUTTON_64 0x40

#define BUTTON_65 0x41
#define BUTTON_66 0x42
#define BUTTON_67 0x43
#define BUTTON_68 0x44
#define BUTTON_69 0x45
#define BUTTON_70 0x46
#define BUTTON_71 0x47
#define BUTTON_72 0x48

#define BUTTON_73 0x49
#define BUTTON_74 0x4a
#define BUTTON_75 0x4b
#define BUTTON_76 0x4c
#define BUTTON_77 0x4d
#define BUTTON_78 0x4e
#define BUTTON_79 0x4f
#define BUTTON_80 0x50

#define BUTTON_81 0x51
#define BUTTON_82 0x52
#define BUTTON_83 0x53
#define BUTTON_84 0x54
#define BUTTON_85 0x55
#define BUTTON_86 0x56
#define BUTTON_87 0x57
#define BUTTON_88 0x58

#define BUTTON_89 0x59
#define BUTTON_90 0x5a
#define BUTTON_91 0x5b
#define BUTTON_92 0x5c
#define BUTTON_93 0x5d
#define BUTTON_94 0x5e
#define BUTTON_95 0x5f
#define BUTTON_96 0x60

#define BUTTON_97 0x61
#define BUTTON_98 0x62
#define BUTTON_99 0x63
#define BUTTON_100 0x64
#define BUTTON_101 0x65
#define BUTTON_102 0x66
#define BUTTON_103 0x67
#define BUTTON_104 0x68

#define BUTTON_105 0x69
#define BUTTON_106 0x6a
#define BUTTON_107 0x6b
#define BUTTON_108 0x6c
#define BUTTON_109 0x6d
#define BUTTON_110 0x6e
#define BUTTON_111 0x6f
#define BUTTON_112 0x70

#define BUTTON_113 0x71
#define BUTTON_114 0x72
#define BUTTON_115 0x73
#define BUTTON_116 0x74
#define BUTTON_117 0x75
#define BUTTON_118 0x76
#define BUTTON_119 0x77
#define BUTTON_120 0x78

#define BUTTON_121 0x79
#define BUTTON_122 0x7a
#define BUTTON_123 0x7b
#define BUTTON_124 0x7c
#define BUTTON_125 0x7d
#define BUTTON_126 0x7e
#define BUTTON_127 0x7f
#define BUTTON_128 0x80

#define DPAD_CENTERED 0
#define DPAD_UP 1
#define DPAD_UP_RIGHT 2
#define DPAD_RIGHT 3
#define DPAD_DOWN_RIGHT 4
#define DPAD_DOWN 5
#define DPAD_DOWN_LEFT 6
#define DPAD_LEFT 7
#define DPAD_UP_LEFT 8

#define HAT_CENTERED 0
#define HAT_UP 1
#define HAT_UP_RIGHT 2
#define HAT_RIGHT 3
#define HAT_DOWN_RIGHT 4
#define HAT_DOWN 5
#define HAT_DOWN_LEFT 6
#define HAT_LEFT 7
#define HAT_UP_LEFT 8

#define X_AXIS 0
#define Y_AXIS 1
#define Z_AXIS 2
#define RX_AXIS 3
#define RY_AXIS 4
#define RZ_AXIS 5
#define SLIDER1 6
#define SLIDER2 7

#define RUDDER 0
#define THROTTLE 1
#define ACCELERATOR 2
#define BRAKE 3
#define STEERING 4

#define START_BUTTON 0
#define SELECT_BUTTON 1
#define MENU_BUTTON 2
#define HOME_BUTTON 3
#define BACK_BUTTON 4
#define VOLUME_INC_BUTTON 5
#define VOLUME_DEC_BUTTON 6
#define VOLUME_MUTE_BUTTON 7

#define POWER_STATE_UNKNOWN 0         // 0b00
#define POWER_STATE_NOT_SUPPORTED 1   // 0b01
#define POWER_STATE_NOT_PRESENT 2     // 0b10
#define POWER_STATE_NOT_DISCHARGING 2 // 0b10
#define POWER_STATE_NOT_CHARGING 2    // 0b10
#define POWER_STATE_GOOD 2            // 0b10
#define POWER_STATE_PRESENT 3         // 0b11
#define POWER_STATE_DISCHARGING 3     // 0b11
#define POWER_STATE_CHARGING 3        // 0b11
#define POWER_STATE_CRITICAL 3        // 0b11

// Gamepad mode: determines VID/PID, HID report descriptor, and output protocol.
// Runtime switching is not possible (VID/PID and HID descriptor are set once at
// begin()), so this is effectively a compile-time choice via configuration.
enum class GamepadMode : uint8_t
{
    Generic = 0,      // Classic HID gamepad (default)
    SInput = 1,       // SInput protocol (SDL3 hidapi)
    XInputOneS = 2,   // Xbox One S — VID 0x045E, PID 0x02FD (broad Linux compat)
    XInputSeriesX = 3 // Xbox Series X — VID 0x045E, PID 0x0B13 (Share button)
};

// When the gamepad asks the host for low-latency connection parameters
// (7.5-8.75 ms interval, slave latency 0, 6 s supervision timeout).
//   AfterEncryption (default): once the link is encrypted. A bonded host that
//       re-encrypts the moment it reconnects (Raspberry Pi / Broadcom and other
//       controllers that support the LL Connection Parameters Request procedure)
//       is not interrupted mid-encryption.
//   OnConnect: as soon as the link comes up, the behaviour of earlier releases.
//       Try this if a host keeps a slow interval after this change.
//   Never: leave the host's own connection parameters alone.
// See TroubleshootingGuide.md "Bonded Host Fails to Reconnect".
enum class ConnParamsRequest : uint8_t
{
    AfterEncryption = 0,
    OnConnect = 1,
    Never = 2
};

// Build-wide default for setConnParamsRequest(), for when changing every sketch
// is not practical, e.g. PlatformIO: build_flags = -DBLE_GAMEPAD_CONN_PARAMS_REQUEST=1
// (0 = AfterEncryption, 1 = OnConnect, 2 = Never).
#ifndef BLE_GAMEPAD_CONN_PARAMS_REQUEST
#define BLE_GAMEPAD_CONN_PARAMS_REQUEST 0
#endif

// Build-wide default for setConnParamsWaitForConnect(), for when changing every sketch is
// not practical, e.g. PlatformIO: build_flags = -DBLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT=0
// 1 = with AfterEncryption, never ask before onConnect: when a bonded host's re-encryption
// completes first, the request waits for onConnect. The default on the original ESP32, where
// a request sent earlier can leave macOS on a connection with peripheral latency 22, which that
// chip's controller waits out with input queued (~340 ms input lag). 0 = ask as soon as the
// link is encrypted, as in 0.9.1; the default on the ESP32-C3, -S3 and others, which are
// fastest on that connection.
#ifndef BLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT
#if defined(CONFIG_IDF_TARGET_ESP32)
#define BLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT 1
#else
#define BLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT 0
#endif
#endif

// Build-wide default for setSInputRequestSecurity(), for when changing every sketch
// is not practical, e.g. PlatformIO: build_flags = -DBLE_GAMEPAD_SINPUT_REQUEST_SECURITY=0
// (1 = ask each host to pair as it connects, the default; 0 = don't, as in 0.8.0).
#ifndef BLE_GAMEPAD_SINPUT_REQUEST_SECURITY
#define BLE_GAMEPAD_SINPUT_REQUEST_SECURITY 1
#endif

// Build-wide default for setSeparateHatDescriptors(), for builds where editing every sketch
// is not practical, e.g. PlatformIO: build_flags = -DBLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS=0
// 1 = each hat switch is a 4-bit field plus 4 bits of padding in its own Physical collection
// (the default: fixes Unity's Input System before 1.20.0, and Windows resolving every hat to
// the first). 0 = the 0.9.0 layout: 8-bit hat fields sharing one Physical collection.
#ifndef BLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS
#define BLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS 1
#endif

// SDL's hidapi driver only recognizes SInput (https://github.com/HandHeldLegend/SInput-HID)
// devices advertising this exact VID/PID pair (hardcoded allowlist, not negotiated) -- see
// GattVsHid.md. setEnableSInput(true) sets these automatically; call setVid()/setPid()
// afterwards if you need to override them.
#define SINPUT_USB_VID 0x2E8A
#define SINPUT_USB_PID_GENERIC 0x10C6

// Build-wide default for setSInputHeartbeatMs(): in SInput mode, resend the current input
// report after this many milliseconds without one, so battery and power-state changes
// reach the host even while no button or axis moves. 0 turns the heartbeat off.
// Override per build, e.g. -D BLE_GAMEPAD_SINPUT_HEARTBEAT_MS=5000.
#ifndef BLE_GAMEPAD_SINPUT_HEARTBEAT_MS
#define BLE_GAMEPAD_SINPUT_HEARTBEAT_MS 60000
#endif
// Lets sketches that build against several library versions test for the heartbeat API.
#define BLE_GAMEPAD_HAS_SINPUT_HEARTBEAT 1

// Build-wide default for setSInputReportOnOpen(), e.g. -DBLE_GAMEPAD_SINPUT_REPORT_ON_OPEN=0.
#ifndef BLE_GAMEPAD_SINPUT_REPORT_ON_OPEN
#define BLE_GAMEPAD_SINPUT_REPORT_ON_OPEN 1
#endif

// XInput VID/PID — Microsoft Xbox controllers.
// XInputOneS (default) uses One S PID for maximum Linux compatibility (kernel < 6.5).
// XInputSeriesX uses Series X PID for Share button support (requires Linux 6.5+).
#define XINPUT_USB_VID 0x045E
#define XINPUT_PID_XBOX_ONE_S 0x02FD
#define XINPUT_PID_XBOX_SERIES_X 0x0B13

class BleGamepadConfiguration
{
private:
    uint8_t _controllerType;
    bool _autoReport;
    uint8_t _hidReportId;
    uint16_t _buttonCount;
    uint8_t _hatSwitchCount;
    bool _separateHatDescriptors;
    bool _whichSpecialButtons[POSSIBLESPECIALBUTTONS];
    bool _whichAxes[POSSIBLEAXES];
    bool _whichSimulationControls[POSSIBLESIMULATIONCONTROLS];
    bool _includeGyroscope;
    bool _includeAccelerometer;
    uint16_t _vid;
    uint16_t _pid;
    uint16_t _guidVersion;
    int16_t _axesMin;
    int16_t _axesMax;
    int16_t _simulationMin;
    int16_t _simulationMax;
    int16_t _motionMin;
    int16_t _motionMax;
    const char *_modelNumber;
    const char *_softwareRevision;
    const char *_serialNumber;
    const char *_firmwareRevision;
    const char *_hardwareRevision;
    bool _enableOutputReport;
    bool _enableFeatureReport;
    bool _enableRumble;
    bool _enablePlayerLED;
    bool _enableSInput;
    bool _enableSInputIMU;
    bool _enableSInputRGB;
    GamepadMode _gamepadMode;
    uint16_t _outputReportLength;
    uint16_t _featureReportLength;
    int8_t _transmitPowerLevel;
    uint32_t _sinputHeartbeatMs;
    uint8_t _sinputGamepadType;
    uint8_t _sinputFaceStyle;
    bool _enableTouchpad;
    uint8_t _touchpadCount;
    uint8_t _touchpadFingerCount;
    ConnParamsRequest _connParamsRequest;
    bool _connParamsWaitForConnect;
    bool _sinputRequestSecurity;
    bool _sinputReportOnOpen;

public:
    BleGamepadConfiguration();

    bool getAutoReport() const;
    uint8_t getControllerType() const;
    uint8_t getHidReportId() const;
    uint16_t getButtonCount() const;
    uint8_t getTotalSpecialButtonCount() const;
    uint8_t getDesktopSpecialButtonCount() const;
    uint8_t getConsumerSpecialButtonCount() const;
    uint8_t getHatSwitchCount() const;
    bool getSeparateHatDescriptors() const;
    uint8_t getAxisCount() const;
    uint8_t getSimulationCount() const;
    bool getIncludeStart() const;
    bool getIncludeSelect() const;
    bool getIncludeMenu() const;
    bool getIncludeHome() const;
    bool getIncludeBack() const;
    bool getIncludeVolumeInc() const;
    bool getIncludeVolumeDec() const;
    bool getIncludeVolumeMute() const;
    const bool *getWhichSpecialButtons() const;
    bool getIncludeXAxis() const;
    bool getIncludeYAxis() const;
    bool getIncludeZAxis() const;
    bool getIncludeRxAxis() const;
    bool getIncludeRyAxis() const;
    bool getIncludeRzAxis() const;
    bool getIncludeSlider1() const;
    bool getIncludeSlider2() const;
    const bool *getWhichAxes() const;
    bool getIncludeRudder() const;
    bool getIncludeThrottle() const;
    bool getIncludeAccelerator() const;
    bool getIncludeBrake() const;
    bool getIncludeSteering() const;
    const bool *getWhichSimulationControls() const;
    bool getIncludeAccelerometer() const;
    bool getIncludeGyroscope() const;
    uint16_t getVid() const;
    uint16_t getPid() const;
    uint16_t getGuidVersion() const;
    int16_t getAxesMin() const;
    int16_t getAxesMax() const;
    int16_t getSimulationMin() const;
    int16_t getSimulationMax() const;
    int16_t getMotionMin() const;
    int16_t getMotionMax() const;
    const char *getModelNumber() const;
    const char *getSoftwareRevision() const;
    const char *getSerialNumber() const;
    const char *getFirmwareRevision() const;
    const char *getHardwareRevision() const;
    bool getEnableOutputReport() const;
    bool getEnableFeatureReport() const;
    bool getEnableRumble() const;
    bool getEnablePlayerLED() const;
    bool getEnableSInput() const;
    bool getEnableSInputIMU() const;
    bool getEnableSInputRGB() const;
    GamepadMode getGamepadMode() const;
    uint16_t getOutputReportLength() const;
    uint16_t getFeatureReportLength() const;
    int8_t getTXPowerLevel() const;
    uint8_t getSInputGamepadType() const;
    uint8_t getSInputFaceStyle() const;
    uint32_t getSInputHeartbeatMs() const;

    void setControllerType(uint8_t controllerType);
    void setAutoReport(bool value);
    void setHidReportId(uint8_t value);
    void setButtonCount(uint16_t value);
    void setHatSwitchCount(uint8_t value);
    void setSeparateHatDescriptors(bool value);
    void setIncludeStart(bool value);
    void setIncludeSelect(bool value);
    void setIncludeMenu(bool value);
    void setIncludeHome(bool value);
    void setIncludeBack(bool value);
    void setIncludeVolumeInc(bool value);
    void setIncludeVolumeDec(bool value);
    void setIncludeVolumeMute(bool value);
    void setWhichSpecialButtons(bool start, bool select, bool menu, bool home, bool back, bool volumeInc, bool volumeDec, bool volumeMute);
    void setIncludeXAxis(bool value);
    void setIncludeYAxis(bool value);
    void setIncludeZAxis(bool value);
    void setIncludeRxAxis(bool value);
    void setIncludeRyAxis(bool value);
    void setIncludeRzAxis(bool value);
    void setIncludeSlider1(bool value);
    void setIncludeSlider2(bool value);
    void setWhichAxes(bool xAxis, bool yAxis, bool zAxis, bool rxAxis, bool ryAxis, bool rzAxis, bool slider1, bool slider2);
    void setIncludeRudder(bool value);
    void setIncludeThrottle(bool value);
    void setIncludeAccelerator(bool value);
    void setIncludeBrake(bool value);
    void setIncludeSteering(bool value);
    void setWhichSimulationControls(bool rudder, bool throttle, bool accelerator, bool brake, bool steering);
    void setIncludeGyroscope(bool value);
    void setIncludeAccelerometer(bool value);
    void setVid(uint16_t value);
    void setPid(uint16_t value);
    void setGuidVersion(uint16_t value);
    void setAxesMin(int16_t value);
    void setAxesMax(int16_t value);
    void setSimulationMin(int16_t value);
    void setSimulationMax(int16_t value);
    void setMotionMin(int16_t value);
    void setMotionMax(int16_t value);
    void setModelNumber(const char *value);
    void setSoftwareRevision(const char *value);
    void setSerialNumber(const char *value);
    void setFirmwareRevision(const char *value);
    void setHardwareRevision(const char *value);
    void setEnableOutputReport(bool value);
    void setEnableFeatureReport(bool value);
    void setEnableRumble(bool value);
    void setEnablePlayerLED(bool value);
    void setEnableSInput(bool value);
    void setEnableSInputIMU(bool value);
    void setEnableSInputRGB(bool value);
    // Applies the mode preset: button count, hat count, VID/PID, axes,
    // simulation controls, IMU/output/feature flags and special buttons.
    // Call this FIRST - it overwrites anything set before it. Customize after.
    // begin() re-enforces the button/hat/slider limits for SInput/XInput.
    void setGamepadMode(GamepadMode mode);
    void setOutputReportLength(uint16_t value);
    void setFeatureReportLength(uint16_t value);
    void setTXPowerLevel(int8_t value);
    void setSInputGamepadType(uint8_t value);
    void setSInputFaceStyle(uint8_t value);
    // SInput mode only: resend the input report after this many ms without one, so the
    // host sees battery/power-state changes without input. 0 = off. Default
    // BLE_GAMEPAD_SINPUT_HEARTBEAT_MS (60000). BleGamepad::setSInputHeartbeatMs() changes it
    // after begin().
    void setSInputHeartbeatMs(uint32_t value);
    bool getEnableTouchpad() const;
    uint8_t getTouchpadCount() const;
    uint8_t getTouchpadFingerCount() const;
    void setEnableTouchpad(bool value);
    void setTouchpadCount(uint8_t value);
    void setTouchpadFingerCount(uint8_t value);
    ConnParamsRequest getConnParamsRequest() const;
    // When to ask the host for low-latency connection parameters; see ConnParamsRequest above.
    void setConnParamsRequest(ConnParamsRequest value);
    bool getConnParamsWaitForConnect() const;
    // With ConnParamsRequest::AfterEncryption: never send the request before onConnect. A bonded
    // host's re-encryption can complete before NimBLE reports the connection; the request then
    // waits for onConnect (encryption is already done, so it can't collide with it, #362).
    // macOS answers a request sent before onConnect, then moves the link to its own 15 ms,
    // latency 22 parameters, which the original ESP32 waits out with input queued (~340 ms).
    // Default true on the original ESP32 (CONFIG_IDF_TARGET_ESP32), false on other chips
    // (build-wide: BLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT).
    void setConnParamsWaitForConnect(bool value);
    bool getSInputRequestSecurity() const;
    // SInput mode only: ask each host to pair (a security request) as it connects. SInput's
    // Report characteristics don't require encryption (for Windows' generic HID driver), so
    // without it nothing prompts a host to pair, and macOS stalls at "Connecting". Default true
    // (build-wide: BLE_GAMEPAD_SINPUT_REQUEST_SECURITY).
    void setSInputRequestSecurity(bool value);
    bool getSInputReportOnOpen() const;
    // SInput mode only: when a host starts using the gamepad (SDL's FEATURES request, sent as
    // it sets the device up), send the current input report about 300 ms and 1.5 s later, so
    // the host learns the battery and power state without waiting for input or the
    // heartbeat. SDL drops what it read before it opens the gamepad, hence the delays.
    // Default true (build-wide: BLE_GAMEPAD_SINPUT_REPORT_ON_OPEN).
    void setSInputReportOnOpen(bool value);
};

#endif

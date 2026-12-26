#ifndef ESP32_BLE_CONNECTION_STATUS_H
#define ESP32_BLE_CONNECTION_STATUS_H
#include "sdkconfig.h"
#if defined(CONFIG_BT_ENABLED)

#include "nimconfig.h"
#if defined(CONFIG_BT_NIMBLE_ROLE_PERIPHERAL)

#include <Arduino.h>
#include <NimBLEServer.h>
#include "NimBLECharacteristic.h"
#include "NimBLEConnInfo.h"
#include "BleGamepadConfiguration.h"
#include <set>

class BleConnectionStatus : public NimBLEServerCallbacks, public NimBLECharacteristicCallbacks
{
public:
    BleConnectionStatus(void);
    bool connected = false;
    // Copied from BleGamepadConfiguration::getConnParamsRequest() by BleGamepad::begin().
    ConnParamsRequest connParamsRequest = static_cast<ConnParamsRequest>(BLE_GAMEPAD_CONN_PARAMS_REQUEST);
    // Copied from BleGamepadConfiguration::getConnParamsWaitForConnect() by BleGamepad::begin().
    bool connParamsWaitForConnect = BLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT != 0;
    // Set by BleGamepad::begin(): SInput mode with getSInputRequestSecurity(). Sends a security
    // request to each host that connects over an unencrypted link.
    bool requestSecurity = false;
    void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override;
    void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override;
    void onAuthenticationComplete(NimBLEConnInfo &connInfo) override;

    // Registered as the characteristic callback for the HID input report, so we can
    // log when a peer subscribes to it - the real signal that it wants the gamepad
    // profile, as opposed to (say) only a non-HID profile.
    void onSubscribe(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo, uint16_t subValue) override;

    NimBLECharacteristic *inputGamepad;

private:
    std::set<uint16_t> authenticatedConnHandles;
    std::set<uint16_t> connParamsRequestedHandles;
    // Links onConnect has run for, and links whose request waits for it (connParamsWaitForConnect).
    std::set<uint16_t> connectedHandles;
    std::set<uint16_t> connParamsWaitingHandles;
    void requestConnParams(NimBLEServer *pServer, uint16_t connHandle);
};

#endif // CONFIG_BT_NIMBLE_ROLE_PERIPHERAL
#endif // CONFIG_BT_ENABLED
#endif // ESP32_BLE_CONNECTION_STATUS_H

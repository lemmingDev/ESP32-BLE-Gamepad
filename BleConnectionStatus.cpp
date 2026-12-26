#include "BleConnectionStatus.h"
#include "NimBLELog.h"
#include "NimBLEAdvertising.h"
#include "NimBLEDevice.h"

static const char *LOG_TAG = "BleConnectionStatus";

BleConnectionStatus::BleConnectionStatus(void)
{
}

void BleConnectionStatus::onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo)
{
    NIMBLE_LOGD(LOG_TAG, "onConnect - Connected Address: %s", std::string(connInfo.getAddress()).c_str());
    // By default the low-latency connection parameters are asked for after encryption
    // (onAuthenticationComplete), not here. A bonded host whose controller supports the
    // LL Connection Parameters Request procedure (Raspberry Pi / Broadcom, for one) starts
    // encryption the moment it reconnects; a parameter request sent now collides with it,
    // encryption times out and the host drops the link, on every reconnect.
    this->connectedHandles.insert(connInfo.getConnHandle());
    // A request that onAuthenticationComplete held back because encryption completed first
    // (connParamsWaitForConnect) goes now; encryption is already done, so it can't collide.
    if (this->connParamsRequest == ConnParamsRequest::OnConnect ||
        this->connParamsWaitingHandles.erase(connInfo.getConnHandle()))
    {
        this->requestConnParams(pServer, connInfo.getConnHandle());
    }

    // SInput mode: its Report characteristics don't require encryption (so Windows' generic
    // BLE HID driver can read them unbonded), so no read is ever refused and nothing prompts
    // the host to pair. macOS then subscribes and waits at "Connecting", and the gamepad never
    // marks the link connected (below), so it sends no reports. Ask the host to pair. A bonded
    // host just encrypts with its stored keys.
    if (this->requestSecurity && !connInfo.isEncrypted())
    {
        int rc = 0;
        bool ok = NimBLEDevice::startSecurity(connInfo.getConnHandle(), &rc);
        NIMBLE_LOGD(LOG_TAG, "onConnect - security request %s, rc=%d", ok ? "sent" : "failed", rc);
    }

    // A bonded central that reconnects may never fire onAuthenticationComplete
    // (no new pairing ceremony: the link just re-encrypts with stored keys).
    // Without this latch, `connected` stays false forever after any reboot and
    // sendReport() silently drops every HID report while the serial side keeps
    // replying `ok` - exactly the failure that looks like "joy.cpl is dead".
    if (connInfo.isEncrypted() || connInfo.isBonded())
    {
        NIMBLE_LOGD(LOG_TAG, "onConnect - bonded/encrypted link, marking connected");
        this->authenticatedConnHandles.insert(connInfo.getConnHandle());
        this->connected = true;
    }

    // Keep advertising so additional centrals can connect alongside whichever
    // peer is already connected.
    if (pServer->getConnectedCount() < CONFIG_BT_NIMBLE_MAX_CONNECTIONS)
    {
        NIMBLE_LOGD(LOG_TAG, "onConnect - Restarting advertising to allow additional connections");
        pServer->getAdvertising()->start();
    }
}

void BleConnectionStatus::onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason)
{
    NIMBLE_LOGD(LOG_TAG, "onDisconnectConnect - Disconnected Address: %s", std::string(connInfo.getAddress()).c_str());
    this->authenticatedConnHandles.erase(connInfo.getConnHandle());
    this->connParamsRequestedHandles.erase(connInfo.getConnHandle());
    this->connectedHandles.erase(connInfo.getConnHandle());
    this->connParamsWaitingHandles.erase(connInfo.getConnHandle());
    this->connected = !this->authenticatedConnHandles.empty();
}

void BleConnectionStatus::onAuthenticationComplete(NimBLEConnInfo &connInfo)
{
    NIMBLE_LOGD(LOG_TAG, "onAuthenticationComplete - Authenticated Address: %s", std::string(connInfo.getAddress()).c_str());
    // NimBLE calls this for every encryption change, failed ones included
    // (BLE_GAP_EVENT_ENC_CHANGE with an error status). A link that did not end up
    // encrypted is not a usable HID link: don't mark it connected.
    if (!connInfo.isEncrypted())
    {
        NIMBLE_LOGD(LOG_TAG, "onAuthenticationComplete - link not encrypted, ignoring");
        return;
    }
    this->authenticatedConnHandles.insert(connInfo.getConnHandle());
    this->connected = true;

    if (this->connParamsRequest == ConnParamsRequest::AfterEncryption)
    {
        // On a bonded reconnect NimBLE can report the re-encryption before the connection
        // (onConnect). macOS answers a request sent then, and about 600 ms later moves the link
        // to its own 15 ms interval with peripheral latency 22. The original ESP32's controller
        // waits out that latency with input queued: ~340 ms input lag for the whole connection.
        // A request sent after onConnect gets a 30 ms interval, latency 0, which macOS keeps.
        // The ESP32-C3 and -S3 don't wait the latency out (~10 ms on macOS's own parameters),
        // so they ask at once (connParamsWaitForConnect defaults false there).
        if (this->connParamsWaitForConnect && !this->connectedHandles.count(connInfo.getConnHandle()))
        {
            NIMBLE_LOGD(LOG_TAG, "onAuthenticationComplete - before onConnect: connection parameters wait for it");
            this->connParamsWaitingHandles.insert(connInfo.getConnHandle());
        }
        else
        {
            this->requestConnParams(NimBLEDevice::getServer(), connInfo.getConnHandle());
        }
    }
}

void BleConnectionStatus::requestConnParams(NimBLEServer *pServer, uint16_t connHandle)
{
    // Once per connection: encryption can change again on a live link (key refresh).
    if (pServer == nullptr || !this->connParamsRequestedHandles.insert(connHandle).second)
    {
        return;
    }
    NIMBLE_LOGD(LOG_TAG, "requestConnParams - asking for 7.5-8.75 ms interval, latency 0, 6 s timeout");
    pServer->updateConnParams(connHandle, 6, 7, 0, 600);
}

void BleConnectionStatus::onSubscribe(NimBLECharacteristic *pCharacteristic, NimBLEConnInfo &connInfo, uint16_t subValue)
{
    NIMBLE_LOGD(LOG_TAG, "onSubscribe: subValue=%d", subValue);
}

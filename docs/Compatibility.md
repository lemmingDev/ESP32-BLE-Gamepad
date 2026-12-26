# Compatibility options

Some changes alter what a host sees even when your sketch doesn't change. That
includes the HID report descriptor, the report layout, VID/PID, advertising,
pairing, connection timing, and how often reports are sent. After an update, a
host that worked before may behave differently, or need the controller removed
and paired again.

Each change like that comes with a **compatibility option**: a
`BleGamepadConfiguration` setting that can switch the new behaviour off. **New
behaviour is on by default.** The option is there so that, if a host breaks, you
can turn it off with one line while the problem is fixed. We expect very few
people to need it.

If your controller behaves differently after an update, look it up here first.
If turning an option off fixes it, please
[open an issue](https://github.com/lemmingDev/ESP32-BLE-Gamepad/issues) that
names the host, so the new behaviour can be fixed.

## Current options

| Option | What it changes | Arrived | Default | Turn off with | Removed | Status |
| --- | --- | --- | --- | --- | --- | --- |
| [`setConnParamsRequest()`](#setconnparamsrequest) | When the gamepad asks for low-latency connection parameters | 0.9.1 (#363) | `AfterEncryption` (new) | `OnConnect` | not before 0.14.0 | merged |
| [`setConnParamsWaitForConnect()`](#setconnparamswaitforconnect) | Original ESP32 only: an `AfterEncryption` request waits for `onConnect` | 0.9.2 (#TBD) | `true` on the original ESP32, `false` on other chips (new) | `false` | not before 0.14.0 | proposed |
| [`setSInputRequestSecurity()`](#setsinputrequestsecurity) | SInput mode: whether the gamepad asks each host to pair as it connects | 0.9.1 (#367) | `true` (new) | `false` | not before 0.14.0 | merged |
| [`setSInputHeartbeatMs()`](#setsinputheartbeatms) | SInput mode: resend the current report while idle | 0.9.1 (#368) | `60000` ms (new) | `0` | — | merged |
| [`setSInputReportOnOpen()`](#setsinputreportonopen) | SInput mode: send the current report as a host opens the gamepad | 0.9.2 (#375) | `true` (new) | `false` | not before 0.14.0 | proposed |
| [`setSeparateHatDescriptors()`](#setseparatehatdescriptors) | Hat switch layout in the Generic HID descriptor | 0.9.1 (#364) | `true` (new) | `false` | not before 0.14.0 | merged |

0.9.0 contains none of these options. They arrived in 0.9.1, all on by default.

## How an option moves through its life

| Stage | Release | What happens |
| --- | --- | --- |
| **Arrives (on by default)** | patch or minor | The new behaviour is the default. The old behaviour can be selected with one line, or build-wide with a macro. |
| **Turned back off** | patch, only if needed | If reports show that the new behaviour breaks hosts that worked before, the default goes back to the old behaviour in the next patch release until the new behaviour is fixed. This page records why. |
| **Kept** | 5 minor releases after it arrived | The old behaviour can still be selected with one line. |
| **Removed** | in the 5th minor after it arrived, or later; announced one release ahead | The old code path, its setter value and its macro value are deleted, so the code doesn't fill up with gates. The release notes and this page say so in the release before. |

**Why new behaviour is on by default.** A fix that is off by default is a fix
almost nobody gets, and the HIL CI only tests the defaults. On by default, the
new behaviour is used and tested on every PR, and the off switch is a fallback
for the few hosts it doesn't suit.

**Why old paths are removed.** Every option adds a branch to the code. Once the
new behaviour has been the default for 5 minor releases, anyone still relying on
the old one has had a long time to report it. Removing the old path then keeps
the code readable. An option that is a tuning setting rather than a way back to
old behaviour, such as `setSInputHeartbeatMs()`, isn't removed.

Every option has:

- a setter and getter on `BleGamepadConfiguration`, set before `begin()`
- a build-wide `-DBLE_GAMEPAD_...` macro that sets the default, for builds where
  editing every sketch isn't practical (PlatformIO `build_flags`, CI)
- a section on this page, plus an entry in the
  [Troubleshooting Guide](../TroubleshootingGuide.md) when a host can misbehave
- test results for the off value, posted on the PR. The HIL CI runs the
  defaults only, so the off value is tested by a one-off run on the rig.

## setConnParamsRequest()

```cpp
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::AfterEncryption); // default: wait until the link is encrypted
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::OnConnect);       // turn off: as in 0.9.0 and earlier
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::Never);           // leave the host's parameters alone
```

Build-wide: `-DBLE_GAMEPAD_CONN_PARAMS_REQUEST=0|1|2` (0 = after encryption,
1 = on connect, 2 = never).

**What it changes.** When the gamepad asks the host for a 7.5-8.75 ms connection
interval. 0.9.0 and earlier ask as soon as the link comes up. Now the request
waits until the link is encrypted.

**Why.** On bonded hosts whose Bluetooth controller supports the LL Connection
Parameters Request procedure, such as a Raspberry Pi (Broadcom), the early
request collides with re-encryption on reconnect. The link drops repeatedly
until the controller is paired again (#362). On the HIL rig, the Raspberry Pi
reconnect went from failing every time to 9 out of 9 attempts. The other hosts
tested (Linux/BlueZ with a Realtek dongle, Bluepad32) showed no change.

**When to turn it off.** If a host keeps a slower connection interval, or a host
that worked before won't connect, select `OnConnect` and open an issue. See
[Bonded Host Fails to Reconnect](../TroubleshootingGuide.md) in the
Troubleshooting Guide.

| Release | Event |
| --- | --- |
| 0.9.1 | Arrives, default `AfterEncryption` |
| 0.14.0 at the earliest | `OnConnect` may be removed. `Never` isn't the old behaviour, so it stays. |

## setConnParamsWaitForConnect()

```cpp
bleGamepadConfig.setConnParamsWaitForConnect(true);  // default on the original ESP32: never ask before onConnect
bleGamepadConfig.setConnParamsWaitForConnect(false); // turn off: as in 0.9.1, ask as soon as the link is encrypted
```

Build-wide: `-DBLE_GAMEPAD_CONN_PARAMS_WAIT_FOR_CONNECT=0|1`. The default is 1
when `CONFIG_IDF_TARGET_ESP32` is set and 0 on every other chip (C3, S3, ...).
It only matters with `ConnParamsRequest::AfterEncryption`.

**What it changes.** NimBLE can report that a bonded link is encrypted before
it calls `onConnect`. With `AfterEncryption`, 0.9.1 then sends the connection
parameter request straight away, before `onConnect`. With this option on, that
request waits and goes out from `onConnect` instead. When `onConnect` comes
first, as it usually does, nothing changes.

**Why.** On macOS, a request sent before `onConnect` is answered with a 30 ms
interval and no peripheral latency, and about 600 ms later macOS sets its own
15 ms interval with a peripheral latency of 22. The original ESP32's controller
waits out that latency before it sends a report, so button presses reach the
Mac about 340 ms late, for as long as the connection lasts. A request sent
after `onConnect` gets 30 ms with no latency, and presses arrive in about 25 ms
(LeeNX/ESP32-BLE-Gamepad#9). The ESP32-C3 and ESP32-S3 don't wait out the
latency (about 10 ms on macOS's own parameters), so they keep the 0.9.1
behaviour. The original ESP32 doesn't use `OnConnect` instead, because that
brings back the Raspberry Pi reconnect failure fixed in 0.9.1 (#362): the wait
only applies to the rare encryption-first order.

**When to turn it off.** If an original ESP32 reconnects to a host more slowly,
or a host that worked with 0.9.1 drops the link on reconnect, set `false` and
open an issue. See
[High Latency or Unresponsive Controls](../TroubleshootingGuide.md) in the
Troubleshooting Guide.

| Release | Event |
| --- | --- |
| 0.9.2 | Arrives, default `true` on the original ESP32 |
| 0.14.0 at the earliest | `false` may be removed |

## setSInputRequestSecurity()

```cpp
bleGamepadConfig.setSInputRequestSecurity(true);  // default: ask each host to pair as it connects
bleGamepadConfig.setSInputRequestSecurity(false); // turn off: as in 0.9.0 and earlier, wait for the host to start pairing
```

**What it changes.** SInput mode only. In SInput mode the Report characteristics
don't require encryption, so that Windows' generic HID driver can read them, so
nothing makes a host pair. Now the gamepad sends a security request when an
unencrypted link comes up. A bonded host encrypts with the keys it already
stored. A new host is asked to pair. Generic and XInput modes don't change.

**Why.** macOS connects, subscribes to the reports and then waits at
"Connecting", because nothing prompts it to pair, and the gamepad sends no
reports (#365). Linux and Android pair without being asked, so they don't show
the problem. Tested so far: two Macs on macOS 27.2.1, with SDL 3.4.22 opening
the gamepad through its SInput driver. Player LED and RGB reach the gamepad.

**When to turn it off.** If a host now shows a pairing prompt it didn't show
before, or stops connecting in SInput mode, set
`setSInputRequestSecurity(false)` and open an issue that names the host.

| Release | Event |
| --- | --- |
| 0.9.1 | Arrives, default `true` |
| 0.14.0 at the earliest | `false` may be removed |

## setSInputHeartbeatMs()

```cpp
bleGamepadConfig.setSInputHeartbeatMs(60000); // default: resend the current report after 60 s with none sent
bleGamepadConfig.setSInputHeartbeatMs(0);     // turn off: as in 0.9.0 and earlier, send reports only on changes
```

Build-wide: `-DBLE_GAMEPAD_SINPUT_HEARTBEAT_MS=<ms>` (0 = off).
`BleGamepad::setSInputHeartbeatMs()` changes it after `begin()`.

**What it changes.** SInput mode only. When no input report has been sent for
the set time, the library resends the current one, so the host keeps getting
the battery level and power state while nothing moves. It does nothing while
disconnected. Generic and XInput modes don't change.

**Why.** SDL3 only updates an SInput gamepad's battery and power state when a
report arrives. Without the heartbeat, a gamepad left idle shows a stale battery
level.

**When to turn it off.** If a host or app reacts to the repeated reports, for
example by waking up or treating them as input, set it to `0` and open an issue.

| Release | Event |
| --- | --- |
| 0.9.1 | Arrives, default `60000` ms |

## setSInputReportOnOpen()

```cpp
bleGamepadConfig.setSInputReportOnOpen(true);  // default: send the current report as a host opens the gamepad
bleGamepadConfig.setSInputReportOnOpen(false); // turn off: as in 0.9.1, wait for input or the heartbeat
```

**What it changes.** SInput mode only. When a host sends SInput's FEATURES request, as SDL
does while it sets the gamepad up, the gamepad sends its current input report about 300 ms
and 1.5 s later. Build-wide: `-DBLE_GAMEPAD_SINPUT_REPORT_ON_OPEN=0`.

**Why.** SDL learns the battery and power state only from an input report it reads after
it opens the gamepad. Without one, an SDL3 app shows the power state as `unknown` until the
next button or axis change, or the heartbeat (60 s by default). The delays cover the gap
between SDL setting the gamepad up and the app opening it; reports SDL reads before the
open are dropped.

**When to turn it off.** If a host misbehaves when it gets input reports right after its
FEATURES request, set `setSInputReportOnOpen(false)` and open an issue that names the host.

| Release | Event |
| --- | --- |
| 0.9.2 | Arrives, default `true` |
| 0.14.0 at the earliest | `false` may be removed |

## setSeparateHatDescriptors()

```cpp
bleGamepadConfig.setSeparateHatDescriptors(true);  // default: 4-bit hats, padded, each in its own Physical collection
bleGamepadConfig.setSeparateHatDescriptors(false); // turn off: the 0.9.0 hat layout
```

Build-wide: `-DBLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS=0|1`.

**What it changes.** Generic mode only. Up to 0.9.0 each hat is an 8-bit field,
and all hats share one Physical collection. Now each hat is a 4-bit field plus 4
bits of padding, in its own Physical collection. The report still has one byte
per hat, and `setHat1()`…`setHat4()` work as before.

**Why.** With the old layout, Unity's Input System (versions before 1.20.0) can
crash or throw exceptions. Windows `HidP_SetUsageValue` resolves every hat to
the first one, so Unity sees all hats at the same offset.

**After updating.** The descriptor changes for every Generic-mode sketch with
hats. A host that cached the old descriptor (Windows, BlueZ, Android) may need
the controller removed and paired again.

**When to turn it off.** If a game or app reads the hats wrongly after
re-pairing, set `setSeparateHatDescriptors(false)` and open an issue that names
the host and the app.

| Release | Event |
| --- | --- |
| 0.9.1 | Arrives, default `true` |
| 0.14.0 at the earliest | `false` may be removed |

## Changes without an option

These changes alter what hosts see, and there is no option to undo them. They're
listed so that an "it changed after I updated" report can be traced to its
cause.

| Release | Change | Effect | Way back |
| --- | --- | --- | --- |
| 0.7.5 | Sliders in their own logical collections (#318) | Some games see the axes differently and need remapping | Stay on 0.7.3 |
| 0.9.1 | SInput plug status worked out from the battery level and power state (#368) | SDL3 shows the battery level when only `setBatteryLevel()` is called; power-state changes send a report straight away | Stay on 0.9.0 |

## Adding an option

1. Add a setter and getter on `BleGamepadConfiguration`, plus a
   `BLE_GAMEPAD_...` macro for the build-wide default. The default is the new
   behaviour, and the old behaviour is one value away.
2. Expect the HIL golden descriptors to change when the new behaviour changes
   the descriptor, and update them in the same PR.
3. Test the off value on the rig with a one-off run, and post the results on
   the PR. Don't add a CI profile for it: CI runs the defaults.
4. Add a row to the table and a section on this page, a Troubleshooting Guide
   entry if a host can misbehave, and an entry in the release notes that says
   how to turn it off and whether hosts need to pair again.
5. One release before **Removed**, announce the removal in the release notes. In
   the **Removed** release, delete the old code path, its setter value and its
   macro value, and move the row to a "Removed options" list on this page.

# Compatibility options

Some fixes change what a host sees even when your sketch doesn't change. That
includes the HID report descriptor, the report layout, VID/PID, advertising,
pairing, and connection timing. After an update, a host that worked before may
behave differently, or need the controller removed and paired again.

To keep upgrades predictable, a change like that comes with a
**compatibility option**: a `BleGamepadConfiguration` setting that selects the
old or the new behaviour. This page lists every option, the release it arrived
in, when its default changed, and when it will be removed, if ever.

If your controller behaves differently after an update, look it up here first.

## Current options

| Option | What it changes | Arrived | Default now | Default changes | Removed | Status |
| --- | --- | --- | --- | --- | --- | --- |
| [`setConnParamsRequest()`](#setconnparamsrequest) | When the gamepad asks for low-latency connection parameters | next release (#363) | `AfterEncryption` (new) | arrived as the default ([why](#why-it-arrived-as-the-default)) | not before 0.10.0 | in review |
| [`setSInputRequestSecurity()`](#setsinputrequestsecurity) | SInput mode: whether the gamepad asks each host to pair as it connects | next release (#365) | `true` (new) | arrived as the default ([why](#why-it-arrives-as-the-default)) | not before 0.10.0 | in review |
| [`setSeparateHatDescriptors()`](#setseparatehatdescriptors) | Hat switch layout in the Generic HID descriptor | planned (#364) | `false` (old) | not before 0.10.0, and only [with evidence](#how-an-option-moves-through-its-life) | — | proposed |

"Next release" means the first release after 0.8.0. Each version number is filled
in when that release ships.

## How an option moves through its life

| Stage | Release | What happens |
| --- | --- | --- |
| **Arrives (opt-in)** | patch or minor | The option is added with the **old** behaviour as its default. With that default, the output is byte-for-byte the same as in the previous release. |
| **Default changes** | minor while the library is 0.x (major from 1.0) | The default becomes the new behaviour. That needs at least one release as opt-in first, plus evidence from the HIL rig and hand-tested hosts that nothing works worse. If any host does work worse, the option stays opt-in for good. |
| **Kept** | at least one more minor (0.x) or major (1.x+) | The old behaviour can still be selected with one line. |
| **Removed** | announced one release ahead | Only when keeping the old path has a real cost. The CHANGELOG and this page say so in the release before. |

**Exception:** a fix can arrive as the default if the old behaviour is broken on
the hosts it affects. Broken means they can't connect, the descriptor is
malformed, or there's a buffer overrun. The old behaviour stays selectable, and
this page records the reason.

Every option has:

- a setter and getter on `BleGamepadConfiguration`, set before `begin()`
- a build-wide `-DBLE_GAMEPAD_...` macro that sets the default, for builds where
  editing every sketch isn't practical (PlatformIO `build_flags`, CI)
- a section on this page, plus an entry in the
  [Troubleshooting Guide](../TroubleshootingGuide.md) when a host can misbehave
- a HIL profile with the non-default value, so both paths are tested on every run

## setConnParamsRequest()

```cpp
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::AfterEncryption); // default
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::OnConnect);       // 0.8.0 and earlier
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::Never);           // leave the host's parameters alone
```

Build-wide: `-DBLE_GAMEPAD_CONN_PARAMS_REQUEST=0|1|2` (0 = after encryption,
1 = on connect, 2 = never).

**What it changes.** When the gamepad asks the host for a 7.5-8.75 ms connection
interval. 0.8.0 and earlier asked as soon as the link came up. Now the request
waits until the link is encrypted.

**Who it affects.** Bonded hosts whose Bluetooth controller supports the LL
Connection Parameters Request procedure, such as a Raspberry Pi (Broadcom). On
those hosts the early request collided with re-encryption on reconnect, so the
link dropped repeatedly until the controller was paired again (#362).

### Why it arrived as the default

It falls under the exception for broken behaviour: with `OnConnect`, an affected
host can't reconnect at all. On the HIL rig, the Raspberry Pi reconnect went from
failing every time to 9 out of 9 attempts. The other hosts tested (Linux/BlueZ
with a Realtek dongle, Bluepad32) showed no change.

**If it misbehaves for you.** If a host keeps a slower connection interval, or a
host that worked before won't connect, select `OnConnect` and open an issue. See
[Bonded Host Fails to Reconnect](../TroubleshootingGuide.md#bonded-host-fails-to-reconnect).

| Release | Event |
| --- | --- |
| next release | Arrives, default `AfterEncryption` |
| not before 0.10.0 | `OnConnect` and `Never` stay available until at least then |

## setSInputRequestSecurity()

```cpp
bleGamepadConfig.setSInputRequestSecurity(true);  // default: ask each host to pair as it connects
bleGamepadConfig.setSInputRequestSecurity(false); // 0.8.0 and earlier: wait for the host to start pairing
```

**What it changes.** SInput mode only. In SInput mode the Report characteristics
don't require encryption, so that Windows' generic HID driver can read them, so
nothing makes a host pair. With this option on, the gamepad sends a security
request when an unencrypted link comes up. A bonded host encrypts with the keys
it already stored. A new host is asked to pair. Generic and XInput modes don't
change.

**Who it affects.** macOS connects, subscribes to the reports and then waits at
"Connecting", because nothing prompts it to pair, and the gamepad sends no
reports (#365). Linux and Android pair without being asked, so they didn't show
the problem.

### Why it arrives as the default

It falls under the exception for broken behaviour: without the request, SInput
mode doesn't work on macOS at all. Tested so far: two Macs on macOS 27.2.1, with
SDL 3.4.22 opening the gamepad through its SInput driver. Player LED and RGB
reach the gamepad. **Still to run before release:** BlueZ, Windows and Android
on the HIL rig. On Windows, check in particular whether the request now brings
up a pairing prompt that wasn't shown before. Also confirm that Generic and
XInput modes are unchanged.

**If it misbehaves for you.** If a host now shows a pairing prompt it didn't show
before, or stops connecting in SInput mode, set
`setSInputRequestSecurity(false)` and open an issue that names the host.

| Release | Event |
| --- | --- |
| next release | Arrives, default `true` |
| not before 0.10.0 | `false` stays available until at least then |

## setSeparateHatDescriptors()

```cpp
bleGamepadConfig.setSeparateHatDescriptors(false); // default: the 0.8.0 hat layout
bleGamepadConfig.setSeparateHatDescriptors(true);  // 4-bit hats, padded, each in its own Physical collection
```

Build-wide: `-DBLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS=0|1` (proposed).

**What it changes.** Generic mode only. Today each hat is an 8-bit field, and all
hats share one Physical collection. With this option on, each hat is a 4-bit
field plus 4 bits of padding, in its own Physical collection. The report still
has one byte per hat, and `setHat1()`…`setHat4()` work as before.

**Who it affects.** With the current layout, Unity's Input System (versions
before 1.20.0) can crash or throw exceptions. Windows `HidP_SetUsageValue`
resolves every hat to the first one, so Unity sees all hats at the same offset.

**Why it's opt-in.** Every Generic-mode user would get a different descriptor. A
host that cached the old descriptor (Windows, BlueZ, Android) may need the
controller removed and paired again, even if it handles the new layout. The
current layout works on Linux, SDL and Bluepad32.

**When the default can change.** It needs a HIL profile with the option on, with
its own golden descriptor, passing on every host. It also needs hand-test
results from Windows `joy.cpl`, Unity (before 1.20.0 and 1.20.0+) and macOS. If
any host works worse, the option stays opt-in.

| Release | Event |
| --- | --- |
| planned | Arrives, default `false` |
| not before 0.10.0 | Default may become `true`, with a re-pair note in the CHANGELOG |

## Earlier changes without an option

These changes shipped before this page existed. They change what hosts see, and
there is no option to undo them. They're listed so that an "it changed after I
updated" report can be traced to its cause.

| Release | Change | Effect | Way back |
| --- | --- | --- | --- |
| 0.7.5 | Sliders in their own logical collections (#318) | Some games see the axes differently and need remapping | Stay on 0.7.3 |

## Adding an option

1. Add a setter and getter on `BleGamepadConfiguration`, plus a
   `BLE_GAMEPAD_...` macro for the build-wide default. The default is the old
   behaviour, unless the exception applies. If it does, say why in the PR.
2. Check that the HIL golden descriptors for the default profiles don't change.
   If one does, the default behaviour has changed.
3. Add a HIL profile with the new value, and its own golden descriptor.
4. Add a row to the table and a section on this page, a Troubleshooting Guide
   entry if a host can misbehave, and a CHANGELOG entry.
5. When the default changes, update **Default now** and **Default changes**. Add a
   CHANGELOG entry that says how to get the old behaviour back and whether hosts
   need to pair again.

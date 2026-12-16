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
| [`setConnParamsRequest()`](#setconnparamsrequest) | When the gamepad asks for low-latency connection parameters | 0.10.0, planned (#363) | `OnConnect` (old) | 0.11.0 at the earliest, [on request with evidence](#how-an-option-moves-through-its-life) | — | in review |
| [`setSInputRequestSecurity()`](#setsinputrequestsecurity) | SInput mode: whether the gamepad asks each host to pair as it connects | 0.10.0, planned (#367) | `false` (old) | 0.11.0 at the earliest, [on request with evidence](#how-an-option-moves-through-its-life) | — | in review |
| [`setSeparateHatDescriptors()`](#setseparatehatdescriptors) | Hat switch layout in the Generic HID descriptor | 0.10.0, planned (#364) | `false` (old) | 0.11.0 at the earliest, [on request with evidence](#how-an-option-moves-through-its-life) | — | in review |

This page arrived in 0.9.0, before any of these options. 0.9.0 contains none of
them, and behaves as 0.8.0 does in everything this page covers. The options are
planned for 0.10.0, all opt-in, so 0.10.0 also behaves as 0.9.0 does unless you
select the new behaviour. A version marked "planned" is confirmed when that
release ships.

## How an option moves through its life

| Stage | Release | What happens |
| --- | --- | --- |
| **Arrives (opt-in)** | patch or minor | The option is added with the **old** behaviour as its default. With that default, the output is byte-for-byte the same as in the previous release. |
| **Default changes** | minor while the library is 0.x (major from 1.0) | The default becomes the new behaviour. That needs at least one release as opt-in first, plus evidence from the HIL rig and hand-tested hosts that nothing works worse. If any host does work worse, the option stays opt-in for good. |
| **Kept** | 5 minor releases after the default changed | The old behaviour can still be selected with one line. |
| **Removed** | in the 5th minor after the default changed, or later; announced one release ahead | The old code path, its setter value and its macro value are deleted, so the code doesn't fill up with gates. The release notes and this page say so in the release before. |

**Exception:** a fix can arrive as the default if the old behaviour is broken on
the hosts it affects. Broken means they can't connect, the descriptor is
malformed, or there's a buffer overrun. The old behaviour stays selectable, and
this page records the reason.

**Why old paths are removed.** Every option adds a branch to the code. Once the
new behaviour has been the default for 5 minor releases, anyone still relying on
the old one has had a long time to report it. Removing the old path then keeps
the code readable. An option that never became the default is not removed on
this timer: it stays opt-in until someone asks for it to change, or its code is
dropped because nobody uses it, announced a release ahead.

**Who asks for the default to change.** Once an option has shipped as opt-in in
at least one minor release, its author, or anyone else, can ask for the new
behaviour to become the default. To ask, open an issue or PR that links the
evidence: rig results and the hosts tested by hand. The maintainer decides, and
the change lands in the next minor release. Nothing flips on a timer. If nobody
asks, or the evidence is thin, the option stays opt-in. Users who want the new
behaviour already have it with one line, and nobody else is surprised.

Every option has:

- a setter and getter on `BleGamepadConfiguration`, set before `begin()`
- a build-wide `-DBLE_GAMEPAD_...` macro that sets the default, for builds where
  editing every sketch isn't practical (PlatformIO `build_flags`, CI)
- a section on this page, plus an entry in the
  [Troubleshooting Guide](../TroubleshootingGuide.md) when a host can misbehave
- test results for the non-default value, posted on the PR. The HIL CI runs the
  defaults only, so the other value is tested by a one-off run on the rig.

## setConnParamsRequest()

```cpp
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::OnConnect);       // default: as in 0.9.0 and earlier
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::AfterEncryption); // wait until the link is encrypted
bleGamepadConfig.setConnParamsRequest(ConnParamsRequest::Never);           // leave the host's parameters alone
```

Build-wide: `-DBLE_GAMEPAD_CONN_PARAMS_REQUEST=0|1|2` (0 = after encryption,
1 = on connect, 2 = never).

**What it changes.** When the gamepad asks the host for a 7.5-8.75 ms connection
interval. 0.9.0 and earlier ask as soon as the link comes up. `AfterEncryption`
waits until the link is encrypted.

**Who it affects.** Bonded hosts whose Bluetooth controller supports the LL
Connection Parameters Request procedure, such as a Raspberry Pi (Broadcom). On
those hosts the early request collides with re-encryption on reconnect, so the
link drops repeatedly until the controller is paired again (#362).

**If your host is affected.** Select `AfterEncryption`. On the HIL rig, the
Raspberry Pi reconnect went from failing every time to 9 out of 9 attempts. The
other hosts tested (Linux/BlueZ with a Realtek dongle, Bluepad32) showed no
change. From 0.10.0, the Troubleshooting Guide covers this under "Bonded Host
Fails to Reconnect".

**Why it's opt-in.** With `OnConnect` an affected host can't reconnect, so the
[exception](#how-an-option-moves-through-its-life) could have applied. It
arrives opt-in anyway, so that 0.10.0 changes nothing for hosts that work today
and the new timing gets a release of use before it becomes the default.

| Release | Event |
| --- | --- |
| 0.10.0 (planned) | Arrives, default `OnConnect` |
| 0.11.0 at the earliest, on request | Default may become `AfterEncryption` |
| 5 minors after the default changed | `OnConnect` may be removed. `Never` isn't the old behaviour, so it stays. |

## setSInputRequestSecurity()

```cpp
bleGamepadConfig.setSInputRequestSecurity(false); // default: as in 0.9.0 and earlier, wait for the host to start pairing
bleGamepadConfig.setSInputRequestSecurity(true);  // ask each host to pair as it connects
```

**What it changes.** SInput mode only. In SInput mode the Report characteristics
don't require encryption, so that Windows' generic HID driver can read them, so
nothing makes a host pair. With this option on, the gamepad sends a security
request when an unencrypted link comes up. A bonded host encrypts with the keys
it already stored. A new host is asked to pair. Generic and XInput modes don't
change.

**Who it affects.** macOS connects, subscribes to the reports and then waits at
"Connecting", because nothing prompts it to pair, and the gamepad sends no
reports (#365). Linux and Android pair without being asked, so they don't show
the problem.

**If your host is affected.** For SInput mode on macOS, set
`setSInputRequestSecurity(true)`. Tested so far: two Macs on macOS 27.2.1, with
SDL 3.4.22 opening the gamepad through its SInput driver. Player LED and RGB
reach the gamepad.

**Why it's opt-in.** Without the request SInput mode doesn't work on macOS, so
the [exception](#how-an-option-moves-through-its-life) could have applied. It
arrives opt-in anyway, because the request may bring up a pairing prompt on
hosts that didn't show one before. **Evidence needed before the default
changes:** BlueZ, Windows and Android on the HIL rig with the option on. On
Windows, check in particular whether a new pairing prompt appears. Also confirm
that Generic and XInput modes are unchanged.

| Release | Event |
| --- | --- |
| 0.10.0 (planned) | Arrives, default `false` |
| 0.11.0 at the earliest, on request | Default may become `true` |
| 5 minors after the default changed | `false` may be removed |

## setSeparateHatDescriptors()

```cpp
bleGamepadConfig.setSeparateHatDescriptors(false); // default: the 0.9.0 hat layout
bleGamepadConfig.setSeparateHatDescriptors(true);  // 4-bit hats, padded, each in its own Physical collection
```

Build-wide: `-DBLE_GAMEPAD_SEPARATE_HAT_DESCRIPTORS=0|1` (planned).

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

**When the default can change.** After it has shipped opt-in for at least one
minor release, someone has to ask (see
[Who asks](#how-an-option-moves-through-its-life)). The request needs rig results
with the option on, on every host the rig covers, plus hand-test results from
Windows `joy.cpl`, Unity (before 1.20.0 and 1.20.0+) and macOS. If any host
works worse, the option stays opt-in.

| Release | Event |
| --- | --- |
| 0.10.0 (planned) | Arrives, default `false` |
| 0.11.0 at the earliest, on request | Default may become `true`, with a re-pair note in the release notes |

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
3. Test the non-default value on the rig with a one-off run, and post the
   results on the PR. Don't add a CI profile for it: CI runs the defaults.
4. Add a row to the table and a section on this page, a Troubleshooting Guide
   entry if a host can misbehave, and an entry in the release notes.
5. When someone asks for the default to change and the maintainer agrees,
   update **Default now** and **Default changes**, and fill in **Removed** as 5
   minors after that release. Add an entry to the release notes that says how
   to get the old behaviour back and whether hosts need to pair again.
6. One release before **Removed**, announce the removal in the release notes. In
   the **Removed** release, delete the old code path, its setter value and its macro value,
   and move the row to a "Removed options" list on this page.

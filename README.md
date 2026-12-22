# Keychron Lock Light

Caps Lock / Num Lock key lighting for **Keychron boards**, built on
[Keychron's QMK firmware](https://github.com/Keychron/qmk_firmware).

While the computer reports Caps Lock or Num Lock as **on**, the matching key is
lit up brighter than the rest of the keyboard, keeping its own colour. When the
lock turns **off**, the key goes straight back to its normal lighting.

> Community project, not affiliated with or endorsed by Keychron or the QMK
> project. Flashing custom firmware is at your own risk. You can always go back
> to the stock firmware (see [Going back to stock](#going-back-to-stock)).

> Jump to [Build and flash](#build-and-flash) for compilation instructions.

## Features

- **Follows the real system state.** The lighting is driven by the Caps/Num Lock
  state the operating system sends to the keyboard, not by counting key presses.
  If another program or keyboard toggles a lock, the key lights up or turns off
  accordingly.
- **Keeps the key's colour.** The key is brightened to full brightness with the
  same hue and saturation: a dim green `0;50;0` becomes `0;255;0`.
- **Breathing for keys that are already bright.** A key that is already bright
  enough doesn't just hold its full-brightness colour: it fades in a loop
  between that colour and a darker copy of its own colour, so a bright key still
  gets a clear "lock is on" signal.
- **Works with any lighting mode.** It reads the colour the lighting effect has
  just drawn for the key, so it also works with the Keychron Launcher's
  per-key RGB and with animated effects.
- **Follows your keymap.** The two keys are found by looking for `KC_CAPS` and
  `KC_NUM` in the keymap, so it keeps working if you remap them, and it works
  for both ANSI and ISO.
- **Configurable** with a few settings at the top of `lock_indicator.c` (see
  [Settings](#settings)).
- **Optional colour override.** Instead of starting from each key's configured
  colour, the lock logic can start from one colour you choose (see
  [Colour override](#colour-override)).
- **Optional inverted Num Lock mode.** The Num Lock key stays dark while the lock
  is off, and while it is on it shows the colour you set for it in your keyboard
  configuration, with no brightening or breathing (see
  [Inverted Num Lock](#inverted-num-lock)).
- **Optional:** instructions for turning off the two physical blue Caps/Num Lock
  LEDs, so the key lighting is the only indicator (see
  [the optional section](#optional-turn-off-the-blue-capsnum-lock-leds)).
- **Lightweight.** It adds no polling of its own: it runs inside the lighting
  update that QMK already performs. See [How it works](#how-it-works).

## What it looks like

With the default settings the "lock on" colour is chosen like this. First the
key is brightened to its full-brightness colour (the brightest channel is
raised to 255, keeping the hue). If the key's brightest channel was at least 75%
of 255 (192 or more), the key then breathes between that full-brightness colour
and 60% of the key's own colour. Otherwise it simply holds the full-brightness
colour.

| Key's normal colour (R;G;B) | Lock on |
|---|---|
| `0;50;0` (dim green) | steady `0;255;0` |
| `0;150;0` | steady `0;255;0` |
| `40;20;80` (dim purple) | steady `127;63;255` |
| `0;200;0` (bright enough) | breathes between `0;255;0` and `0;120;0` |
| `200;100;0` (bright orange) | breathes between `255;127;0` and `120;60;0` |
| `255;120;0` (orange at full brightness) | breathes between `255;120;0` and `153;72;0` |
| `0;255;0` (full green) | breathes between `0;255;0` and `0;153;0` |
| `0;0;0` (key is dark) | steady white |

Keys below the cut-off (here, a brightest channel under 192) never dip, they just
hold the full-brightness colour. When a key breathes, the top of the breath is
always the colour it would have held if it were steady, and the bottom is always
measured from the key's own colour.

## Requirements

- A Keychron keyboard (this guide is for the **K10 HE** (ANSI or ISO)).
- A computer with Python 3 and Git, to build the firmware.
- Roughly 10 minutes and a USB cable. The wireless dongle doesn't need to be
  flashed, only the keyboard.

## Settings

The settings are the `#define` lines in the block marked
`SETTINGS: edit the values here`, near the top of `lock_indicator.c`. Each one is
already set to its default value, with a comment above it that says what the
default is. To change a setting, open the file, edit the value on its line, then
compile and flash again. The two on/off settings take `true` or `false`, the
colour override takes a hex colour like `0xFF8800` (or `-1` for off), and the
others take a number. Settings are changed only in that block: adding the same
`#define` somewhere else, such as a `config.h`, causes a "redefined" build error.

For example, the block starts like this:

```c
// Default: 75. A key breathes if its brightest colour channel is at least this
// percent of 255 (allowed: 1 to 101; 101 = no key ever breathes).
#define LOCK_BREATHE_THRESHOLD_PERCENT 75
```

and to change it you just edit the number, for example to `91`.

| Setting | Default | Allowed | What it does |
|---|---|---|---|
| `LOCK_BREATHE_THRESHOLD_PERCENT` | `75` | 1 to 101 | A key breathes if its brightest colour channel is at least this percent of 255. Lower keys are brightened to full brightness and stay steady. |
| `LOCK_BREATHE_MIN_PERCENT` | `60` | 0 to 100 | How dark the breathing gets, as a percentage of the key's own colour. |
| `LOCK_BREATHE_PERIOD_MS` | `2000` | above 0 | Length of one full breath in milliseconds. |
| `LOCK_BRIGHTEN_ADDITIVE` | `false` | `true` or `false` | `true` works out the full-brightness colour by adding to the channels instead of multiplying them. |
| `LOCK_TOGGLED_ON_COLOR_OVERRIDE` | `-1` (off) | `-1` or a hex colour `0x000000` to `0xFFFFFF` | A colour (`0xRRGGBB`) used as the starting point for the lock logic instead of the key's configured colour. Ignored by inverted Num Lock. |
| `LOCK_NUM_INVERTED` | `false` | `true` or `false` | `true` turns on inverted Num Lock mode: the Num Lock key is dark when the lock is off, and shows its normal configured colour when it is on. |

Out-of-range values are rejected at compile time with an error message.

The examples below show the line as it looks after editing it in the settings
block.

### `LOCK_BREATHE_THRESHOLD_PERCENT`

Which keys breathe instead of just brightening.

```c
#define LOCK_BREATHE_THRESHOLD_PERCENT 91
```

91% of 255 is 232.05, so the cut-off becomes 233. A key coloured `0;210;0` now
holds a steady `0;255;0`, whereas with the default of 75 (cut-off 192) it would
breathe between `0;255;0` and `0;120;0`. Use `100` so that only keys with a
channel at exactly 255 breathe, or `101` to turn breathing off completely (every
key just holds its full-brightness colour).

### `LOCK_BREATHE_MIN_PERCENT`

How deep the breathing goes, measured from the key's **own** colour (the colour
it had before the lock was turned on), not from the brightened colour. 100 means
the dimmest point is the key's own colour, and 0 fades the key all the way to
black.

```c
#define LOCK_BREATHE_MIN_PERCENT 75
```

A key at `0;255;0` breathes between `0;255;0` and `0;191;0` (75% of 255). A key at
`0;200;0` breathes between `0;255;0` (its full-brightness colour) and `0;150;0`
(75% of 200). The default of 60 is a deeper dip: `0;153;0` for the first key and
`0;120;0` for the second. All channels are multiplied by the same factor, so the
hue never changes.

### `LOCK_BREATHE_PERIOD_MS`

How fast the breathing is.

```c
#define LOCK_BREATHE_PERIOD_MS 4000
```

One breath takes 4 seconds, a slow, calm pulse. `1000` gives a quick pulse that
is easier to notice from the corner of your eye.

### `LOCK_BRIGHTEN_ADDITIVE`

Changes how the full-brightness colour is worked out.

```c
#define LOCK_BRIGHTEN_ADDITIVE true
```

With `false` (the default) every channel is multiplied by the same factor, which
keeps both hue and saturation: `0;50;0` becomes `0;255;0`. With `true`, the gap
between the brightest channel and 255 is **added** to every channel instead. The hue is
kept, but the colour gets paler: `0;50;0` becomes `205;255;205`. It applies to
steady keys and to the top of the breath of breathing keys alike, so a key at
`0;200;0` breathes between `55;255;55` and `0;120;0` instead of between `0;255;0`
and `0;120;0`.

### Colour override

```c
#define LOCK_TOGGLED_ON_COLOR_OVERRIDE 0xFF8800
```

Normally the lock logic starts from the colour the key already has, which comes
from your keyboard configuration. With `LOCK_TOGGLED_ON_COLOR_OVERRIDE` set to a
colour, that colour is used as the starting point instead, whatever colour the key
really has, for both the Caps Lock and the Num Lock key. The default `-1` means
"no override".

The colour is written as `0x` followed by six hex digits, `RRGGBB`: two for red,
two for green and two for blue. `0xFF8800` is red 255, green 136, blue 0, an
orange. Everything else works the same on top of that colour:

- **Brightening and breathing.** `0xFF8800` has a channel at 255, so with the
  defaults the locked keys breathe between `255;136;0` and `153;82;0`, no matter
  what colour they normally have. `0x003200` (`0;50;0`) is below the breathing
  threshold, so the keys would hold a steady `0;255;0` instead.
- **The other settings.** The breathing threshold, depth and speed, and
  `LOCK_BRIGHTEN_ADDITIVE`, all apply to the override colour as they would to the
  key's own colour.
- **Inverted Num Lock ignores it.** With `LOCK_NUM_INVERTED` on, the Num Lock key
  is dark while the lock is off and shows its real colour while it is on, with no
  override applied. Caps Lock still uses the override.
- **When the lock turns off,** the key goes back to its real colour (or stays
  dark in inverted mode).
- **Black.** `0x000000` counts as a dark key, so the key lights white.

### Inverted Num Lock

An alternative way to show Num Lock, for people who prefer a key that is dark
until the lock is on.

```c
#define LOCK_NUM_INVERTED true
```

With `LOCK_NUM_INVERTED` set to `true`, the Num Lock key is switched **off** while
Num Lock is off. While Num Lock is on, the key is left alone and shows whatever your
keyboard configuration gives it, like any other key. So if you set that key to
blue in [Keychron Launcher](https://launcher.keychron.com/), it stays dark until
you turn Num Lock on, then lights up in that blue.

- **The colour.** It is always the key's real colour from your normal lighting
  setup (effect or per-key colour). Inverted mode ignores
  [`LOCK_TOGGLED_ON_COLOR_OVERRIDE`](#colour-override) completely.
- **No brightening or breathing on that key.** The settings above that control
  them (`LOCK_BREATHE_*`, `LOCK_BRIGHTEN_ADDITIVE`) then only affect Caps Lock.
- **Only Num Lock is inverted.** Caps Lock keeps working as described earlier.
- **Backlight off:** like the rest of this project, the Num Lock key is dark
  while the keyboard's backlight is off or asleep, whatever the lock state.

### Example: slow, shallow breathing for almost every bright key

Edit these three lines in the settings block:

```c
#define LOCK_BREATHE_THRESHOLD_PERCENT 60
#define LOCK_BREATHE_MIN_PERCENT       80
#define LOCK_BREATHE_PERIOD_MS         3500
```

## Optional: turn off the blue Caps/Num Lock LEDs

The K10 HE also has two small physical blue indicator LEDs for Caps Lock and Num
Lock. If you want the lighting of the keys to be the only indicator, you can turn
them off. This means editing two of Keychron's own files, `k10_he.c` and
`info.json`, before you compile (step 3 of [Build and flash](#build-and-flash)).
Both are in `keyboards/keychron/k10_he/`.

**1. Comment out eight lines in `k10_he.c`.** These lines flash the blue LEDs at
power-on and switch them off again afterwards. In the function
`keychron_task_kb()`, put `//` in front of every line that mentions
`LED_CAPS_LOCK_PIN` or `LED_NUM_LOCK_PIN`. There are eight (lines 63, 64, 67, 68
and 82 to 85 in the current default branch; the numbers can shift, so search for
the two names). The `if` lines around them stay as they are:

```c
            if (!host_keyboard_led_state().caps_lock) {
                // gpio_set_pin_output_push_pull(LED_CAPS_LOCK_PIN);
                // gpio_write_pin(LED_CAPS_LOCK_PIN, !LED_PIN_ON_STATE);
            }
            if (!host_keyboard_led_state().num_lock) {
                // gpio_set_pin_output_push_pull(LED_NUM_LOCK_PIN);
                // gpio_write_pin(LED_NUM_LOCK_PIN, !LED_PIN_ON_STATE);
            }
            ...
        } else {
            ...
            // gpio_set_pin_output_push_pull(LED_CAPS_LOCK_PIN);
            // gpio_write_pin(LED_CAPS_LOCK_PIN, LED_PIN_ON_STATE);
            // gpio_set_pin_output_push_pull(LED_NUM_LOCK_PIN);
            // gpio_write_pin(LED_NUM_LOCK_PIN, LED_PIN_ON_STATE);
```

**2. Remove the `indicators` block from `info.json`.** In the current default
branch, QMK itself also lights these LEDs whenever the computer reports a lock
as on, and it gets the LED pins from this block. Delete these five lines:

```json
    "indicators": {
        "caps_lock": "C8",
        "num_lock": "B6",
        "on_state": 1
    },
```

Older guides (for example the one on Reddit, written for the
`hall_effect_playground` branch) only mention step 1. On the current default
branch step 1 alone removes the power-on flash, but the LEDs would still follow
the lock state. With both steps the build compiles for ANSI and ISO. I haven't
checked it on a real keyboard, so confirm the LEDs stay off on yours.

**Alternative to step 2, without editing `info.json`:** add this to
`lock_indicator.c` (or your `keymap.c`). It tells QMK not to drive the LEDs. Still
do step 1 as well, otherwise the LEDs can stay lit if a lock is on when the
keyboard starts.

```c
bool led_update_user(led_t led_state) {
    return false; // don't drive the blue Caps/Num Lock LEDs
}
```

These edits only affect the two blue LEDs. The other indicator LEDs (battery,
Mac/Win, Bluetooth) and the lighting added by this project are untouched.

To undo, restore Keychron's files:

```bash
cd ~/qmk_firmware
git checkout keyboards/keychron/k10_he/k10_he.c keyboards/keychron/k10_he/info.json
```

## How it works

- The code is a single function, `rgb_matrix_indicators_advanced_user()`, which
  QMK calls once per lighting frame (normally every 16 ms) after the lighting
  effect has drawn the keys.
- It reads the lock state with `host_keyboard_led_state()`. That is a value QMK
  keeps in memory and updates when the computer sends a Caps/Num Lock change, so
  there is no polling and the change shows up on the next frame.
- For each key whose lock is on, it reads back the colour the effect just
  rendered from the LED driver's buffer and works out its full-brightness
  colour. Keys that were already bright enough then breathe: the colour fades in
  a loop between that full-brightness colour and a darker copy of the key's own
  colour, and the result is written back.
- The first frame after boot scans the keymap once (layers 0 to 3) to find the
  LEDs under the Caps Lock and Num Lock keys. This only happens once.
- When a lock is off, the code draws nothing for that key. The normal lighting
  shows through, so it returns to its previous colour exactly.

## Limitations

- **Hardware and driver:** written and compiled for the K10 HE, which uses the
  `snled27351_spi` LED driver. To read the key's colour, the file contains a copy
  of the driver's internal buffer layout (`lock_snled_buf_t`). If Keychron changes
  that driver, the copy must be updated. Other Keychron HE boards that use the
  same driver might work with small changes, but that hasn't been tested.
- **Backlight off:** QMK doesn't draw indicators while the backlight is off or
  asleep (for example after an idle timeout), so the lock lighting also doesn't
  show then. It comes back as soon as the backlight wakes up.
- **Effects that skip LEDs:** it assumes the lighting effect redraws every LED
  each frame, which is what the standard effects and per-key RGB do. An effect
  that leaves some LEDs untouched between frames could leave a key bright for a
  moment after the lock turns off.
- **Fast colour changes:** with an effect that changes colour over time (such as
  rainbow), a key can switch between breathing and steady as its colour crosses
  the threshold, and the colour itself keeps moving. It's not an issue with a
  solid colour or per-key colours.
- **Wireless:** the lock state is read the same way on every connection, but it
  has mainly been checked in the code and a build, so test Bluetooth and the 2.4
  GHz dongle on your own keyboard.

## Troubleshooting

**The key doesn't light up.**
Check that the lock state really changes (the lock is on in the OS), that the
backlight is on, and that the key is `KC_CAPS` or `KC_NUM` on one of the first four
layers of your keymap.

**The build fails with `static assertion failed`.**
One of your settings is outside its allowed range. The message names the setting.
Open the settings block in `lock_indicator.c` and fix the value.
Note that `LOCK_BREATHE_MIN` was renamed `LOCK_BREATHE_MIN_PERCENT` and now takes a
percentage (0 to 100) instead of a 0 to 255 value.

**The build fails with `redefined` or `expected expression` on a `LOCK_...` line.**
Change settings only by editing the values in the settings block of
`lock_indicator.c`, and give the two on/off settings (`LOCK_BRIGHTEN_ADDITIVE`,
`LOCK_NUM_INVERTED`) a value of exactly `true` or `false`. A `#define` of the same
name somewhere else (for example in a `config.h`), or one without a value, stops
the build.

**The build fails with an error about `driver_buffers` or `snled27351`.**
Keychron has probably changed the LED driver. Open an issue with the full error
output and your QMK/Keychron commit.

**`qmk flash` can't find the keyboard.**
Make sure it's in bootloader mode (see step 4), or use QMK Toolbox with the `.bin`
file instead. On Linux you may need `udev` rules for the bootloader. QMK's setup
offers to install them.

**`dfu-suffix: not found` during the build.**
Install `dfu-util` (it provides `dfu-suffix`). `qmk setup` normally does this for you.


## Build and flash

These steps use Keychron's official QMK fork. The board is defined in
`keyboards/keychron/k10_he/`, with `ansi` and `iso` variants.

### 1. Install the QMK CLI and get the firmware source

```bash
python3 -m pip install qmk
qmk setup Keychron/qmk_firmware
```

This clones Keychron's repository to `~/qmk_firmware` and installs the build
tools. Answer `y` when it asks to install missing dependencies. On Windows, use
the [QMK MSYS](https://msys.qmk.fm/) environment and run the same commands in
it.

### 2. Add the keymap

Use `ansi` or `iso` to match your keyboard. The examples below are for ANSI.

```bash
cd ~/qmk_firmware/keyboards/keychron/k10_he/ansi/keymaps

# start from Keychron's stock keymap
cp -r keychron locklight

# copy the ALL files from this repository into it
cp /path/to/lock_indicator locklight/
```

To combine it with my other firmware mods ([OS profile switch](https://github.com/red9350/Keychron-HE-OS-Switch-Profiles-firmware-mod/tree/main) and [HE calibration guard](https://github.com/red9350/Keychron-HE-Calibration-Guard-firmware-mod/tree/main)), put all the `.c` files in
one keymap folder and list them in a single `rules.mk` containing:

```make
VIA_ENABLE = yes
SRC += calibration_guard.c lock_indicator.c os_switch_profile.c
```

If you also want to turn off the blue Caps/Num Lock LEDs, do the two edits in
[Optional: turn off the blue Caps/Num Lock LEDs](#optional-turn-off-the-blue-capsnum-lock-leds)
now, before compiling.

### 3. Compile

```bash
cd ~/qmk_firmware
qmk compile -kb keychron/k10_he/ansi -km locklight
```

For the ISO model, use `keychron/k10_he/iso` (and put the keymap folder under
`.../k10_he/iso/keymaps/` in step 2).

A successful build ends with a line like
`Creating binary load file for flashing: ... keychron_k10_he_ansi_locklight.bin`,
and the finished file is saved in the `qmk_firmware` folder as
`keychron_k10_he_ansi_locklight.bin`.

### 4. Flash

Put the keyboard into bootloader mode (from Keychron's instructions for this
board):

1. Disconnect the USB cable.
2. Set the mode switch to **Cable**.
3. Hold down the **Esc** key (or press the reset button underneath the space
   bar) and keep it held.
4. Plug the USB cable back in.

Then either let QMK flash it:

```bash
qmk flash -kb keychron/k10_he/ansi -km locklight
```

or open `keychron_k10_he_ansi_locklight.bin` in
[QMK Toolbox](https://github.com/qmk/qmk_toolbox) and press **Flash**. The
keyboard restarts on its own when it's done.

Flashing can reset settings stored on the keyboard, so check your lighting and
key remaps in [Keychron Launcher](https://launcher.keychron.com/) afterwards.

### Going back to stock

Flash Keychron's official firmware the same way (QMK Toolbox, or Keychron's
firmware page), or compile the unmodified keymap. If you edited `k10_he.c` and
`info.json` to turn off the blue LEDs, restore them first, otherwise the result
isn't stock:

```bash
cd ~/qmk_firmware
git checkout keyboards/keychron/k10_he/
qmk compile -kb keychron/k10_he/ansi -km keychron
```

/* Caps Lock / Num Lock key lighting for the Keychron K10 HE
 * =========================================================
 *
 * While the HOST (your operating system) reports Caps Lock / Num Lock as ON,
 * the matching key is lit up brighter than the rest of the keyboard. When the
 * lock turns off, nothing is drawn and the key goes back to its normal colour.
 * The state comes from host_keyboard_led_state(), so it follows the real
 * system state and not just key presses.
 *
 *   - Every key is brightened to full brightness, keeping its hue and
 *     saturation (0,50,0 -> 0,255,0).
 *   - A key that was already bright enough breathes: instead of holding that
 *     full-brightness colour it fades in a loop between it and a darker copy
 *     of the key's own colour (0,200,0 -> between 0,255,0 and 0,120,0).
 *   - Optional "inverted Num Lock" mode (LOCK_NUM_INVERTED, below): the Num
 *     Lock key is dark while the lock is off, and while the lock is on it
 *     simply shows the colour set in your keyboard configuration, with none
 *     of the brightening or breathing above.
 *   - Optional colour override (LOCK_TOGGLED_ON_COLOR_OVERRIDE, below): a
 *     colour you pick is used as the starting point for all of this instead of
 *     the key's configured colour (inverted Num Lock ignores it).
 *
 * SETTINGS
 * --------
 * The settings are the #define lines in the SETTINGS block right below this
 * comment. Each one is already set to its default value, and the comment above
 * it says what that default is. To change a setting, edit the value on its
 * #define line and compile again. This comment explains every setting, with an
 * example.
 *
 *
 * LOCK_BREATHE_THRESHOLD_PERCENT        (default: 75, allowed: 1 to 101)
 *   A key breathes when its brightest colour channel is at least this percent
 *   of the maximum (255). Keys below it are brightened to full brightness and
 *   stay steady. The top of the breath is always the colour the key would have
 *   held if it were steady at full brightness.
 *   Example:  LOCK_BREATHE_THRESHOLD_PERCENT set to 91
 *   91% of 255 is 232.05, so the cut-off is 233. A key coloured 0,210,0 is
 *   now held at a steady 0,255,0, whereas with the default of 75 (cut-off 192,
 *   since 75% of 255 is 191.25) it would breathe between 0,255,0 and a darker
 *   green (0,120,0 with the default LOCK_BREATHE_MIN_PERCENT). A key coloured 0,150,0 is held at a steady 0,255,0 in both cases.
 *   Use 100 so that only keys with a channel at exactly 255 breathe, or 101 to
 *   turn breathing off completely (every key is just held at full brightness).
 *
 * LOCK_BREATHE_PERIOD_MS                (default: 2000, must be above 0)
 *   How long one full breath (bright -> dark -> bright) takes, in milliseconds.
 *   Example:  LOCK_BREATHE_PERIOD_MS set to 4000
 *   One breath now takes 4 seconds, a slow and calm pulse. A value like 1000
 *   gives a quick pulse that is easier to notice from the corner of your eye.
 *
 * LOCK_BREATHE_MIN_PERCENT            (default: 60, allowed: 0 to 100)
 *   How dark the breathing gets at its dimmest point, as a percentage of the
 *   key's OWN colour (the colour it had before the lock was turned on), not of
 *   the brightened colour. Every colour channel is multiplied by it, so the
 *   hue stays the same. 100 means the dimmest point is the key's own colour,
 *   0 fades the key all the way to black.
 *   Example:  LOCK_BREATHE_MIN_PERCENT set to 75
 *   A key at 0,255,0 breathes between 0,255,0 and 0,191,0 (75% of 255). A key
 *   at 0,200,0 breathes between 0,255,0 (its full-brightness colour) and
 *   0,150,0 (75% of 200). The default of 60 is a deeper dip: 0,153,0 for the
 *   first key and 0,120,0 for the second.
 *
 * LOCK_BRIGHTEN_ADDITIVE                (default: false, allowed: true or false)
 *   Changes how the full-brightness colour is worked out. With false, all
 *   channels are multiplied by the same factor (hue and saturation kept). With
 *   true, the gap between the brightest channel and 255 is ADDED to
 *   every channel instead (hue kept, but the colour gets paler). It applies to
 *   steady keys and to the top of the breath of breathing keys alike.
 *   Example:  LOCK_BRIGHTEN_ADDITIVE set to true
 *   A key coloured 0,50,0 becomes 205,255,205 (pale green) instead of the
 *   0,255,0 (pure green) you get with false, and a breathing key at 0,200,0 breathes
 *   between 55,255,55 and 0,120,0 instead of between 0,255,0 and 0,120,0.
 *
 * LOCK_NUM_INVERTED                     (default: false, allowed: true or false)
 *   Turns on "inverted Num Lock" mode for the Num Lock key (Caps Lock is not
 *   affected). The key is switched OFF (dark) while Num Lock is off. While Num
 *   Lock is on, the key is left alone and shows exactly what your keyboard
 *   configuration gives it (the effect or per-key colour you set in Keychron
 *   Launcher), like any other key. None of the brightening or breathing
 *   described above is applied to this key, so the other settings above only
 *   affect the Caps Lock key. It also ignores LOCK_TOGGLED_ON_COLOR_OVERRIDE:
 *   the key always shows its real colour while Num Lock is on.
 *   Example:  LOCK_NUM_INVERTED set to true
 *   If you set the Num Lock key to blue in Keychron Launcher, it stays dark
 *   until you turn Num Lock on, then lights up in that blue, whatever the rest
 *   of the keyboard is doing.
 *
 * LOCK_TOGGLED_ON_COLOR_OVERRIDE         (default: -1 = off, allowed: -1 or 0x000000 to 0xFFFFFF)
 *   Normally the logic above starts from the colour the key already has (the
 *   effect or per-key colour from your keyboard configuration). Set this to a
 *   hex colour, written 0xRRGGBB (two hex digits each for red, green and blue),
 *   and that colour is used as the starting point instead, for both the Caps
 *   Lock and the Num Lock key, whatever colour the key really has. Everything
 *   else works the same on top of it: the brightening, the breathing and its
 *   threshold, and LOCK_BRIGHTEN_ADDITIVE. The key goes back to its real colour
 *   when the lock turns off. The exception is inverted Num Lock mode
 *   (LOCK_NUM_INVERTED): it ignores the override completely, and while Num Lock
 *   is on the Num Lock key shows its real colour. The override still applies to
 *   Caps Lock. The default -1 means "no override".
 *   Example:  LOCK_TOGGLED_ON_COLOR_OVERRIDE set to 0xFF8800
 *   0xFF8800 is red 255, green 136, blue 0 (orange). Its brightest channel is
 *   255, so with the defaults the locked keys breathe between 255,136,0 and
 *   153,82,0, whatever colour those keys normally have. With 0x003200
 *   (0,50,0) they would instead hold a steady 0,255,0. If you also turn on
 *   inverted Num Lock, the Num Lock key is dark until Num Lock is on, then
 *   shows its real colour (not 255,136,0), while Caps Lock still uses the
 *   override. A value of 0x000000 (black) is treated like a dark key and gives
 *   white.
 *
 * The two on/off settings must be exactly true or false. Out-of-range values
 * stop the build with an error message that names the setting. (Colour: use 0x
 * followed by six hex digits, or -1.)
 */
#include QMK_KEYBOARD_H
#include <lib/lib8tion/lib8tion.h> // sin8()

/* ===================== SETTINGS: edit the values here ===================== */

// Default: 75. A key breathes if its brightest colour channel is at least this
// percent of 255 (allowed: 1 to 101; 101 = no key ever breathes).
#define LOCK_BREATHE_THRESHOLD_PERCENT 75

// Default: 2000. Length of one full breath in milliseconds (must be above 0).
#define LOCK_BREATHE_PERIOD_MS 2000

// Default: 60. How dark the breathing gets, as a percent of the key's own
// colour (allowed: 0 to 100; 100 = no dimming, 0 = fades to black).
#define LOCK_BREATHE_MIN_PERCENT 60

// Default: false. true = brighten by adding to every colour channel (paler
// colours), false = multiply all channels (same colour, brighter).
#define LOCK_BRIGHTEN_ADDITIVE false

// Default: false. true = inverted Num Lock: the Num Lock key is dark while Num
// Lock is off and shows its normal configured colour while it is on.
#define LOCK_NUM_INVERTED false

// Default: -1 (off: use each key's own configured colour). Set it to a hex
// colour 0xRRGGBB (allowed: 0x000000 to 0xFFFFFF) to use that colour instead of
// the key's configured colour as the starting point for all the logic above.
// Inverted Num Lock (LOCK_NUM_INVERTED) ignores this setting completely.
#define LOCK_TOGGLED_ON_COLOR_OVERRIDE -1

/* ========================== end of settings =============================== */

#ifdef RGB_MATRIX_ENABLE

_Static_assert(LOCK_BREATHE_THRESHOLD_PERCENT >= 1 && LOCK_BREATHE_THRESHOLD_PERCENT <= 101, "LOCK_BREATHE_THRESHOLD_PERCENT must be 1-101");
_Static_assert(LOCK_BREATHE_PERIOD_MS > 0, "LOCK_BREATHE_PERIOD_MS must be above 0");
_Static_assert(LOCK_BREATHE_MIN_PERCENT >= 0 && LOCK_BREATHE_MIN_PERCENT <= 100, "LOCK_BREATHE_MIN_PERCENT must be 0-100");

_Static_assert(LOCK_BRIGHTEN_ADDITIVE == true || LOCK_BRIGHTEN_ADDITIVE == false, "LOCK_BRIGHTEN_ADDITIVE must be true or false");
_Static_assert(LOCK_NUM_INVERTED == true || LOCK_NUM_INVERTED == false, "LOCK_NUM_INVERTED must be true or false");
_Static_assert(LOCK_TOGGLED_ON_COLOR_OVERRIDE == -1 || (LOCK_TOGGLED_ON_COLOR_OVERRIDE >= 0 && LOCK_TOGGLED_ON_COLOR_OVERRIDE <= 0xFFFFFF), "LOCK_TOGGLED_ON_COLOR_OVERRIDE must be -1 (off) or a colour 0x000000-0xFFFFFF");

// Red, green and blue of LOCK_TOGGLED_ON_COLOR_OVERRIDE (unused while it is -1).
#    define LOCK_OVERRIDE_R (((uint32_t)LOCK_TOGGLED_ON_COLOR_OVERRIDE >> 16) & 0xFF)
#    define LOCK_OVERRIDE_G (((uint32_t)LOCK_TOGGLED_ON_COLOR_OVERRIDE >> 8) & 0xFF)
#    define LOCK_OVERRIDE_B ((uint32_t)LOCK_TOGGLED_ON_COLOR_OVERRIDE & 0xFF)

// Mirror of the (non-static) driver_buffers[] in drivers/led/snled27351-spi.c.
// It lets us read back the colour the effect has just rendered for an LED.
// If that driver struct ever changes, this mirror must be updated to match.
typedef struct {
    uint8_t pwm_buffer[192];
    bool    pwm_buffer_dirty;
    uint8_t led_control_buffer[24];
    bool    led_control_buffer_dirty;
} PACKED lock_snled_buf_t;
extern lock_snled_buf_t driver_buffers[];

static uint8_t lock_caps_led   = NO_LED;
static uint8_t lock_num_led    = NO_LED;
static bool    lock_leds_found = false;

// Find which LEDs sit under the Caps Lock / Num Lock keys by looking them up in
// the keymap (follows remaps, works for ANSI and ISO).
static void lock_find_leds(void) {
    for (uint8_t layer = 0; layer < 4; layer++) {
        for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
            for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                uint8_t led = g_led_config.matrix_co[row][col];
                if (led == NO_LED) continue;
                uint16_t kc = keymap_key_to_keycode(layer, (keypos_t){.row = row, .col = col});
                if (kc == KC_CAPS && lock_caps_led == NO_LED) lock_caps_led = led;
                if (kc == KC_NUM && lock_num_led == NO_LED) lock_num_led = led;
            }
        }
    }
    lock_leds_found = true;
}

// Position in the breath: 255 at the top, 0 at the bottom, once per period.
static uint8_t lock_breathe_wave(void) {
    uint8_t phase = (uint8_t)((timer_read32() % LOCK_BREATHE_PERIOD_MS) * 256 / LOCK_BREATHE_PERIOD_MS);
    return sin8(phase + 64); // starts at the top
}

// Read the colour already rendered for `led` and draw the "lock is on" version
// of it. The key is brightened to the colour it has at full brightness; if it
// was already bright enough (see LOCK_BREATHE_THRESHOLD_PERCENT) that colour
// is the top of a breathing animation instead of a steady colour, and the
// bottom of the breath is LOCK_BREATHE_MIN_PERCENT of the key's own colour.
static void lock_brighten_led(uint8_t led, uint8_t led_min, uint8_t led_max) {
    if (led == NO_LED || led < led_min || led >= led_max) return;

    // The colour the logic below starts from: the override if one is set,
    // otherwise whatever the lighting effect has just drawn for this key.
    uint8_t r, g, b;
    if (LOCK_TOGGLED_ON_COLOR_OVERRIDE >= 0) {
        r = LOCK_OVERRIDE_R;
        g = LOCK_OVERRIDE_G;
        b = LOCK_OVERRIDE_B;
    } else {
        snled27351_led_t map;
        memcpy_P(&map, &g_snled27351_leds[led], sizeof(map));
        r = driver_buffers[map.driver].pwm_buffer[map.r];
        g = driver_buffers[map.driver].pwm_buffer[map.g];
        b = driver_buffers[map.driver].pwm_buffer[map.b];
    }

    uint8_t peak = r > g ? r : g;
    if (b > peak) peak = b;

    // The colour this key reaches at full brightness.
    uint8_t top_r, top_g, top_b;
    if (LOCK_BRIGHTEN_ADDITIVE) {
        uint8_t gap = 255 - peak; // r, g, b <= peak, so r + gap <= 255: no overflow
        top_r       = r + gap;    // dark key -> white
        top_g       = g + gap;
        top_b       = b + gap;
    } else if (peak == 0) {
        top_r = top_g = top_b = 255; // dark key: use white
    } else {
        top_r = (uint16_t)r * 255 / peak;
        top_g = (uint16_t)g * 255 / peak;
        top_b = (uint16_t)b * 255 / peak;
    }

    // "peak is at least X% of 255", done in integers: breathe between the
    // full-brightness colour (top) and a darker copy of the key's own colour
    // (bottom). Both are the same hue, so the colour fades along a straight line.
    if ((uint16_t)peak * 100 >= (uint16_t)LOCK_BREATHE_THRESHOLD_PERCENT * 255) {
        uint8_t wave = lock_breathe_wave();
        uint8_t low_r = ((uint16_t)r * LOCK_BREATHE_MIN_PERCENT + 50) / 100; // rounded to nearest
        uint8_t low_g = ((uint16_t)g * LOCK_BREATHE_MIN_PERCENT + 50) / 100;
        uint8_t low_b = ((uint16_t)b * LOCK_BREATHE_MIN_PERCENT + 50) / 100;
        top_r         = low_r + (uint16_t)(top_r - low_r) * wave / 255;
        top_g         = low_g + (uint16_t)(top_g - low_g) * wave / 255;
        top_b         = low_b + (uint16_t)(top_b - low_b) * wave / 255;
    }

    rgb_matrix_set_color(led, top_r, top_g, top_b);
}

// Inverted Num Lock: the key is dark while the lock is off. While it is on we
// draw nothing, so the key keeps the colour your keyboard configuration gives it.
// This mode ignores LOCK_TOGGLED_ON_COLOR_OVERRIDE completely.
static void lock_draw_num_inverted(bool num_lock_on, uint8_t led_min, uint8_t led_max) {
    if (num_lock_on) return;
    if (lock_num_led == NO_LED || lock_num_led < led_min || lock_num_led >= led_max) return;
    rgb_matrix_set_color(lock_num_led, 0, 0, 0);
}

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (!lock_leds_found) lock_find_leds();

    led_t host = host_keyboard_led_state();
    if (host.caps_lock) lock_brighten_led(lock_caps_led, led_min, led_max);
    if (LOCK_NUM_INVERTED) {
        lock_draw_num_inverted(host.num_lock, led_min, led_max);
    } else if (host.num_lock) {
        lock_brighten_led(lock_num_led, led_min, led_max);
    }

    return true;
}

#endif // RGB_MATRIX_ENABLE

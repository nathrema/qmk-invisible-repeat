# QMK Invisible Repeat
Repeat key functionality without the key.

## Why?

A repeat key, although useful, takes up space on the keyboard. In the [Alternate Keyboard Layouts](https://discord.gg/pjhz8QtjE2) community we'd rather have that space for other keys.

#### Invisible Repeat
Invisible repeat turns every key into a leader key, while you define the activator keys. Pressing a leader key outputs it's character as normal. Pressing an activator key while the leader key is held down outputs the leader key's character again. That's it!

Imagine we set our activator key to `<space>` and want to type the word `fee`.  
Normally that would look like this:  
`f keydown`
`f keyup`
`e keydown`
`e keyup`
`e keydown`
`e keyup`

With invisible repeat, it looks like this:  
`f keydown`
`f keyup`
`e keydown`
`<space> keydown`
`<space> keyup`
`e keyup`

Only the first character in a chord sequence triggers a repeat.

## Usage

To start, import `invisible_repeat.h`
```
import "../invisible-repeat.h"
```

Next, define your activator keys.
```
void keyboard_post_init_user(void) {
    set_invisible_repeat_activator(KC_E, KC_SPC);
}
```

Flash!

## Options
These are put into your `config.h` and change how invisible repeat functions.

#### INVISIBLE_REPEAT_TERM
`#define INVISIBLE_REPEAT_TERM 40`  
The window in which pressing an activator key outputs the leader key.  
Defaults to `40`.

#### INVISIBLE_REPEAT_NO_TIMER
`#define INVISIBLE_REPEAT_NO_TIMER`  
Disables the timer entirely.  
Defaults to `false`.


## Install

1. Copy `invisible_repeat.h` to your keyboard's keymap directory.  
For example: `qmk_firmware/keyboards/<keyboard brand>/<keyboard name>/<keyboard version>/keymaps`

2. Create a keymap using QMK's [Configurator](https://config.qmk.fm).

3. Create a folder for your layout. Let's call it `example`.

4. Download `keymap.json` to the `example` folder.
  
5. Convert the keymap to code.  
`qmk json2c keymap.json > keymap.c`  

8. Flash your firmware.  
`qmk flash -kb <your keyboard> -km example`

## FAQ

**Isn't this just combos?**  
It is similar to a combo with 2 distinct differences:  
1. The pressed keys still output their characters.
2. Every key triggers the combo (rather than having to define each manually).

**How do I type a repeat of the activator key?**  
By default both activator keys act as activators for each other.

**How do I define more activator keys?**  
Only 2 activator keys are supported.

**Which layout should I learn?**  
If you'd like to learn more about Alternate Keyboard Layouts, join us in our [discord](https://discord.gg/pjhz8QtjE2). We are always happy to help.

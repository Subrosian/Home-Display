# Home Display

A smart display for [Home Assistant](https://www.home-assistant.io), similar in use to a Nest Hub or Echo Show. It runs [ESPHome](https://esphome.io) firmware on a Waveshare ESP32-P4-WIFI6-Touch-LCD-7B (7", 1024×600).

## What it does

- Shows the time (12 or 24-hour), date and weather
- Has brightness and volume sliders on its Settings screen
- Works as a Home Assistant voice assistant. Say "Okay Nabu" (or "Hey Jarvis" or "Hey Mycroft", chosen in Home Assistant) or tap the microphone. Replies are spoken and shown on screen
- Say "Stop" to cut off a reply or an alarm, or the wake word to interrupt and ask something else
- Runs several timers at once, set by voice or on the screen, with large countdowns on the clock page
- Joins your Wi-Fi from a phone, with no computer needed
- Has a settings web page for brightness, volume, night mode, wake word, microphone and changing Wi-Fi
- Can dim the screen at night, between times you choose

Good to know about timers:

- Timers set on the screen are not known to Home Assistant, and are lost if the display restarts
- Cancelling a voice timer on the screen removes it from the display only. Home Assistant keeps counting it silently

Music streaming is not planned.

## Installing

You need the board, a speaker connected to it, a USB cable, 2.4 GHz Wi-Fi, and Home Assistant with a voice assistant set up.

There is no ready-made firmware file to download (see [why](#licenses-and-credits)), so your computer builds it. These steps are for a Mac or Linux. The first build downloads several gigabytes and can take a while.

1. **Install uv**, which fetches everything else: follow [its instructions](https://docs.astral.sh/uv/getting-started/installation/). Then open a new terminal window and install ESPHome:

   ```
   uv tool install --python 3.13 esphome==2026.12.3
   ```

2. **Download this project.** Get "Source code (zip)" from the [latest release](https://github.com/Subrosian/Home-Display/releases/latest) and unpack it. In the terminal, type `cd `, drag the unpacked folder into the window and press Return.

3. **Choose your passwords.** Make your own copy of the example file, then open `secrets.yaml` in a text editor and replace all three:

   ```
   cp secrets.yaml.example secrets.yaml
   ```

   Keep this file safe and private. You need it for updates.

4. **Install it.** Connect the board's "USB TO UART" port to the computer and run the command below. If it asks, choose the USB serial port. This replaces whatever is on the board.

   ```
   esphome run home-display.yaml
   ```

   When the clock page appears, press Ctrl+C to stop showing the log.

5. **Update the Wi-Fi chip** if the screen shows an orange button for it. Tap it and leave the power connected until the display restarts.

6. **Join your Wi-Fi.** On your phone, join the "Home Display Setup" network with the password shown on the screen, and pick your Wi-Fi. Setup closes 15 minutes after power-on; unplug the display and plug it back in to reopen it.

7. **Add it in Home Assistant** under Settings > Devices & services. If it isn't found there, add the ESPHome integration by hand with the address shown on the display.

To change settings, open the address shown on the display's Settings screen in a browser on your home network. The user name is `admin` and the password is `web_password` from your `secrets.yaml`. The page isn't encrypted, so don't make it reachable from the internet.

For the weather, enter the name of your Home Assistant weather entity, such as `weather.home`, under Weather entity on that page. To also see today's high and low, open the options of this device under ESPHome in Home Assistant and allow it to perform Home Assistant actions.

Later updates can go over Wi-Fi: `esphome run home-display.yaml --device <address>`. Leave the display on for at least a minute afterwards. If it restarts sooner, it goes back to the previous version.

If the screen stays black after many quick restarts, the display is in safe mode. Leave it on for a minute, then unplug it and plug it back in.

## 100% AI developed

All of this project's own code, configuration and documentation was written by AI: Claude, by Anthropic, using Claude Code. A person decided what to build and tested it on the real device, but did not write the code. The third-party work listed below belongs to its own authors.

It is a hobby project with no warranty. Review it yourself before relying on it, and don't use its timers for anything where a missed alarm would be dangerous.

## Licenses and credits

Copyright (C) 2026 Subrosian

This project's own code is licensed under the GNU General Public License, version 3: [text](LICENSE). You can use, change and share it. If you share it or something built from it, you must do so under the same license and include the source. It comes with no warranty.

The work of others keeps its own license, as listed here.

### Included in this repository

| What | From | License |
|---|---|---|
| `components/captive_portal/` (Wi-Fi setup page) | [ESPHome](https://github.com/esphome/esphome) | C++ files GPLv3, Python file MIT: [text](LICENSES/ESPHome.txt) |
| Board and screen settings, checked against and partly based on | [M5-Tab5-ESPHome-LVGL](https://github.com/Axellum/M5-Tab5-ESPHome-LVGL) | MIT: [text](LICENSES/M5-Tab5-ESPHome-LVGL.txt) |
| Board, screen and voice settings, checked against and partly based on | [jarvis-panel](https://github.com/joelhagvall/jarvis-panel) | MIT: [text](LICENSES/jarvis-panel.txt) |
| Audio settings, based on | [esphome-audio-stack](https://github.com/n-IA-hane/esphome-audio-stack) and [esphome-intercom](https://github.com/n-IA-hane/esphome-intercom) | MIT: [text](LICENSES/esphome-audio-stack-and-esphome-intercom.txt) |
| Wake word and "Stop" behavior and sensitivity values, based on | [Home Assistant Voice PE](https://github.com/esphome/home-assistant-voice-pe) | MIT (its configuration files): [text](LICENSES/ESPHome.txt) |

`components/captive_portal/captive_index.h` was changed on 2026-12-29 to add a "Show password" box. `tools/make_setup_page.py` makes that change, and contains the readable version of it. The other files in that folder are unchanged copies.

### Downloaded when you build

These are not stored here, but end up in the firmware you build.

| What | License |
|---|---|
| [ESPHome](https://github.com/esphome/esphome) | GPLv3 (C++), MIT (the rest) |
| [esphome-audio-stack](https://github.com/n-IA-hane/esphome-audio-stack) | MIT, with its own [third-party notices](https://github.com/n-IA-hane/esphome-audio-stack/blob/v2026.12.2/THIRD_PARTY_NOTICES.md) |
| [microWakeWord](https://github.com/kahrendt/microWakeWord) and its [models](https://github.com/esphome/micro-wake-word-models) | Apache 2.0 |
| [Voice PE](https://github.com/esphome/home-assistant-voice-pe) sounds | See the license in that project |
| [Inter](https://github.com/rsms/inter) font | SIL Open Font License 1.1 |
| [Material Design Icons](https://github.com/Templarian/MaterialDesign-Webfont) weather and button icons | See the [license](https://github.com/Templarian/MaterialDesign/blob/master/LICENSE) in that project |
| [ESP-SR](https://github.com/espressif/esp-sr) (echo cancelling) | Espressif's MIT variant, for use on Espressif products only |
| [ESP-IDF](https://github.com/espressif/esp-idf), [ESP-Hosted](https://github.com/espressif/esp-hosted-mcu) and other Espressif components | Mostly Apache 2.0; see each component |

Building the firmware for yourself is fine. **Before giving a built firmware file to anyone else**, check these licenses together. ESPHome's GPLv3 asks you to offer the complete source under compatible terms, and Espressif's product-only condition may conflict with that.

[echo-dot-assist](https://github.com/Gamer92000/echo-dot-assist) inspired the idea. None of its code is used here.

Product names belong to their owners. This project is not affiliated with or endorsed by any of them.

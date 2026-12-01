# Project contributions

## Farzam

Worked on composing and sending messages from the device.

- IMU readings, tilt-based dot/dash selection and tap detection.
- Button presses and holds for confirming symbols, spacing, backspacing and sending.
- Morse draft editor and the Tilt, Tap and Last message menu options.
- Multiline OLED text, menu rendering and send feedback.
- USB transmission of the draft and three LED confirmation blinks.
- Real-board tap measurements, cooldown comparisons and analysis.

Input code is in `src/input/`. Display rendering code is in `src/display.c`, and send-confirmation blink logic is part of `src/led.c`.

## Bao

Worked on receiving messages and playing them on the device.

- USB message reception, length checks and frame-ending validation.
- Communication state machine and message queues.
- OLED task for incoming messages.
- LED Morse playback and USB echo of received messages.

Serial communication code is in `src/com/`. OLED task is part of `src/display.c`, and LED playback task is now part of `src/led.c`.

# DeepPhaser

## Unreleased

- Changed the pole/zero editor to a filter selector and magnitude response plot. Knob labels, ranges, readouts, and defaults follow the selected filter.
- Added five filters: `classic phaser` (band-pass), `classic phaser2` (low-pass), `stack bandpass` (1–8 stages), `brickwall` (8th- or 16th-order Butterworth low-pass), and `triangle` (eight pole/zero pairs).
- Removed pole/zero dragging and saved `POLE_ZERO` data. Existing projects retain their parameter values and open in the default filter mode.
- Changed the barberpole LFO to use a mode selector (free, tempo, triple, or dot) and discrete divisions. Tempo modes lock to the host transport.
- Fixed reversed tempo division labels so they match the actual rates.
- Removed the phase reset button and menu item, division interpolation, and the PPQ sync and tempo snap toggles.
- Changed the Edit Color panel to preview colors live, offer built-in presets, and set text and chart background colors separately. Existing color settings migrate automatically.
- Changed dial controls. Double-click a dial or click its value to edit it. Ctrl/Cmd+click resets the default. Dragging hides the cursor and restores it to its starting position on release.
- Removed the dial right-click menu.

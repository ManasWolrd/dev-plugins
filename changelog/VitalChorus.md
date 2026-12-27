# VitalChorus

## Unreleased

- Improved the feedback low-pass filter so its −3 dB point matches the cutoff and its high-frequency response more closely follows the analog filter.
- Changed the LFO to use a mode selector (free, tempo, triple, or dot) and discrete divisions from `0` to `1/16`. Smaller divisions run faster. At 120 BPM, `1/16` runs at 8 Hz.
- Changed the editor size to 530 × 210 pixels.
- Removed division interpolation, PPQ sync and tempo snap toggles, and the phase reset menu item. Tempo modes now lock to the host transport.
- Changed the Edit Color panel to preview colors live, offer built-in presets, and set text and chart background colors separately. Existing color settings migrate automatically.
- Changed dial controls. Double-click a dial or click its value to edit it. Ctrl/Cmd+click resets the default. Dragging hides the cursor and restores it to its starting position on release.
- Removed the dial right-click menu.

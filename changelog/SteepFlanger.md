# SteepFlanger

## Unreleased

- Changed the time and spectral views in IIR mode to be read-only: the time view hides the FIR response curve and shows a hint instead, and both views no longer respond to drag edits.
- Changed the barberpole LFO to use a mode selector (free, tempo, triple, or dot) and discrete divisions. Tempo modes lock to the host transport.
- Fixed reversed tempo division labels so they match the actual rates.
- Changed the barberpole speed range, default speed, enable switch label, and panel title.
- Changed the Edit Color panel to preview colors live, offer built-in presets, and set text and chart background colors separately. Existing color settings migrate automatically.
- Changed dial controls. Double-click a dial or click its value to edit it. Ctrl/Cmd+click resets the default. Dragging hides the cursor and restores it to its starting position on release.
- Removed the dial right-click menu.

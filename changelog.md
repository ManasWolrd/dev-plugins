## VitalChorus

- Changed: the feedback low-pass now uses a Nyquist-matched (Ivantsov) SVF1 instead of a bilinear one-pole. The −3 dB point stays exactly at the cutoff and the top octave no longer warps toward Nyquist (worst-case deviation from the analog prototype drops from ~9 dB to ~1 dB).
- Changed: the LFO rate is split into a mode (free / tempo / triple / dot) and a discrete division knob. Divisions no longer interpolate, the rate table order was fixed so a smaller division is faster, and the range is now `0` … `1/16` (`1/16` = 8 Hz at 120 BPM).
- Changed: the editor is laid out from fixed component sizes (70×90 dial cells), which makes it 530×210.
- Removed: tempo division interpolation, the PPQ-sync / tempo-snap toggles and the phase reset menu item. Every tempo mode now locks phase to the host transport.
- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## SteepFlanger

- Changed: LFO rates use the same redesign as VitalChorus — a mode dropdown (free / tempo / triple / dot) plus discrete divisions, always locked to the host transport.
- Fixed: tempo division labels were inverted relative to the actual rate; the table is now monotonic and matches its labels.
- Changed: the barberpole speed range, its default, the enable switch label and the panel title were adjusted to fit the new selector.
- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## DeepPhaser

- Changed: the pole/zero map editor is replaced by a prototype filter selector (`filter` dropdown) and a plot of the prototype magnitude response. Each mode names and ranges its own knobs on the shared `param1`–`param3` slots (labels, value readouts and Ctrl/Cmd+click defaults come from the mode).
- Added: prototype modes — `classic phaser` (band-pass), `classic phaser2` (low-pass), `stack bandpass` (band-pass stacked 1–8 times, using every parallel section), `brickwall` (Butterworth low-pass, 8th order or 16th via the `16th` toggle) and `triangle` (fixed 8 pole/zero pairs approximating a triangle on the dB axis).
- Removed: pole/zero dragging and the stored `POLE_ZERO` state; existing projects restore their parameters and otherwise start from the default mode.
- Changed: the barberpole LFO rate uses the same redesign as VitalChorus — a mode dropdown plus discrete divisions, always locked to the host transport.
- Fixed: tempo division labels were inverted relative to the actual rate; the table is now monotonic and matches its labels.
- Removed: the phase reset button and menu item, tempo division interpolation, and the PPQ-sync / tempo-snap toggles.
- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## DispersiveDelay

- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## GreenVocoder

- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging a dial or bar hides the cursor and restores it at the drag start position on release.
- Changed: flat bar controls adjust by vertical dragging, open the value editor on double-click, and reset to the default with Ctrl/Cmd+click; clicking the bar no longer jumps the value and the right-click menu is removed.

## Resonator

- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.
- Removed: the per-band "set all" dial actions (dispersion, damp, gain, decay, mix).

## VitalReverb

- Added: tooltips for the `cut` and `flat` switches, explaining that both only take effect while `freeze` is on.
- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## WarpCore

- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

## STTR

- Changed: the instruction-set name shown in the preset panel is uppercase (`SSE2` / `SSE4` / `AVX` / `AVX2` / `FMA` / `NEON`), matching the other plugins.
- Changed: the Edit Color panel replaces manual color-file editing with live previews, built-in presets, and separate text and chart background colors. Existing color settings migrate automatically.
- Changed: dials open the value editor on double-click (or a click on the value text) and reset to the parameter default with Ctrl/Cmd+click; the right-click menu is removed. Dragging hides the cursor and restores it at the drag start position on release.

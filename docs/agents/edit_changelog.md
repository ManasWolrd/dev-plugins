## Changelog

- Maintain a single root `CHANGELOG.md` for all plugins.
- Each plugin has an independent section tracking changes since its own latest release.
- Use `## <Plugin Name>` headings and concise bullet points.
- Start entries with Added, Changed, Improved, Fixed, Removed, or Deprecated, as appropriate.
- Record only notable user-facing changes.
- For shared component changes, update every affected plugin's section independently.
- Treat each section as an editable summary, not an append-only development log.
- Merge, revise, or remove entries when subsequent changes supersede them.
- Do not separately record fixes to features that have not yet been released.
- Omit empty sections.
- When preparing a plugin release, archive and clear only the corresponding plugin's section.
- Never modify another plugin's pending changes as part of a release.

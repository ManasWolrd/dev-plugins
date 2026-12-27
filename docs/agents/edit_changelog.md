## Changelog

- Maintain a dedicated `changelog/` directory at the repository root.
- Each plugin has its own `changelog/<PluginName>.md` file.
- Maintain a complete version history for each plugin.
- Use `# <Plugin Name>` as the document title.
- Use `## Unreleased` for pending changes and `## <Version>` for released versions.
- Do not include release dates.
- List versions in reverse chronological order.
- Use concise bullet points starting with Added, Changed, Improved, Fixed, Removed, or Deprecated, as appropriate.
- Record only notable user-facing changes.
- For shared component changes, update every affected plugin's changelog independently.
- Treat the Unreleased section as an editable summary, not an append-only development log.
- Merge, revise, or remove unreleased entries when subsequent changes supersede them.
- Do not separately record fixes to features that have not yet been released.
- Omit empty Unreleased sections.
- When preparing a plugin release, rename its Unreleased section to the corresponding version number.
- Preserve all previously released version entries.
- Never modify another plugin's changelog as part of a release.
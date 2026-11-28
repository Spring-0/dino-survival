---
name: arkscale-unreal-ui
description: Validate ArkScale Unreal Editor bridge operations and build or review original CommonUI inventory, crafting, and player-stat screens.
---

Read the [Windows setup](../../../docs/roadmap.md) for the pinned editor workflow and phase limits.

- Confirm the open project, worktree, map, and installed tool catalog before writing. Use one editor writer and save only the approved packages. Reopen assets and inspect the changed paths after saving.
- Keep authoring usable in native Unreal tools. Prefer the Epic bridge for supported editor operations. Try the pinned soft-ue-cli bridge when the native toolset cannot complete the required UMG operation. Record which operation ran through which bridge or through manual editing.
- Keep item and player state behind ArkScale-owned interfaces and expose display state to CommonUI widgets. Keep actions and validation on the gameplay side. Use project-owned input actions, screen stacks, and focus rules.
- Review the Widget Blueprint in the designer and in PIE. Verify keyboard/mouse and gamepad navigation, initial and restored focus, Back behavior, empty and selected states, and readability at target resolutions. Pair color cues with text, shape, or icons.
- In Phase 0, use a disposable level and blank widget fixture. Begin runtime UI feature implementation after the phase gate passes.

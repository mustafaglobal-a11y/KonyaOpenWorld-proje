# Development Roadmap

## Milestone 0 — Repository and project foundation
- [x] Create the repository and initial documentation.
- [x] Add the Unreal project descriptor and game/editor targets.
- [x] Add a C++ third-person character, camera boom and keyboard/mouse input.
- [ ] Generate project files and compile against the selected Unreal Engine installation.

## Milestone 1 — First playable greybox
- Create a small test map with a ground plane, collision and lighting.
- Add a player start and verify movement, camera and jump.
- Establish the initial Konya local coordinate origin and scale.
- Add a measured test route and coordinate validation markers.

## Milestone 2 — Konya city-centre data slice
- Acquire a bounded OpenStreetMap extract and record attribution/licence.
- Validate terrain elevation source and coordinate reference system.
- Convert roads, footprints and terrain into tiled Unreal content.
- Review alignment against licensed reference material.

## Milestone 3 — Landmark blockout and atmosphere
- Block out the Mevlana Museum surroundings and Alaaddin Hill area.
- Add day/night lighting and basic weather controls.
- Replace blockout assets only when suitable reference data is available.

## Milestone 4 — Gameplay expansion
- Add interaction, vehicles, navigation and mission systems after the city slice is stable.

## Validation rule
No milestone is marked complete until its build/test evidence is recorded. The repository scaffold is not yet a compiled or packaged game.

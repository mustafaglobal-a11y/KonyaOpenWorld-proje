# KONYA OPEN WORLD

Unreal Engine 5.6 C++ open-world city project focused on a grounded exploration experience inspired by Konya, Türkiye.

## Current source systems
- Third-person player movement, camera, jump and vehicle interaction
- Arcade-style drivable vehicle pawn with chase camera and enter/exit
- Procedural city blockout with road grid, sidewalks, building massing, facade-window placeholders, parks, trees, street props and landmark target zones
- Ambient pedestrian wandering
- Runtime day/night lighting cycle
- Minimal HUD and keyboard controls
- [Claude master implementation brief](Docs/CLAUDE_MASTER_TASK.md)
- [Art direction guide](Docs/ART_DIRECTION.md)
- [Character asset strategy](Docs/CHARACTER_ASSET_STRATEGY.md)
- [Audio asset pipeline](Docs/AUDIO_ASSET_PIPELINE.md)
- [Asset license register](Docs/ASSET_LICENSES.md)
- [Production asset plan](Docs/PRODUCTION_ASSET_PLAN.md)
- [Real-world geodata pipeline](Docs/REAL_WORLD_DATA_PIPELINE.md)
- Original SVG project logo
- GeoJSON-to-local-meters preparation script and geospatial data workflow

## Controls
- W/A/S/D: walk or drive
- Mouse: third-person camera
- Space: jump on foot
- E: enter a nearby vehicle / exit the current vehicle

## Open and build
1. Install Unreal Engine 5.6 and the matching C++ build toolchain.
2. Clone this repository.
3. Open the KonyaOpenWorld.uproject file and allow Unreal to generate project files.
4. Build the KonyaOpenWorldEditor target in Development Editor configuration.
5. Open the project in Unreal Editor and run the default level.

## Important limitations
The generated city is a gameplay blockout, not a surveyed or 1:1 recreation of Konya. Named Mevlana and Alaaddin zones are placeholders. The vehicle is an arcade pawn, not a complete Chaos Vehicles simulation. Pedestrians use simple wandering and do not yet have full traffic/navigation intelligence. No final 3D assets, scanned landmark meshes, licensed texture pack, audio suite, save/load, mission system, or packaged executable is included yet.

This repository has not been compiled or run in this environment. Treat the source as an expanded implementation candidate until built and tested in Unreal Engine 5.6.


## Prototype audio
Generate original placeholder sound effects with `python Scripts/generate_prototype_audio.py`. See [audio pipeline](Docs/AUDIO_ASSET_PIPELINE.md).

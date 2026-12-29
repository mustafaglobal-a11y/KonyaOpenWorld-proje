# KONYA OPEN WORLD

A staged Unreal Engine 5 open-world project aiming to recreate Konya, Türkiye, using verified geographic and visual references.

## Current status
This is the initial source-and-production scaffold, not a finished or directly playable Unreal project. It establishes the project rules, architecture, data pipeline, and first C++ gameplay foundation.

## Target
- Engine: Unreal Engine 5 (exact minor version to be pinned when the development machine is confirmed)
- Platform: Windows PC
- World strategy: real geospatial data, streamed in regional tiles
- Initial playable slice: Konya city centre, then expansion to all districts

## Start here
1. Read `Docs/PROJECT_BRIEF.md`.
2. Read `Docs/TECHNICAL_ARCHITECTURE.md`.
3. Read `Docs/REAL_WORLD_DATA_PIPELINE.md`.
4. Review `Docs/CLAUDE_HANDOFF.md` before Claude edits anything.
5. Add the `Source/KonyaOpenWorld` folder to the Unreal project generated with the chosen UE5 version.

## Important
Do not claim the world is a 1:1 reconstruction until road/building coverage, scale, height, and visual references have been validated. Respect source licences and attribution requirements for all map, imagery, and 3D data.

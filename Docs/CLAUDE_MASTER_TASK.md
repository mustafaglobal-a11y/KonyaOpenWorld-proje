# CLAUDE MASTER TASK — KONYA OPEN WORLD

You are the implementation engineer for this Unreal Engine 5.6 C++ project:
https://github.com/mustafaglobal-a11y/KonyaOpenWorld-proje

## Delivery goal
Turn the current foundation into the most complete, coherent, buildable first playable open-world city experience that can reasonably be delivered in one integrated implementation pass. Do not stop after a plan or a small demo. Inspect the entire repository first, preserve existing work, implement the systems, compile, run, test, and fix errors where your environment permits.

## Non-negotiable honesty
- Do not claim that real Konya has been recreated accurately unless geometry and placement are sourced and validated.
- Do not invent landmark coordinates, street layouts, building dimensions, or historical details.
- Clearly label any placeholder geometry and any unverified real-world data.
- Do not claim compilation, testing, or packaging unless actually performed.
- Do not delete existing files or overwrite unrelated work.

## Required work
1. Audit all existing C++ and project configuration for UE 5.6 compatibility.
2. Complete a coherent third-person character controller and camera. For human characters, DO NOT spend time modeling a custom cast from scratch: integrate existing, properly licensed, rigged character collections and animation libraries. Prioritize Epic's free City Sample Crowds pack for ambient pedestrians, and MetaHuman for a small number of close-up named characters where performance permits. Validate UE 5.6 compatibility, skeletons, materials, animation blueprints, LODs, and licensing before integration. If a pack cannot be downloaded in the coding environment, create the integration-ready folder structure, documented import steps, and adapter/retarget setup; never fabricate the asset files.
3. Implement drivable vehicles with enter/exit, responsive steering, acceleration, braking/reverse, collision, and a chase camera. If a full Chaos Vehicles setup is not feasible, clearly separate the arcade prototype from a physically simulated vehicle implementation.
4. Implement pedestrian/NPC movement with safe spawn placement and performance-aware population management. Populate the city using the City Sample Crowds character assets rather than primitive human meshes. Reuse UE mannequin-compatible or MetaHuman-compatible skeletons and retarget locomotion, idle, turn, talk, and interaction animations. Use varied outfits/material instances and LOD/crowd budgets. Do not commit copyrighted third-party asset binaries unless the license explicitly permits redistribution.
5. Implement a time-of-day system and lighting that can be tuned in-editor.
6. Implement interaction prompts, a HUD, pause/settings, save/load, and a simple mission/waypoint framework.
7. Improve procedural city generation: roads, intersections, sidewalks, blocks, building silhouettes, windows, streetlights, trees, parks, plazas, and landmark placeholder zones. Use instancing and configurable parameters.
8. Add a real-world data import pipeline for OpenStreetMap/GeoJSON or other legally usable sources. Keep attribution and license notes. Do not silently bake unverified data into the world.
9. Establish a clear asset pipeline for meshes, materials, textures, audio, and LODs. Prefer existing licensed packs for characters, vehicles, buildings, and props; do not spend the schedule recreating assets that already exist. Run Scripts/generate_prototype_audio.py and import its original WAV outputs, then wire ambience, vehicle idle, footsteps, and UI cues into the playable level with appropriate Sound Classes, attenuation, looping, and concurrency. Do not substitute a flat concept image for 3D game assets.
10. Add automated validation where practical, packaging instructions, controls, performance guidance, and known limitations.
11. Add a visually coherent UI/brand direction and original placeholder SVG artwork where useful.
12. Import and validate the original OBJ blockout meshes already in Content/Models (vehicle and apartment) where the editor supports them; create appropriate materials/collision and clearly label them as prototypes. Do not assume the meshes are production assets.\n13. Update README and docs so a new developer can open, build, and run the project.

## Technical expectations
- Target Unreal Engine 5.6.
- Prefer modular actors/components and data-driven configuration.
- Avoid hard-coded engine asset assumptions beyond stable built-in primitives.
- Ensure input mappings exist for every bound action/axis.
- Ensure spawned actors have safe collision handling and sensible lifetimes.
- Keep code compiling against UE 5.6 APIs. If uncertain, verify against the installed engine rather than guessing.
- Use world partition / data layers only when there is a concrete configured setup; do not merely name-drop them.
- Make performance choices explicit: instanced static meshes, spawn limits, tick intervals, and scalable detail.

## Real-world fidelity
Build the city around verifiable geographic data, not arbitrary grids presented as Konya. Provide a reproducible acquisition/conversion process and cite source/licensing requirements. Landmark zones should be clearly marked as blockout until replaced with measured geometry and approved reference assets.

## Final response
Report exactly what changed, list what was actually compiled/tested, link the commit and the remaining blockers. Never call the game finished if it is not compiled and packaged.
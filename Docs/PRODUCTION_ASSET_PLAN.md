# Production asset plan

## Human population
Use Epic City Sample Crowds as the primary ambient population source (see Docs/CHARACTER_ASSET_STRATEGY.md). Use a small MetaHuman cast for named dialogue characters. Reuse compatible locomotion and everyday interaction animation sets, retargeted to a small number of skeleton families. Validate IK Rig / IK Retargeter, Animation Blueprint, clothing fit, facial setup where needed, LODs, crowd significance, and animation update budgets.

## Vehicles
Use an existing licensed vehicle pack with exterior/interior meshes, wheel setup, collision, and supported physics integration. Separate static display models from drivable vehicles. Validate wheelbase, pivot, collision, suspension, wheel animation, steering, braking, reverse, camera, and enter/exit interaction. Do not describe the current arcade pawn as a finished vehicle simulation.

## Buildings and street props
Prefer modular architecture packs with facade variants, doors, windows, balconies, roofs, storefronts, street furniture, traffic signs, lamps, vegetation, and road markings. Build a consistent Central Anatolian visual palette through material instances, not by claiming generic packs are exact Konya buildings. Important landmarks require measured reference, provenance, and approval before detailed recreation.

## Environment and geography
Use verifiable OpenStreetMap / GeoJSON inputs and preserve source attribution. Separate road/footpath networks from building footprints and terrain. Keep source and local projected coordinates in the data pipeline. Use streaming/instancing for population-scale scenes and profile before increasing density.

## Audio
Start with original generated prototype WAVs from Scripts/generate_prototype_audio.py. Replace or layer them with licensed field recordings and sound libraries. Use separate Sound Classes and concurrency/attenuation settings.

## Definition of ready
An asset is not integrated until it is present in the Unreal Content Browser, correctly scaled, has appropriate collision/LODs/materials, and has been tested in a running level. A URL in a manifest is a candidate source, not an imported asset.

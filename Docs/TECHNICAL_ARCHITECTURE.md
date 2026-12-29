# Technical Architecture

## Engine
Unreal Engine 5, C++ for core systems and Blueprint for tuning/content authoring.

## Runtime layers
- `World`: world origin, coordinate conversion, region registry.
- `Streaming`: region/tile loading and unloading.
- `Geospatial`: source-coordinate metadata and conversion adapters.
- `Environment`: time-of-day, weather, sky and lighting.
- `Gameplay`: player, interaction, vehicles and mission systems (later phases).
- `Validation`: debug overlays, coordinate probes and data coverage reports.

## World partition
Use UE5 World Partition and Data Layers. Keep imported geographic content split into manageable tiles. Avoid one monolithic level.

## Coordinate strategy
Keep source data in a documented projected coordinate reference system. Convert to a local Unreal coordinate frame with a recorded origin and scale. Never mix latitude/longitude degrees directly with Unreal centimetres.

## Content conventions
- Stable IDs for geographic features.
- Source and licence metadata stored alongside imported datasets.
- Deterministic asset naming: `AREA_FEATURE_TYPE_ID`.
- Separate raw, processed and in-engine data.

## Quality gates
- Coordinate alignment check.
- Known-distance scale check.
- Road connectivity check.
- Building-footprint coverage check.
- Landmark visual-reference review.
- Performance test on representative hardware.

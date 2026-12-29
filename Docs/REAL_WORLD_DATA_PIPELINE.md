# Real-World Data Pipeline

## Data categories
- Roads and paths
- Building footprints and heights (where available)
- Terrain elevation
- Land use and vegetation
- Water features
- Administrative boundaries
- Landmark reference photography and models

## Candidate sources
- OpenStreetMap: roads, paths, building footprints and selected tags. Follow ODbL attribution/share-alike obligations.
- Copernicus DEM or other appropriately licensed elevation datasets: terrain.
- Official municipal or national open-data portals: preferred where terms permit.
- Original photography and commissioned/created 3D assets: landmark visual fidelity.

## Required metadata per dataset
`source_name`, `source_url`, `retrieved_at`, `licence`, `attribution_text`, `coverage`, `coordinate_reference_system`, `processing_steps`.

## Pipeline stages
1. Acquire a bounded region.
2. Validate source licence and coverage.
3. Normalize coordinate reference system.
4. Repair geometry and remove invalid records.
5. Split into spatial tiles.
6. Generate terrain/road/building representations.
7. Import to Unreal.
8. Compare against trusted reference maps and imagery.

## Restrictions
Do not scrape or redistribute proprietary satellite imagery, commercial map tiles, or protected 3D assets without permission. A visually plausible model is not proof of exactness.

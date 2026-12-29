# Real-world city data pipeline

## Current state
The current procedural environment is synthetic gameplay blockout geometry. It is not a surveyed or 1:1 recreation of Konya, and its roads and named landmark zones must not be treated as real-world coordinates.

## Suggested source workflow
1. Obtain road, building-footprint, park, and water geometry for the intended Konya study area from OpenStreetMap or another source whose terms permit the intended use.
2. Preserve the original export, source URL, acquisition date, attribution, and applicable license.
3. Convert a GeoJSON FeatureCollection to local-meter coordinates with:
   ```bash
   python Scripts/prepare_osm_geojson.py konya-export.geojson Content/Data/konya-local.json --origin-lon LONGITUDE --origin-lat LATITUDE
   ```
4. Use a UE editor importer to read the normalized JSON, create splines for roads, footprints for buildings, and data layers for districts. Validate imported geometry against the source before treating it as accurate.
5. Replace placeholder landmark zones with separately sourced, measured assets. Record author, source, license, modifications, and attribution for each asset.

## Coordinate notes
The helper uses a local tangent-plane approximation suitable for a limited city-sized area. For large regions, use a proper projected CRS and GIS toolchain. Keep one documented origin for every export and never mix origins silently.

## Asset quality
- Road centerlines and building footprints are source data, not finished meshes.
- Add sidewalks, curbs, facades, roof detail, signs, street furniture, vegetation, and collision as separate UE assets.
- Use Nanite, LODs, and HLODs selectively; profile on target hardware.
- Keep high-resolution source textures and scanned assets outside Git if repository size becomes a concern; use Git LFS only when configured.
- Do not scrape or redistribute imagery or 3D models without permission.

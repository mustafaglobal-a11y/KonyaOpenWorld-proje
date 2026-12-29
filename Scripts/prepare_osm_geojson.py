#!/usr/bin/env python3
"""Normalize an OSM/GeoJSON export into local-meter coordinates for a UE import tool.

This script deliberately does not download data. Acquire an export from a source whose
license permits your use, retain its attribution, then run this converter.
"""
import argparse
import json
import math
from pathlib import Path

EARTH_RADIUS_M = 6378137.0

def convert_position(position, origin_lon, origin_lat):
    lon, lat = float(position[0]), float(position[1])
    lat0 = math.radians(origin_lat)
    x = math.radians(lon - origin_lon) * EARTH_RADIUS_M * math.cos(lat0)
    y = math.radians(lat - origin_lat) * EARTH_RADIUS_M
    result = [round(x, 3), round(y, 3)]
    if len(position) > 2:
        result.extend(position[2:])
    return result

def convert_nested(value, origin_lon, origin_lat):
    if isinstance(value, list) and value and isinstance(value[0], (int, float)):
        return convert_position(value, origin_lon, origin_lat)
    if isinstance(value, list):
        return [convert_nested(item, origin_lon, origin_lat) for item in value]
    return value

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Source GeoJSON FeatureCollection")
    parser.add_argument("output", type=Path, help="Destination normalized JSON")
    parser.add_argument("--origin-lon", type=float, required=True, help="Longitude of local origin")
    parser.add_argument("--origin-lat", type=float, required=True, help="Latitude of local origin")
    parser.add_argument("--source", default="OpenStreetMap export", help="Human-readable source")
    parser.add_argument("--attribution", default="© OpenStreetMap contributors", help="Required attribution")
    args = parser.parse_args()

    data = json.loads(args.input.read_text(encoding="utf-8"))
    if data.get("type") != "FeatureCollection":
        raise SystemExit("Input must be a GeoJSON FeatureCollection.")
    features = []
    for index, feature in enumerate(data.get("features", [])):
        geometry = feature.get("geometry") or {}
        if not geometry:
            continue
        features.append({
            "id": str(feature.get("id", index)),
            "geometry_type": geometry.get("type", "Unknown"),
            "coordinates_m": convert_nested(geometry.get("coordinates"), args.origin_lon, args.origin_lat),
            "properties": feature.get("properties") or {}
        })

    result = {
        "schema_version": 1,
        "coordinate_system": "local tangent plane approximation; meters; X east, Y north",
        "origin": {"longitude": args.origin_lon, "latitude": args.origin_lat},
        "source": args.source,
        "attribution": args.attribution,
        "feature_count": len(features),
        "features": features
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"Wrote {len(features)} features to {args.output}")

if __name__ == "__main__":
    main()

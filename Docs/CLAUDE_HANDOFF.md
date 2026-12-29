# Claude Handoff — Review Protocol

You are reviewing the KONYA OPEN WORLD project scaffold.

## Your task
1. Review the architecture and C++ starter code for Unreal Engine 5 compatibility.
2. Identify compile/runtime risks and missing module configuration.
3. Keep the project modular and data-driven.
4. Do not invent geographic facts or claim exact coverage without evidence.
5. Preserve licence and source provenance requirements.
6. Return changes as a patch or pull request, with a concise summary and test instructions.

## Do not
- Replace the geospatial pipeline with hand-drawn approximate roads.
- Put large raw GIS datasets into Git.
- commit credentials, API keys, or proprietary source assets.
- claim that the project is a complete game or that the code has been compiled unless it has actually been tested in Unreal.

## Review output
- Findings by severity
- Files changed
- Compatibility assumptions (UE5 minor version)
- Validation performed
- Remaining blockers

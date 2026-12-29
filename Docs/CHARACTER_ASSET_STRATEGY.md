# Character asset strategy — Konya Open World

## Decision
Use existing, licensed, rigged character collections. Do not spend development time creating a custom human cast from primitive meshes. The goal is a believable, varied city population with animation and performance support.

## Preferred integration order

### 1. Epic City Sample Crowds — primary ambient population
Fab listing: https://www.fab.com/listings/903037e9-e1ac-4f41-96e8-1683c6fa7ad4

The listing describes a free Unreal Engine-only pack with rigged head/body meshes, clothing parts fitted to six body types, and Blueprint customization. It is specifically intended for UE-based products. Verify the pack's current engine compatibility and license terms inside Fab before import. Use it as the primary pedestrian/crowd source.

### 2. MetaHuman — close-up named characters
Fab sample: https://www.fab.com/listings/0281d63e-71f7-4e07-a344-5fa721ac4d35
Official licensing: https://www.metahuman.com/license

Use a small number of MetaHuman characters for important dialogue and close camera shots. They are fully rigged for body and face, but high-fidelity settings can be expensive. Use LODs and scalability settings, and avoid spawning large numbers of full-quality MetaHumans.

### 3. Animation reuse
Adobe Mixamo FAQ: https://helpx.adobe.com/tr/creative-cloud/faq/mixamo-faq.html

Mixamo provides humanoid character and animation resources under its stated terms. Use only after checking the current terms and retargeting compatibility. Prioritize walk, idle, run, turn, talk, sit, and everyday interaction clips. Save imported source assets and document their origin.

## Integration requirements
- Check engine version and plugin dependencies before importing.
- Keep third-party asset files out of Git unless redistribution is explicitly permitted. Prefer documented import steps and the asset manager/launcher workflow.
- Use one or a small number of compatible skeleton families; configure IK Rig and IK Retargeter where needed.
- Set up animation blueprints with locomotion state machines and distance matching only if supported.
- Use per-instance material variation and clothing combinations to reduce visual repetition.
- Configure LODs, animation update rate optimization, significance-based crowd throttling, and spawn/despawn distances.
- Replace the current primitive pedestrian visual mesh when the real crowd pack is integrated.
- Never claim the assets are integrated until the actual pack has been imported into the Unreal project and verified in-editor.

## Candidate alternative packs
Fab also lists paid NPC collections such as:
- https://www.fab.com/listings/7b54aa51-7629-4d4e-aec9-9ab6f6fc9855
- https://www.fab.com/bundles/64a6ec41-aebf-49dc-b754-efc2d8c83622

These are optional alternatives, not required purchases. Do not buy anything without the user's explicit decision.

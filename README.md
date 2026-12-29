# KONYA OPEN WORLD

Unreal Engine 5.6 C++ open-world project foundation for a staged recreation of Konya, Türkiye.

## Included
- Unreal project descriptor and game/editor targets
- Third-person character with spring-arm camera
- Keyboard/mouse movement and jump input
- Runtime-generated city greybox: ground, road grid, building collision, green pockets and plaza placeholders
- Geospatial architecture, data pipeline and development roadmap

## Controls
- W / A / S / D: move
- Mouse: camera
- Space: jump

## Open
Open `KonyaOpenWorld.uproject` using Unreal Engine 5.6. Allow Unreal to generate project files and compile the C++ module. The game mode spawns a generic prototype city at runtime.

## Accuracy and build status
The runtime city is a generic greybox for movement and collision tests, not a 1:1 Konya model. The project source has not been compiled or packaged in this environment. The next production phase is to import licence-compliant, coordinate-validated terrain, road and building data for central Konya.

# eSports Transitions

An OBS Studio transition plugin with clean, minimal broadcast transitions: flat panels, hairline accent lines and smooth motion. It adds two transitions: **eSports Style** for scene changes and **eSports Replay** for replays and highlights.

## eSports Style

| Style | Description |
|---|---|
| Line Wipe | Straight wipe led by a thin accent line |
| Chevron Panel | Solid chevron panel sweeps across, hiding the cut |
| Hex Reveal | Hexagon cells grow in from the center |
| Shard Drift | Old scene breaks into triangles that drift away |
| Staggered Bands | Flat bands slide in and out in a stagger |
| Slice Slide | Slices push out in alternating directions as the next scene follows |
| Wave Wipe | Wipe with a gently curved edge and accent line |
| Dot Grid | Grid of dots grows into the next scene |
| Scale Fade | Subtle zoom with a crossfade |
| Soft Wipe | Wide feathered wipe |
| Circle Reveal | Expanding circle with an accent ring |
| Split Doors | Two flat panels close on an accent seam, then open |
| Logo Stinger | Layered flat wipes with your logo |
| Panel Cascade | Vertical panels drop in like dominoes |
| Card Flip | 3D card flip on a flat background |
| Square Grid | Grid of squares grows into the next scene |
| Team Split | Diagonal split in both team colors with both team logos |
| Progress Line | Scene dims while a thin line fills, then cuts |
| Bar Stack | Flat bars stack in and push the scene out |
| Random | Picks a different style each time |

## eSports Replay

| Style | Description |
|---|---|
| Rewind Push | Scene pushes backwards with a small ◀◀ icon |
| Freeze Fade | Scene freezes and desaturates, then fades into the replay |
| Badge Wipe | Flat banner sweeps across, pausing mid-screen with your logo (e.g. a REPLAY badge) |
| Focus Pull | Blur out, replay comes into focus |
| Aperture | Flat iris blades close and open on the replay |
| Card Slide | Scene shrinks into a rounded card that slides to the next |
| Picture-in-Picture | Scene shrinks into a corner box while the replay fills the screen |
| Iris | Circle closes, then opens on the replay |
| Vertical Reel | Scenes scroll past vertically and settle on the replay |
| Fast-Forward Return | Directional motion blur with a small ▶▶ icon back to live |
| Live Dot | Crossfade with a red LIVE dot and thin red border |
| Random | Picks a different style each time |

## Settings

Both transitions share the same settings (Team 2 Logo is eSports Style only).


- **Style** and **Easing** (Linear, Smooth, Snappy, Ease Out)
- **Primary / Secondary Color** (accent and panel colors; defaults are white and charcoal)
- **Direction** (angle for directional styles) and **Accent Line Width** (0 hides the lines)
- **Logo Image**, **Team 2 Logo** (Team Split), **Logo Size** and **Show Logo On Every Style** (always shown on Split Doors, Logo Stinger and Team Split)
- **Sound Effect** and **Sound Volume** (played at transition start)

Duration is set with OBS's normal transition duration.

## Building

Built with the [OBS plugin template](https://github.com/obsproject/obs-plugintemplate) for Windows, macOS and Ubuntu. See its wiki for local build instructions; GitHub Actions builds all platforms on push and pull requests.

# eSports Style

An OBS Studio transition plugin with broadcast-style eSports effects, all inside a single **eSports Style** transition.

## Styles

| Style | Description |
|---|---|
| Slash Wipe | Diagonal cut with a glowing edge |
| Chevron Push | Arrow chevrons sweep across, revealing the next scene |
| Hex Grid Reveal | Honeycomb cells pop in from the center |
| Shard Shatter | Old scene breaks into triangles that fly away |
| Stripe Stinger | Team-colored bands slide in and out |
| RGB Split Glitch | Channel split, block displacement and scanlines |
| Datamosh Melt | Columns drip and smear into the next scene |
| Digital Dissolve | Pixelated block dissolve with glowing edges |
| Speed Lines Zoom | Zoom punch with radial blur and speed lines |
| Light Sweep Flash | Light bar sweep with a white flash cut |
| Shockwave Ripple | Distortion ring expanding from the center |
| Split Doors (VS Slam) | Two panels slam shut with screen shake, then open |
| Logo Stinger | Layered color wipes with a spinning logo |
| Panel Cascade | Vertical panels drop in like dominoes |
| Card Flip | 3D scoreboard-style card flip |
| Circuit Trace | Glowing circuit lines grow, then cells fill with the next scene |
| Team Split | Diagonal split in both team colors with both team logos |
| Countdown Bars | Ready-up style segmented timer ticks down before the cut |
| Kill-feed Slide | Angled banners stack in and push the scene out |
| Random | Picks a different style each time |

## Settings

- **Style** and **Easing** (Linear, Smooth, Snappy, Ease Out)
- **Primary / Secondary Color** (team colors)
- **Direction** (angle for directional styles) and **Edge Glow**
- **Logo Image**, **Team 2 Logo** (Team Split), **Logo Size** and **Show Logo On Every Style** (always shown on Split Doors, Logo Stinger and Team Split)
- **Sound Effect** and **Sound Volume** (played at transition start)

Duration is set with OBS's normal transition duration.

## Building

Built with the [OBS plugin template](https://github.com/obsproject/obs-plugintemplate) for Windows, macOS and Ubuntu. See its wiki for local build instructions; GitHub Actions builds all platforms on push and pull requests.

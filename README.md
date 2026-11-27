# eSports Style

An OBS Studio transition plugin with broadcast-style eSports effects. It adds two transitions: **eSports Style** for scene changes and **eSports Replay** for replays and highlights.

## eSports Style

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

## eSports Replay

| Style | Description |
|---|---|
| Rewind Scrub | VHS-style tracking, roll and noise with a blinking ◀◀ icon |
| Slow-Mo Freeze | Scene freezes, desaturates and vignettes, then bursts into the replay with a color flash |
| Replay Badge Wipe | Angled banner sweeps across, pausing mid-screen with your logo (e.g. a REPLAY badge) |
| Lens Focus Pull | Blur out with light leaks, replay comes into focus |
| Camera Shutter | Iris blades close in team colors, flash, then open on the replay |
| Frame Strip | Scene shrinks into a film strip frame that slides to the next frame |
| Instant Replay Box | Scene shrinks into a glowing corner box while the replay fills the screen |
| Spotlight Burst | Spotlight closes in, then bursts open with rays |
| Highlight Reel Spin | Scenes spin past on a reel and lock onto the replay |
| Fast-Forward Return | Directional speed blur, streaks and a ▶▶ icon back to live |
| Live Snap | Red LIVE pulse rings and dot, glitch cut, red border flash |
| Random | Picks a different style each time |

## Settings

Both transitions share the same settings (Team 2 Logo is eSports Style only).


- **Style** and **Easing** (Linear, Smooth, Snappy, Ease Out)
- **Primary / Secondary Color** (team colors)
- **Direction** (angle for directional styles) and **Edge Glow**
- **Logo Image**, **Team 2 Logo** (Team Split), **Logo Size** and **Show Logo On Every Style** (always shown on Split Doors, Logo Stinger and Team Split)
- **Sound Effect** and **Sound Volume** (played at transition start)

Duration is set with OBS's normal transition duration.

## Building

Built with the [OBS plugin template](https://github.com/obsproject/obs-plugintemplate) for Windows, macOS and Ubuntu. See its wiki for local build instructions; GitHub Actions builds all platforms on push and pull requests.

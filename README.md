# Cloudy
Cloudy renders volumetric clouds on the CPU and saves them as a PNG you can use as a wallpaper.

# Usage

## Download
Get `cloudy.exe` and `cloudSettings.dat` from the [latest release](https://github.com/GauthamRNair/Cloudy/releases/latest) and keep them in the same folder. The program won't run without `cloudSettings.dat`.

## Running
```bash
.\cloudy.exe
```
This makes `cloudWallpaper.png` (1920x1080). It takes about 2 min or a few seconds with the textures saved.

The first run generates the noise textures and saves them as `ATex.bin` and `BTex.bin` (~8MB). Later runs reuse them, and the camera is fixed, so you get the same sky each time until you pass `--regen`.

Flags:
- `-o`, `--out <file>`: save to a different filename
- `-r`, `--regen`: regenerate the textures (new sky)

To set it as your wallpaper, right-click `cloudWallpaper.png` and choose "Set as desktop background".

## Settings
`cloudSettings.dat` can be edited without recompiling:
- `SHAPE_SCALE`: size of the cloud shapes
- `DETAIL_SCALE`: size of the detail noise
- `EROSION_STRENGTH`: how much detail noise eats into the edges
- `COVERAGE`: how much of the sky is cloud
- `LAYER_BOTTOM`, `LAYER_TOP`: height of the cloud layer

## Building
The stb headers are included. Run:
```bash
make
```
 `make clean` uses `del`, so it's Windows-only. `make preview` builds `preview.exe`, which dumps slices of the texture bins to `Previews/` for debugging.

`consts.h` still holds the resolution, camera, light position, `MAX_STEPS`, `STEP_SIZE`, and `SIGMA`.

# How it works
1. Tileable 3D Perlin-Worley and Worley noise make the cloud shapes and detail.
2. The shape noise gets remapped by `COVERAGE`, then eroded by the detail noise, more so higher up.
3. A ray from the camera steps through the cloud layer, sampling density.
4. At each sample, a short march toward the light finds how much light gets there. That light is added up, weighted by the view transmittance, and the sky is blended in using the final transmittance.

# TODO
 - Turn into a windows application so you can preview the image and set it as wallpaper from the app
 - Add curl noise
 - Clean up density code and add actual height gradients
 - Improve the lighting

# Preview
![Cloudy render](cloudWallpaper.png)

# Credits
- Andrew Schneider and Nathan Vos, "The Real-time Volumetric Cloudscapes of Horizon Zero Dawn" (SIGGRAPH 2015). (or well I tried my best)
- [stb_image_write and stb_image](https://github.com/nothings/stb) by Sean Barrett (public domain/MIT)
- Sebastian Lague's [cloud video](https://www.youtube.com/watch?v=4QOcCGI6xOU) helped me with the concepts
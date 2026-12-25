# Cloudy
Cloudy renders a sky full of volumetric clouds and saves it as a PNG you can use as a desktop wallpaper. It builds the clouds from 3D noise and ray marches through them on the CPU.

# Usage

## Running
```bash
.\cloudy.exe
```
This creates `cloudWallpaper.png` (1920x1080) in the same folder. Every run makes a different sky. A render takes about 2 min.

Cloudy doesn't change your wallpaper by itself. To use the image as your wallpaper, right-click `cloudWallpaper.png` and choose "Set as desktop background".

## Recompiling
You need [stb_image_write.h](https://github.com/nothings/stb/blob/master/stb_image_write.h) in the project folder. It isn't included in this repo, so the build fails without it.

You can change these settings in `consts.h`:
- Image width and height (default 960x540)
- `COVERAGE`: how much of the sky is cloud
- `EROSION_STRENGTH`: how much the detail noise eats into cloud edges
- `DETAIL_SCALE`: the size of the small detail noise
- The height of the cloud layer
- The camera position and direction
- The ray marching step count and step size (more steps look better and render slower)

Then build:
```bash
g++ main.cpp perlin.cpp worley.cpp perlin-worley.cpp utils.cpp texture.cpp raymarcher.cpp -fopenmp -O2 -static -o cloudy.exe
```
`-fopenmp` spreads the render across your CPU cores. `-static` lets the exe run on machines without the MinGW runtime installed.

# How it works
1. **Noise.** Cloudy generates tileable 3D noise textures. Perlin-Worley noise gives the overall cloud shapes. Worley noise adds the smaller detail.
2. **Density.** The shape noise is remapped by `COVERAGE` to decide where clouds exist. Detail noise then erodes the edges, and the erosion gets stronger with height, so cloud bottoms stay solid and tops get wispy.
3. **Ray marching.** For each pixel, a ray goes from the camera through the cloud layer in steps, adding up density along the way.
4. **Shading.** Beer-Lambert transmittance turns the total density into how much light gets through. That value blends the pixel between sky blue and white.

# TODO
 - Turn into a windows application so you can preview the image and set it as wallpaper from the app
 - Add curl noise
 - Clean up density code and add actual height gradients
 - Add a light source to raymarch to in the clouds

# Preview
![Cloudy render](cloudWallpaper.png)

# Credits
- Andrew Schneider and Nathan Vos, "The Real-time Volumetric Cloudscapes of Horizon Zero Dawn" (SIGGRAPH 2015, Advances in Real-Time Rendering). The noise setup, coverage remap, and height-based erosion follow this talk(or well I tried my best).
- [stb_image_write](https://github.com/nothings/stb) by Sean Barrett, for writing the PNG.
- Got a fair amount of insight from Sebastian Lague's vid: [Here](https://www.youtube.com/watch?v=4QOcCGI6xOU)
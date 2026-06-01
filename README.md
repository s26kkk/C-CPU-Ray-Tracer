# Raytracer

A minimal CPU raytracer written in C++ using Whitted-style ray tracing.

## Features

- **Reflections** - Metallic surfaces with mirror-like reflections
- **Refractions** - Glass spheres with realistic light bending
- **Fresnel Effect** - Angle-dependent reflectivity on transparent materials
- **Soft Shadows** - Area light sampling for natural shadow softness
- **Basic Scene** - Spheres, plane floor with checkerboard pattern, multiple materials

## Build

```bash
g++ -std=c++17 -O3 main.cpp sphere.cpp plane.cpp -o raytracer
```

## Run

```bash
./raytracer [width] [height]
```

Examples:
```bash
./raytracer              # Default: 1200×600
./raytracer 1920 1080   # Full HD
./raytracer 800 400     # Faster render
```

This generates `image.ppm`.

## Output

The output is a PPM file (Portable Pixmap format), a simple text-based image format. Open with:
- `feh image.ppm`
- `gimp image.ppm`
- Or any image viewer that supports PPM

## Scene

The default scene includes:
- **Floor** - Diffuse checkerboard surface
- **Red sphere** - Matte diffuse material
- **Blue sphere** - Diffuse with subtle reflections
- **Mirror sphere** - High reflectivity metal
- **Glass sphere** - Transparent with refraction and Fresnel effect

Adjust material properties, sphere positions, or light settings in `main.cpp` to customize the scene.

# SoftwareRasterizerC

The aim of the project was to implement a simple yet performant enough software rasterizer. The core algorithm and implementation was based on the following documentation:
- Lisyarus' software rasterizer walkthrough -> https://lisyarus.github.io/blog/posts/implementing-a-tiny-cpu-rasterizer-part-1.html
- Scratchapixel Rasterization documentation -> https://www.scratchapixel.com/lessons/3d-basic-rendering/rasterization-practical-implementation/overview-rasterization-algorithm.html

The project is implemented in the C language, trying to minimize the amount of external dependencies being used (although some were used, mentioned later) just for the sake of working on a small, self-contained codebase as a refresher from the day job.
Some of the main features of the rasterizer:
- Depth testing
- Near and far clipping
- Vertex interpolation
- Albedo texturing
- Simple diffuse lighting
- Naive SMAAx4 support
- Very simple .obj file reader (enough to load a few sample meshes)
- Simple OMP-based multithreading and some SIMD instruction support for better performance

Some clips from meshes being rendered using the project:

https://github.com/user-attachments/assets/104854c8-eeeb-4ecd-9542-1deb07f89bfe

https://github.com/user-attachments/assets/1bc944f0-28a5-412e-9e14-3595197bf30a

External dependencies being used:
- SDL3 for window and input management -> https://wiki.libsdl.org/SDL3/INTRO-visualstudio
- OpenMP for simple multithreading support -> https://www.openmp.org/
- stb_image for loading texture files -> https://github.com/nothings/stb/blob/master/stb_image.h

Assets being used:
- Utah teapot -> https://graphics.cs.utah.edu/teapot/
- Male head -> https://sketchfab.com/3d-models/male-head-base-mesh-6a480c4603cd4768b615393e93dbd7d0
- Textures from polyhaven -> https://polyhaven.com/

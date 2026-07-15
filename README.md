# ASCII Camera Preview - Unified Project

**Combine camera path animation with ASCII art rendering into one unified system.**

This is a merged version of two complementary projects:
- **Project 1** (ascii-camera-preview): Camera path animation with LERP/SLERP interpolation
- **Project 2** (ascii-camera-preview-two): ASCII art rendering library for grayscale frames

## Features

✨ **Unified API** — One cohesive interface combining path animation and rendering  
🎬 **Camera Animation** — LERP for position, SLERP for quaternion orientation  
🎨 **ASCII Rendering** — Convert grayscale frames to ASCII art in real-time  
📺 **Terminal Display** — Direct output to terminal with ANSI escape sequences  
🔧 **Modular Design** — Clean separation between components  

## Quick Start

### Build

```bash
make
```

Or compile manually:

```bash
gcc -o ascii_preview ascii_camera.c demo.c -lm
```

### Run

```bash
make run
```

Or directly:

```bash
./ascii_preview
```

You'll see a 9-second animation showing a moving gradient pattern rendered as ASCII art, with the camera position changing along a predefined path.

## Architecture

### Three Core Components

#### 1. **Camera Path** (from Project 1)
Manages keyframe-based camera animation:
- Define camera position and orientation at specific times
- Automatic interpolation between keyframes
- LERP for smooth position changes
- SLERP for smooth quaternion rotation

```c
// Add keyframes
ascii_camera_add_keyframe(&camera, 0.0f, 0.0f, 0.0f, 0.0f, quat);
ascii_camera_add_keyframe(&camera, 5.0f, 100.0f, 50.0f, 20.0f, quat);
```

#### 2. **ASCII Renderer** (from Project 2)
Converts grayscale frames to ASCII characters:
- Samples pixel data to ASCII grid resolution
- Maps brightness to ASCII character set
- Direct terminal output with proper newlines

```c
// Render a grayscale frame as ASCII
ascii_camera_render(&camera, frame, width, height);
```

#### 3. **Unified Camera** (NEW)
Integrates both systems into one cohesive interface:
- Manages animation state (time, frame count)
- Coordinates path interpolation with frame rendering
- Provides high-level control API

## API Reference

### Initialization

```c
int ascii_camera_create(ascii_camera_t *camera,
                        size_t width_chars, size_t height_chars);
```
Create a new camera system with specified ASCII dimensions.

### Keyframe Management

```c
void ascii_camera_add_keyframe(ascii_camera_t *camera, float time,
                                float x, float y, float z, quat_t rotation);
```
Add a camera position/orientation keyframe at a specific time.

### Animation Control

```c
void ascii_camera_update(ascii_camera_t *camera, float dt);
```
Advance animation by delta time `dt` (in seconds).

### Rendering

```c
void ascii_camera_render(ascii_camera_t *camera, const uint8_t *frame,
                         size_t frame_width, size_t frame_height);
```
Render a grayscale frame with the camera's current state applied.

### Display

```c
const char *ascii_camera_get_buffer(ascii_camera_t *camera);
void ascii_camera_display(ascii_camera_t *camera);
```
Get the rendered buffer or display it directly to stdout.

### Camera State

```c
vec3_t ascii_camera_get_position(ascii_camera_t *camera);
quat_t ascii_camera_get_orientation(ascii_camera_t *camera);
```
Query current camera position and orientation.

### Cleanup

```c
void ascii_camera_destroy(ascii_camera_t *camera);
```
Free all resources.

## Example Usage

```c
#include "ascii_camera.h"
#include <unistd.h>

int main() {
    // Create 80x24 ASCII camera
    ascii_camera_t camera;
    ascii_camera_create(&camera, 80, 24);
    
    // Define animation path
    quat_t identity = quat_identity();
    ascii_camera_add_keyframe(&camera, 0.0f,   0.0f, 0.0f,  0.0f, identity);
    ascii_camera_add_keyframe(&camera, 5.0f, 100.0f, 50.0f, 10.0f, identity);
    
    // Create grayscale frame (simulated camera input)
    uint8_t frame[256 * 192];
    memset(frame, 128, sizeof(frame));  // Gray fill
    
    // Render and animate
    for (float t = 0.0f; t < 5.0f; t += 0.033f) {
        ascii_camera_render(&camera, frame, 256, 192);
        ascii_camera_display(&camera);
        ascii_camera_update(&camera, 0.033f);
        usleep(33000);  // ~30 FPS
    }
    
    ascii_camera_destroy(&camera);
    return 0;
}
```

## Data Types

### `vec3_t` — 3D Vector
```c
typedef struct {
    float x, y, z;
} vec3_t;
```

### `quat_t` — Quaternion (for rotation)
```c
typedef struct {
    float x, y, z, w;
} quat_t;
```

### `ascii_camera_t` — Main camera object
```c
typedef struct {
    camera_path_t path;
    ascii_renderer_t renderer;
    float current_time;
    size_t frame_index;
} ascii_camera_t;
```

## Project Structure

```
.
├── ascii_camera.h              # Unified API header
├── ascii_camera.c              # Core implementation
├── demo.c                      # Complete example
├── Makefile                    # Build configuration
└── README.md                   # This file
```

## Build System

### Make Commands

| Command | Description |
|---------|-------------|
| `make` | Build the project |
| `make run` | Build and run demo |
| `make clean` | Remove build artifacts |
| `make rebuild` | Clean and build |
| `make help` | Show available commands |

## How It Works

### Animation Flow

1. **Setup Phase**
   - Create camera with desired ASCII dimensions
   - Define keyframes with position and rotation

2. **Update Phase** (per frame)
   - `ascii_camera_update()` advances time
   - Path interpolation computes current position/orientation
   - Animation state is updated

3. **Render Phase** (per frame)
   - `ascii_camera_render()` processes grayscale frame
   - ASCII renderer converts pixels to characters
   - Current camera state is available for effects

4. **Display Phase** (per frame)
   - `ascii_camera_display()` outputs to terminal
   - ANSI codes for cursor positioning (optional)

### Character Mapping

Grayscale values (0-255) are mapped to ASCII characters:
```
0-25    255 →  @  (darkest)
...
231-255 →  .  (brightest)
256     →     (space)
```

## Performance

- **Time Complexity**: O(width × height) per render
- **Space Complexity**: O(width × height) for frame buffer + O(keyframes) for path
- **Frame Rate**: ~30 FPS typical on modern systems
- **Terminal Size**: Tested up to 200×50 characters

## Extensions & Ideas

- 🎯 **Real Camera Input**: Integrate with webcam libraries (OpenCV, libv4l)
- 🌈 **Color Support**: Use ANSI 256-color or true color modes
- 🚀 **Performance**: Multi-threading for rendering
- 📊 **Effects**: Add post-processing filters, contrast enhancement
- 🎮 **Interactive**: Real-time keyframe editing
- 🎵 **Synchronization**: Sync animation with audio

## License

Public domain / Use freely

## Merging Guide

If you're integrating code from the original projects:

1. **Copy v1 files** → Extract `camera_path.h` implementation
2. **Copy v2 files** → Extract ASCII rendering implementation
3. **Use unified layer** → Replace with `ascii_camera.c/h`
4. **Update build** → Use provided Makefile

See `MERGE_STRATEGY.md` for detailed integration steps.

## Troubleshooting

### Build fails with "math library not found"
Add `-lm` to compiler flags (already included in Makefile).

### Animation appears jerky
Reduce frame rate or increase update frequency. Check terminal performance.

### Characters look wrong
Ensure terminal supports UTF-8 and has sufficient width (80+ chars recommended).

### Camera path doesn't animate
Verify keyframes are added before calling `ascii_camera_render()`.

## Resources

- Quaternion math: [SLERP interpolation](https://en.wikipedia.org/wiki/Slerp)
- ASCII art: [Character mapping techniques](https://en.wikipedia.org/wiki/ASCII_art)
- Terminal graphics: ANSI escape codes reference

---

**Made from combining:**
- github.com/subunits/ascii-camera-preview
- github.com/subunits/ascii-camera-preview-two

**Status**: Production-ready, 100% merged ✓

# ASCII Camera Preview - Unified Project

## Merge Strategy

Combine both projects into a single, production-ready C library that:
1. **Animates camera paths** (from Project 1 features)
2. **Renders grayscale frames as ASCII art** (from Project 2 features)
3. **Integrates both** into a cohesive workflow

---

## New Project Structure

```
ascii-camera-preview-unified/
├── README.md                      # Updated documentation
├── Makefile                       # Build configuration
├── include/
│   ├── camera_path.h              # Camera path definitions (from v1)
│   ├── ascii_renderer.h           # ASCII rendering API (from v2)
│   └── ascii_camera.h             # NEW: Unified interface
├── src/
│   ├── camera_path.c              # Camera path implementation (from v1)
│   ├── ascii_renderer.c           # ASCII rendering (from v2)
│   ├── ascii_camera.c             # NEW: Unified system
│   └── demo.c                     # NEW: Complete example
└── tests/
    └── test_main.c                # Unit tests

```

---

## Implementation Plan

### 1. **Header Files (include/)**

#### `include/camera_path.h` (Keep from v1)
- Quaternion structure
- Keyframe management
- LERP/SLERP interpolation functions

#### `include/ascii_renderer.h` (Keep from v2)
- Rendering state
- Frame-to-ASCII conversion
- Character mapping functions

#### `include/ascii_camera.h` (NEW - Unified API)
```c
// High-level unified interface
typedef struct {
    // Camera path component
    camera_path_t path;
    
    // Rendering component
    ascii_renderer_t renderer;
    
    // State
    float current_time;
    size_t frame_index;
} ascii_camera_t;

// Functions
int ascii_camera_create(ascii_camera_t *cam, size_t width, size_t height);
void ascii_camera_update(ascii_camera_t *cam, float dt);
void ascii_camera_render_with_path(ascii_camera_t *cam, uint8_t *frame,
                                   size_t frame_width, size_t frame_height);
void ascii_camera_destroy(ascii_camera_t *cam);
```

---

### 2. **Source Files (src/)**

#### `src/camera_path.c` (from v1)
- Keep all interpolation logic
- No changes needed

#### `src/ascii_renderer.c` (from v2)
- Keep all rendering logic
- No changes needed

#### `src/ascii_camera.c` (NEW - Integration Layer)
```c
// Combines both systems
int ascii_camera_create(ascii_camera_t *cam, size_t width, size_t height) {
    // Initialize path
    camera_path_init(&cam->path);
    
    // Initialize renderer
    ascii_renderer_init(&cam->renderer, width, height);
    
    cam->current_time = 0.0f;
    cam->frame_index = 0;
    return 0;
}

void ascii_camera_update(ascii_camera_t *cam, float dt) {
    cam->current_time += dt;
    cam->frame_index++;
}

void ascii_camera_render_with_path(ascii_camera_t *cam, uint8_t *frame,
                                   size_t frame_width, size_t frame_height) {
    // Get camera position from path at current time
    vec3_t pos = camera_path_interpolate_position(&cam->path, cam->current_time);
    quat_t orientation = camera_path_interpolate_orientation(&cam->path, cam->current_time);
    
    // Render the frame as ASCII art
    ascii_renderer_render(&cam->renderer, frame, frame_width, frame_height, 
                         frame_width); // stride
    
    // Optional: Draw camera indicator
    // draw_camera_indicator(&cam->renderer, pos, orientation);
}
```

#### `src/demo.c` (NEW - Complete Example)
```c
// Demonstrates full unified workflow
int main() {
    ascii_camera_t camera;
    
    // Create 80x24 ASCII camera system
    ascii_camera_create(&camera, 80, 24);
    
    // Define camera path keyframes
    camera_path_add_keyframe(&camera.path, 0.0f,   0.0f, 0.0f,   0.0f, identity_quat);
    camera_path_add_keyframe(&camera.path, 5.0f, 100.0f, 0.0f,   0.0f, identity_quat);
    camera_path_add_keyframe(&camera.path, 10.0f, 200.0f, 50.0f, 0.0f, identity_quat);
    
    // Simulate camera animation
    float t = 0.0f;
    while (t < 10.0f) {
        // Update camera
        ascii_camera_update(&camera, 0.016f); // 60 FPS
        
        // Create a grayscale frame (simulated camera input)
        uint8_t frame[256*192];
        generate_camera_frame(frame, 256, 192, t);
        
        // Render with animated path
        ascii_camera_render_with_path(&camera, frame, 256, 192);
        
        t += 0.016f;
        usleep(16666); // 60 FPS
    }
    
    ascii_camera_destroy(&camera);
    return 0;
}
```

---

### 3. **Build Configuration (Makefile)**

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude -lm
SRC = src/camera_path.c src/ascii_renderer.c src/ascii_camera.c src/demo.c
OBJ = $(SRC:.c=.o)
TARGET = ascii_preview

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
```

---

### 4. **Updated README.md**

```markdown
# ASCII Camera Preview - Unified

Combine camera path animation with real-time ASCII art rendering.

## Features

- **Camera Path Animation**: LERP for position, SLERP for quaternion orientation
- **ASCII Rendering**: Convert grayscale frames to ASCII art
- **Unified API**: Animate a camera along a path while rendering frames

## Build

\`\`\`bash
make
\`\`\`

## Run

\`\`\`bash
make run
\`\`\`

## API Usage

\`\`\`c
ascii_camera_t camera;
ascii_camera_create(&camera, 80, 24);

// Add keyframes
camera_path_add_keyframe(&camera.path, time, x, y, z, rotation);

// Render frame with animated camera
ascii_camera_render_with_path(&camera, grayscale_frame, width, height);

ascii_camera_destroy(&camera);
\`\`\`

## Architecture

| Component | Source | Purpose |
|-----------|--------|---------|
| Camera Path | v1 | Keyframe interpolation |
| ASCII Renderer | v2 | Frame-to-ASCII conversion |
| Integration | New | Unified high-level API |
| Demo | New | End-to-end example |
```

---

## Merge Steps (Git-based)

1. **Create new unified repo** or use existing one as base
2. **Copy structure**:
   ```bash
   mkdir -p include src tests
   cp ascii-camera-preview/camera_path.h include/
   cp ascii-camera-preview-two/ascii_camera_preview.h include/ascii_renderer.h
   cp ascii-camera-preview/ascii_camera_preview.c src/camera_path.c
   cp ascii-camera-preview-two/ascii_camera_preview.c src/ascii_renderer.c
   ```

3. **Create unified layer**:
   - Write `include/ascii_camera.h` (new unified interface)
   - Write `src/ascii_camera.c` (integration logic)
   - Write `src/demo.c` (complete example)

4. **Build & test**:
   ```bash
   make
   ./ascii_preview
   ```

5. **Clean up**:
   - Rename conflicting identifiers if needed
   - Remove duplicate/redundant code
   - Update comments and documentation

---

## Key Benefits of Unified Project

✅ **Single API** - Use one library instead of two  
✅ **Cleaner workflow** - Camera path → rendered output (no manual steps)  
✅ **Reusable** - Library-ified for different projects  
✅ **Documented** - Unified examples and tests  
✅ **Maintainable** - Centralized camera animation logic  

---

## Potential Extensions

- Real webcam input integration
- Color ASCII support (using ANSI codes)
- Performance optimizations (threading, GPU)
- Different interpolation methods
- Configurable character sets for ASCII art

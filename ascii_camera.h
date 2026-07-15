#ifndef ASCII_CAMERA_H
#define ASCII_CAMERA_H

#include <stddef.h>
#include <stdint.h>

/* ============================================================================
   ASCII Camera Preview - Unified Header
   
   Combines camera path animation (v1) with ASCII rendering (v2) into a single
   cohesive system for animated ASCII camera visualization.
   ============================================================================ */

/* --- Vector & Quaternion Types (from v1) --- */

typedef struct {
    float x, y, z;
} vec3_t;

typedef struct {
    float x, y, z, w;
} quat_t;

/* --- Camera Path Types (from v1) --- */

typedef struct {
    float time;
    vec3_t position;
    quat_t rotation;
} keyframe_t;

#define MAX_KEYFRAMES 256

typedef struct {
    keyframe_t keyframes[MAX_KEYFRAMES];
    size_t num_keyframes;
} camera_path_t;

/* --- ASCII Renderer Types (from v2) --- */

typedef struct {
    size_t width_chars;
    size_t height_chars;
    char *buffer;
} ascii_renderer_t;

/* --- Unified Camera Type (NEW) --- */

typedef struct {
    camera_path_t path;
    ascii_renderer_t renderer;
    float current_time;
    size_t frame_index;
} ascii_camera_t;

/* ============================================================================
   MATH API
   ============================================================================ */

/**
 * Create an identity quaternion (no rotation)
 */
quat_t quat_identity(void);

/* ============================================================================
   CAMERA PATH API (from v1)
   ============================================================================ */

/**
 * Initialize camera path
 */
void camera_path_init(camera_path_t *path);

/**
 * Add a keyframe to the camera path
 * @param path Camera path
 * @param time Time of keyframe
 * @param x, y, z Position
 * @param rotation Quaternion orientation
 */
void camera_path_add_keyframe(camera_path_t *path, float time,
                               float x, float y, float z, quat_t rotation);

/**
 * Interpolate position along path at given time (LERP)
 */
vec3_t camera_path_interpolate_position(camera_path_t *path, float time);

/**
 * Interpolate orientation along path at given time (SLERP)
 */
quat_t camera_path_interpolate_orientation(camera_path_t *path, float time);

/* ============================================================================
   ASCII RENDERER API (from v2)
   ============================================================================ */

/**
 * Initialize ASCII renderer
 * @param width_chars Width in characters (e.g., 80)
 * @param height_chars Height in characters (e.g., 24)
 */
int ascii_renderer_init(ascii_renderer_t *renderer,
                        size_t width_chars, size_t height_chars);

/**
 * Render a grayscale frame as ASCII art
 * @param frame Grayscale pixel data (uint8_t, 0-255)
 * @param frame_width Pixel width
 * @param frame_height Pixel height
 * @param stride_bytes Bytes per row
 */
void ascii_renderer_render(ascii_renderer_t *renderer, const uint8_t *frame,
                           size_t frame_width, size_t frame_height,
                           size_t stride_bytes);

/**
 * Clear terminal
 */
void ascii_renderer_clear(void);

/**
 * Get rendered buffer
 */
const char *ascii_renderer_get_buffer(ascii_renderer_t *renderer);

/**
 * Shutdown renderer
 */
void ascii_renderer_shutdown(ascii_renderer_t *renderer);

/* ============================================================================
   UNIFIED CAMERA API (NEW)
   ============================================================================ */

/**
 * Create a unified ASCII camera system
 * @param camera Camera instance
 * @param width_chars ASCII width (e.g., 80)
 * @param height_chars ASCII height (e.g., 24)
 * @return 0 on success, -1 on error
 */
int ascii_camera_create(ascii_camera_t *camera,
                        size_t width_chars, size_t height_chars);

/**
 * Add a keyframe to camera's path
 * Convenience wrapper around camera_path_add_keyframe()
 */
void ascii_camera_add_keyframe(ascii_camera_t *camera, float time,
                                float x, float y, float z, quat_t rotation);

/**
 * Update camera animation state
 * @param dt Delta time in seconds
 */
void ascii_camera_update(ascii_camera_t *camera, float dt);

/**
 * Render a grayscale frame with the animated camera
 * Applies camera position/orientation and renders frame as ASCII
 * @param frame Grayscale pixel data
 * @param frame_width Pixel width
 * @param frame_height Pixel height
 */
void ascii_camera_render(ascii_camera_t *camera, const uint8_t *frame,
                         size_t frame_width, size_t frame_height);

/**
 * Get current camera position
 */
vec3_t ascii_camera_get_position(ascii_camera_t *camera);

/**
 * Get current camera orientation
 */
quat_t ascii_camera_get_orientation(ascii_camera_t *camera);

/**
 * Get rendered ASCII buffer
 */
const char *ascii_camera_get_buffer(ascii_camera_t *camera);

/**
 * Display buffer to stdout
 */
void ascii_camera_display(ascii_camera_t *camera);

/**
 * Destroy camera and free resources
 */
void ascii_camera_destroy(ascii_camera_t *camera);

#endif // ASCII_CAMERA_H

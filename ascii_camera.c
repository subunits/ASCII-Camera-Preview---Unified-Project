#include "ascii_camera.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

/* ============================================================================
   MATH UTILITIES
   ============================================================================ */

static float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

static vec3_t vec3_lerp(vec3_t a, vec3_t b, float t) {
    return (vec3_t){
        .x = lerp(a.x, b.x, t),
        .y = lerp(a.y, b.y, t),
        .z = lerp(a.z, b.z, t)
    };
}

static float quat_dot(quat_t a, quat_t b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

static quat_t quat_slerp(quat_t a, quat_t b, float t) {
    float dot = quat_dot(a, b);
    if (dot < 0.0f) {
        b.x = -b.x; b.y = -b.y; b.z = -b.z; b.w = -b.w;
        dot = -dot;
    }
    
    float theta_0 = acosf(fminf(dot, 1.0f));
    float theta = theta_0 * t;
    
    quat_t b_ortho = (quat_t){
        .x = b.x - a.x * dot,
        .y = b.y - a.y * dot,
        .z = b.z - a.z * dot,
        .w = b.w - a.w * dot
    };
    
    float b_ortho_len = sqrtf(b_ortho.x * b_ortho.x + b_ortho.y * b_ortho.y +
                              b_ortho.z * b_ortho.z + b_ortho.w * b_ortho.w);
    if (b_ortho_len < 0.0001f) {
        return a;
    }
    
    b_ortho.x /= b_ortho_len;
    b_ortho.y /= b_ortho_len;
    b_ortho.z /= b_ortho_len;
    b_ortho.w /= b_ortho_len;
    
    return (quat_t){
        .x = a.x * cosf(theta) + b_ortho.x * sinf(theta),
        .y = a.y * cosf(theta) + b_ortho.y * sinf(theta),
        .z = a.z * cosf(theta) + b_ortho.z * sinf(theta),
        .w = a.w * cosf(theta) + b_ortho.w * sinf(theta)
    };
}

quat_t quat_identity(void) {
    return (quat_t){.x = 0, .y = 0, .z = 0, .w = 1};
}

/* ============================================================================
   CAMERA PATH IMPLEMENTATION (from v1)
   ============================================================================ */

void camera_path_init(camera_path_t *path) {
    path->num_keyframes = 0;
}

void camera_path_add_keyframe(camera_path_t *path, float time,
                               float x, float y, float z, quat_t rotation) {
    if (path->num_keyframes >= MAX_KEYFRAMES) {
        fprintf(stderr, "Warning: Max keyframes reached\n");
        return;
    }
    
    path->keyframes[path->num_keyframes] = (keyframe_t){
        .time = time,
        .position = {x, y, z},
        .rotation = rotation
    };
    path->num_keyframes++;
}

static size_t find_keyframe_index(camera_path_t *path, float time) {
    for (size_t i = 0; i + 1 < path->num_keyframes; i++) {
        if (time >= path->keyframes[i].time && 
            time <= path->keyframes[i + 1].time) {
            return i;
        }
    }
    return path->num_keyframes > 0 ? path->num_keyframes - 1 : 0;
}

vec3_t camera_path_interpolate_position(camera_path_t *path, float time) {
    if (path->num_keyframes == 0) {
        return (vec3_t){0, 0, 0};
    }
    if (path->num_keyframes == 1) {
        return path->keyframes[0].position;
    }
    
    size_t idx = find_keyframe_index(path, time);
    if (idx + 1 >= path->num_keyframes) {
        return path->keyframes[path->num_keyframes - 1].position;
    }
    
    keyframe_t *k0 = &path->keyframes[idx];
    keyframe_t *k1 = &path->keyframes[idx + 1];
    
    float range = k1->time - k0->time;
    if (range < 0.0001f) return k0->position;
    
    float t = (time - k0->time) / range;
    t = fminf(1.0f, fmaxf(0.0f, t));
    
    return vec3_lerp(k0->position, k1->position, t);
}

quat_t camera_path_interpolate_orientation(camera_path_t *path, float time) {
    if (path->num_keyframes == 0) {
        return quat_identity();
    }
    if (path->num_keyframes == 1) {
        return path->keyframes[0].rotation;
    }
    
    size_t idx = find_keyframe_index(path, time);
    if (idx + 1 >= path->num_keyframes) {
        return path->keyframes[path->num_keyframes - 1].rotation;
    }
    
    keyframe_t *k0 = &path->keyframes[idx];
    keyframe_t *k1 = &path->keyframes[idx + 1];
    
    float range = k1->time - k0->time;
    if (range < 0.0001f) return k0->rotation;
    
    float t = (time - k0->time) / range;
    t = fminf(1.0f, fmaxf(0.0f, t));
    
    return quat_slerp(k0->rotation, k1->rotation, t);
}

/* ============================================================================
   ASCII RENDERER IMPLEMENTATION (from v2)
   ============================================================================ */

static const char *ascii_chars = "@%#*+=-:. ";

static char grayscale_to_ascii(uint8_t value) {
    int idx = (value * (strlen(ascii_chars) - 1)) / 255;
    return ascii_chars[idx];
}

int ascii_renderer_init(ascii_renderer_t *renderer,
                        size_t width_chars, size_t height_chars) {
    renderer->width_chars = width_chars;
    renderer->height_chars = height_chars;
    
    size_t buffer_size = width_chars * height_chars + height_chars + 1;
    renderer->buffer = (char *)malloc(buffer_size);
    
    if (!renderer->buffer) {
        return -1;
    }
    
    memset(renderer->buffer, ' ', buffer_size);
    return 0;
}

void ascii_renderer_render(ascii_renderer_t *renderer, const uint8_t *frame,
                           size_t frame_width, size_t frame_height,
                           size_t stride_bytes) {
    if (!renderer->buffer || !frame) {
        return;
    }
    
    for (size_t y = 0; y < renderer->height_chars; y++) {
        for (size_t x = 0; x < renderer->width_chars; x++) {
            size_t px = (x * frame_width) / renderer->width_chars;
            size_t py = (y * frame_height) / renderer->height_chars;
            
            if (px >= frame_width) px = frame_width - 1;
            if (py >= frame_height) py = frame_height - 1;
            
            uint8_t pixel_value = frame[py * stride_bytes + px];
            char ascii_char = grayscale_to_ascii(pixel_value);
            
            size_t buf_idx = y * (renderer->width_chars + 1) + x;
            renderer->buffer[buf_idx] = ascii_char;
        }
        size_t newline_idx = (y + 1) * (renderer->width_chars + 1) - 1;
        renderer->buffer[newline_idx] = '\n';
    }
    
    renderer->buffer[renderer->width_chars * renderer->height_chars + 
                     renderer->height_chars] = '\0';
}

void ascii_renderer_clear(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

const char *ascii_renderer_get_buffer(ascii_renderer_t *renderer) {
    return renderer->buffer ? renderer->buffer : "";
}

void ascii_renderer_shutdown(ascii_renderer_t *renderer) {
    if (renderer->buffer) {
        free(renderer->buffer);
        renderer->buffer = NULL;
    }
}

/* ============================================================================
   UNIFIED CAMERA IMPLEMENTATION (NEW)
   ============================================================================ */

int ascii_camera_create(ascii_camera_t *camera,
                        size_t width_chars, size_t height_chars) {
    if (!camera) return -1;
    
    camera->current_time = 0.0f;
    camera->frame_index = 0;
    
    camera_path_init(&camera->path);
    
    if (ascii_renderer_init(&camera->renderer, width_chars, height_chars) != 0) {
        return -1;
    }
    
    return 0;
}

void ascii_camera_add_keyframe(ascii_camera_t *camera, float time,
                                float x, float y, float z, quat_t rotation) {
    camera_path_add_keyframe(&camera->path, time, x, y, z, rotation);
}

void ascii_camera_update(ascii_camera_t *camera, float dt) {
    camera->current_time += dt;
    camera->frame_index++;
}

void ascii_camera_render(ascii_camera_t *camera, const uint8_t *frame,
                         size_t frame_width, size_t frame_height) {
    if (!camera || !frame) return;
    
    // Render frame as ASCII art
    ascii_renderer_render(&camera->renderer, frame, frame_width, frame_height, 
                         frame_width);
    
    // Get current camera position and orientation from path
    vec3_t pos = camera_path_interpolate_position(&camera->path, camera->current_time);
    quat_t orient = camera_path_interpolate_orientation(&camera->path, camera->current_time);
    
    // You can use pos and orient here for additional visualization
    // or for any other camera-based effects
    (void)pos;      // Suppress unused warning
    (void)orient;
}

vec3_t ascii_camera_get_position(ascii_camera_t *camera) {
    if (!camera) return (vec3_t){0, 0, 0};
    return camera_path_interpolate_position(&camera->path, camera->current_time);
}

quat_t ascii_camera_get_orientation(ascii_camera_t *camera) {
    if (!camera) return quat_identity();
    return camera_path_interpolate_orientation(&camera->path, camera->current_time);
}

const char *ascii_camera_get_buffer(ascii_camera_t *camera) {
    if (!camera) return "";
    return ascii_renderer_get_buffer(&camera->renderer);
}

void ascii_camera_display(ascii_camera_t *camera) {
    if (camera) {
        printf("%s", ascii_camera_get_buffer(camera));
        fflush(stdout);
    }
}

void ascii_camera_destroy(ascii_camera_t *camera) {
    if (camera) {
        ascii_renderer_shutdown(&camera->renderer);
    }
}

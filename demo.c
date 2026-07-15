#define _POSIX_C_SOURCE 199309L
#include "ascii_camera.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

/* ============================================================================
   PORTABLE DELAY FUNCTION
   ============================================================================ */

static void delay_ms(double ms) {
    struct timespec ts;
    ts.tv_sec = (time_t)(ms / 1000.0);
    ts.tv_nsec = (long)((ms - (ts.tv_sec * 1000.0)) * 1000000.0);
    nanosleep(&ts, NULL);
}

/* ============================================================================
   DEMO: ASCII Camera Preview - Unified Project
   
   This example demonstrates:
   1. Creating a camera system with animated path
   2. Rendering grayscale frames as ASCII art
   3. Synchronizing camera animation with frame rendering
   ============================================================================ */

/**
 * Generate a simple grayscale test frame
 * Creates a moving gradient pattern for visualization
 */
void generate_test_frame(uint8_t *frame, size_t width, size_t height, float time) {
    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            // Create moving wave pattern
            float wave_x = sinf((x / 32.0f) + time) * 50.0f + 127.5f;
            float wave_y = cosf((y / 24.0f) + time * 0.7f) * 50.0f + 127.5f;
            float blend = (wave_x + wave_y) / 2.0f;
            
            frame[y * width + x] = (uint8_t)fmaxf(0, fminf(255, blend));
        }
    }
}

/**
 * Generate a checkerboard pattern frame
 */
void generate_checkerboard_frame(uint8_t *frame, size_t width, size_t height) {
    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            int checker = ((x / 16) + (y / 16)) & 1;
            frame[y * width + x] = checker ? 255 : 0;
        }
    }
}

/**
 * Main demo function
 */
int main(void) {
    printf("=== ASCII Camera Preview - Unified Demo ===\n\n");
    
    /* Create unified camera system */
    ascii_camera_t camera;
    if (ascii_camera_create(&camera, 80, 24) != 0) {
        fprintf(stderr, "Failed to create camera\n");
        return 1;
    }
    
    printf("✓ Created 80x24 ASCII camera\n");
    
    /* Define camera animation path */
    quat_t identity = {.x = 0, .y = 0, .z = 0, .w = 1};  // Identity quaternion
    
    // Keyframe 0: Start at origin
    ascii_camera_add_keyframe(&camera, 0.0f,   0.0f,  0.0f,  0.0f, identity);
    
    // Keyframe 1: Move right
    ascii_camera_add_keyframe(&camera, 3.0f, 100.0f, 20.0f, 10.0f, identity);
    
    // Keyframe 2: Move up
    ascii_camera_add_keyframe(&camera, 6.0f,  50.0f, 80.0f, 30.0f, identity);
    
    // Keyframe 3: Return to start
    ascii_camera_add_keyframe(&camera, 9.0f,   0.0f,  0.0f,  0.0f, identity);
    
    printf("✓ Added 4 keyframes (9 second animation)\n\n");
    
    /* Allocate frame buffer (simulated camera input) */
    size_t frame_width = 256;
    size_t frame_height = 192;
    uint8_t *frame = (uint8_t *)malloc(frame_width * frame_height);
    if (!frame) {
        fprintf(stderr, "Failed to allocate frame buffer\n");
        ascii_camera_destroy(&camera);
        return 1;
    }
    
    printf("✓ Allocated %zu x %zu grayscale frame buffer\n\n", 
           frame_width, frame_height);
    
    /* Animation loop */
    printf("Starting 9 second animation...\n");
    printf("(Press Ctrl+C to stop)\n\n");
    
    float time = 0.0f;
    float duration = 9.0f;
    float delta_time = 1.0f / 30.0f;  // 30 FPS
    
    // Clear screen once
    ascii_renderer_clear();
    
    while (time < duration) {
        /* Generate test frame (in real app, this would be camera input) */
        generate_test_frame(frame, frame_width, frame_height, time);
        
        /* Render frame with animated camera */
        ascii_camera_render(&camera, frame, frame_width, frame_height);
        
        /* Display result */
        printf("\033[H");  // Move cursor to top
        ascii_camera_display(&camera);
        
        /* Get and display camera state info */
        vec3_t pos = ascii_camera_get_position(&camera);
        printf("Time: %.2fs | Position: (%.1f, %.1f, %.1f) | Frame: %zu\n",
               time, pos.x, pos.y, pos.z, camera.frame_index);
        
        /* Update animation */
        ascii_camera_update(&camera, delta_time);
        time += delta_time;
        
        /* Frame delay for animation */
        delay_ms(delta_time * 1000.0);
    }
    
    printf("\n✓ Animation complete\n");
    
    /* Cleanup */
    free(frame);
    ascii_camera_destroy(&camera);
    
    printf("✓ Resources cleaned up\n");
    return 0;
}

/* ============================================================================
   BUILD INSTRUCTIONS
   
   Compile with:
   $ gcc -o ascii_preview ascii_camera.c demo.c -lm
   
   Run:
   $ ./ascii_preview
   
   ============================================================================ */

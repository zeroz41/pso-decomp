#pragma once
#import <Foundation/Foundation.h>
#import <QuartzCore/CAMetalLayer.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PSO_PAD_LEFT  = 0x0001,
    PSO_PAD_RIGHT = 0x0002,
    PSO_PAD_DOWN  = 0x0004,
    PSO_PAD_UP    = 0x0008,
    PSO_PAD_Z     = 0x0010,
    PSO_PAD_R     = 0x0020,
    PSO_PAD_L     = 0x0040,
    PSO_PAD_A     = 0x0100,
    PSO_PAD_B     = 0x0200,
    PSO_PAD_X     = 0x0400,
    PSO_PAD_Y     = 0x0800,
    PSO_PAD_START = 0x1000,
};

const char *pso_ios_find_iso(void);
const char *pso_ios_documents_dir(void);
bool pso_ios_start(const char *isoPath, CAMetalLayer *layer, int pixelWidth, int pixelHeight);
void pso_ios_resize(int pixelWidth, int pixelHeight);
void pso_ios_set_pad(uint16_t buttons, uint8_t stickX, uint8_t stickY,
                     uint8_t cstickX, uint8_t cstickY, uint8_t trigL, uint8_t trigR);
void pso_ios_set_aspect_mode(int mode);
void pso_ios_get_stats(uint32_t *outFrames, float *outFps);

typedef void (*PSOResetCallback)(uint32_t kind, uint32_t code);
void pso_ios_set_reset_callback(PSOResetCallback callback);
void pso_ios_confirm_exit(void);
void pso_ios_set_paused(bool paused);

#ifdef __cplusplus
}
#endif

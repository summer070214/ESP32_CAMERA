#ifndef CAMERA_WRITE_HPP
#define CAMERA_WRITE_HPP
#include "esp_camera.h"
#include "define.hpp"
static camera_config_t camera_config = {
        .pin_pwdn       = OV_PWDN_PIN,
        .pin_reset      =-1,
        .pin_xclk       = OV_XVCLK_PIN,
        .pin_sccb_sda   = OV_SIOD_PIN,
        .pin_sccb_scl   = OV_SIOC_PIN,
        .pin_d7         = OV_D9_PIN,
        .pin_d6         = OV_D8_PIN,
        .pin_d5         = OV_D7_PIN,
        .pin_d4         = OV_D6_PIN,
        .pin_d3         = OV_D5_PIN,
        .pin_d2         = OV_D4_PIN,
        .pin_d1         = OV_D3_PIN,
        .pin_d0         = OV_D2_PIN,
        .pin_vsync      = OV_VSYNC_PIN,
        .pin_href       = OV_HREF_PIN,
        .pin_pclk       = OV_PCLK_PIN,

        .xclk_freq_hz   = 20000000,
        .ledc_timer     = LEDC_TIMER_0,
        .ledc_channel   = LEDC_CHANNEL_0,
        .pixel_format   = PIXFORMAT_JPEG,
        .frame_size     = FRAMESIZE_HD,
        .jpeg_quality   = 10,
        .fb_count       = 2,
        .fb_location    = CAMERA_FB_IN_PSRAM,
        .grab_mode      = CAMERA_GRAB_LATEST
    };
    esp_err_t camera_init(camera_config_t &camera_config);
    void camera_photo_get(void);
    void camera_video_get(int key);



    

#endif
#include "camera_write.hpp"
#include "esp_camera.h"
#include "define.hpp"
#include "mySD.hpp"
extern camera_config_t camera_config;
/// @brief  配置相机的管脚和模式
esp_err_t camera_init(camera_config_t &camera_config){
    //esp_camera_init(&camera_config);
    esp_err_t err = esp_camera_init(&camera_config);
    
    if (err != ESP_OK) {
        return err;
    }
    return ESP_OK;
}

void camera_photo_get(void){
    //camera_init(camera_config);
    camera_fb_t* photo=esp_camera_fb_get();
    sd_photo_write(photo);
    
}
void camera_video_get(int key){
    while(1){
        camera_fb_t* fb=esp_camera_fb_get();
        esp_camera_fb_return(fb);
        if(key==0){
            break;
        }
    }
}

#ifndef SD_HPP
#define SD_HPP
#include "Arduino.h" 
#include "FS.h"  //处理sd卡软件抽象层
#include "SD_MMC.h" //sd卡的读写库
#include "esp_camera.h"
void sd_init(void);
void writeFile(fs::FS &fs, const char * path, const char * message);
void writejpg(fs::FS &fs, const char * path, const uint8_t *buf, size_t size);


void sd_photo_write(camera_fb_t* fb);


#endif
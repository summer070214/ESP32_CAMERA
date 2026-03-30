#include "mySD.hpp"
#include "FS.h"     //处理sd卡软件抽象层
#include "SD_MMC.h" //sd卡的读写库
#include "define.hpp"
#include <time.h>
#include "esp_camera.h"
extern fs::SDMMCFS SD_MMC;
void sd_init(void)
{
    // #define SD_CMD_PIN 38
    // #define SD_CLK_PIN 39
    // #define SD_DAT0_PIN 40
    // #define SD_DAT1_PIN 41
    // #define SD_DAT2_PIN 42
    // #define SD_DAT3_PIN 46
    SD_MMC.setPins(SD_CLK_PIN, SD_CMD_PIN, SD_DAT0_PIN, SD_DAT1_PIN, SD_DAT2_PIN, SD_DAT3_PIN);
    if (!SD_MMC.begin("/sdcard", true, true, SDMMC_FREQ_DEFAULT, 5))
    {
        Serial.println("Card Mount Failed");
        return;
    }
     uint8_t cardType = SD_MMC.cardType();
  if(cardType == CARD_NONE){
      Serial.println("No SD_MMC card attached");
      return;
  }
  Serial.print("SD_MMC Card Type: ");
  if(cardType == CARD_MMC){
      Serial.println("MMC");
  } else if(cardType == CARD_SD){
      Serial.println("SDSC");
  } else if(cardType == CARD_SDHC){
      Serial.println("SDHC");
  } else {
      Serial.println("UNKNOWN");
  }
// 打印SD卡大小
  uint64_t cardSize = SD_MMC.cardSize() / (1024 * 1024);
  Serial.printf("SD_MMC Card Size: %lluMB\n", cardSize);  
  Serial.printf("Total space: %lluMB\r\n", SD_MMC.totalBytes() / (1024 * 1024));
  Serial.printf("Used space: %lluMB\r\n", SD_MMC.usedBytes() / (1024 * 1024));

}


void writeFile(fs::FS &fs, const char * path, const char * message){
    //打印正在写的文件
    Serial.printf("Writing file: %s\n", path);
    File file = fs.open(path, FILE_WRITE);
    // 打开文件用于写入
    if(!file){
        Serial.println("Failed to open file for writing");
        return;
    }
    if(file.print(message)){
        Serial.println("File written");
    } else {
        Serial.println("Write failed");
    }
}
 

void writejpg(fs::FS &fs, const char * path, const uint8_t *buf, size_t size){
    // 打开文件用于写入
    File file = fs.open(path, FILE_WRITE);
    if(!file){
      // 如果文件打开失败，打印错误信息
      Serial.println("Failed to open file for writing");
      return;
    }
    // 写入数据到文件
    file.write(buf, size);
    // 打印文件保存成功信息
    Serial.printf("Saved file to path: %s\r\n", path);
}


void sd_photo_write(camera_fb_t* fb){
 if (!fb) return; // 容错处理

    // 1. 获取系统时间
    time_t now;
    struct tm timeinfo;
    time(&now);
    localtime_r(&now, &timeinfo);

    // 2. 构建文件名
       char path[64];
    snprintf(path, sizeof(path), "/%04d%02d%02d_%02d%02d%02d_%03ld.jpg",
             timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday,
             timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec,
             fb->timestamp.tv_usec / 1000); // 使用相机自带的微秒计算毫秒
    // 将照片写入SD卡
     writejpg(SD_MMC, path, fb->buf, fb->len);
}



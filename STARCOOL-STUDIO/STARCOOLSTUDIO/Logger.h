#ifndef DAWN_LOGGER_H
#define DAWN_LOGGER_H

#include <iostream>
#include <cstdio>

enum daLogType {
    daDEBUG = 3,
    daERROR = 6,
    daINFO = 4,
    daWARN = 5
};

#define TAG "Mod_Menu"

#define LOGD(...)
#define LOGE(...)
#define LOGI(...)
#define LOGW(...)

#endif //DAWN_LOGGER_H
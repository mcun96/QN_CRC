
#include "qncrc.h"
#include <string.h>

typedef struct {
    qncrc_config_T config;
    uint32_t       value;
} qncrc_ctrl_T;

#define QNCRC_MASK(w)    (((uint32_t)1 << (w)) - 1)


static uint32_t qncrc_reflect(uint32_t value, uint8_t width)
{
    uint32_t retval = 0;
    while (width > 0) {
        width--;
        if (value & 1)
            retval |= (uint32_t)1 << width;
        value >>= 1;
    }
    return retval;
}


qncrc_T* qncrc_init(qncrc_T* qncrc, const qncrc_config_T* config)
{
    qncrc_ctrl_T* ctrl = (qncrc_ctrl_T*)qncrc;
    if (sizeof(qncrc_T) < sizeof(qncrc_ctrl_T))
        return NULL;
    switch (config->width) {
        case  8:
        case 16:
        case 32:
            break;
        default:
            return NULL;
    }
    memcpy(&(ctrl->config), config, sizeof(qncrc_config_T));
    ctrl->value = config->init & QNCRC_MASK(config->width);
    return qncrc;
}


const qncrc_config_T* qncrc_config(const qncrc_T* qncrc)
{
    const qncrc_ctrl_T* ctrl = (const qncrc_ctrl_T*)qncrc;
    return &(ctrl->config);
}


void qncrc_calc(qncrc_T* qncrc, const void* buffer, size_t size)
{
    qncrc_ctrl_T* ctrl = (qncrc_ctrl_T*)qncrc;
    while (size > 0) {
        uint8_t b;
        uint8_t in8 = *((uint8_t*)buffer);
        size--;
        buffer = (uint8_t*)buffer + 1;
        if (ctrl->config.refin)
            in8 = (uint8_t)qncrc_reflect(in8, 8);
        ctrl->value ^= (uint32_t)in8 << (ctrl->config.width - 8);
        for (b = 0; b < 8; b++) {
            if ((ctrl->value >> (ctrl->config.width - 1)) & 1)
                ctrl->value = (ctrl->value << 1) ^ ctrl->config.poly;
            else
                ctrl->value <<= 1;
            ctrl->value &= QNCRC_MASK(ctrl->config.width);
        }
    }
}


uint32_t qncrc_get(const qncrc_T* qncrc)
{
    qncrc_ctrl_T* ctrl = (qncrc_ctrl_T*)qncrc;
    uint32_t value = ctrl->value;
    if (ctrl->config.refout)
        value = qncrc_reflect(value, ctrl->config.width);
    return (value ^ ctrl->config.xorout) & QNCRC_MASK(ctrl->config.width);
}



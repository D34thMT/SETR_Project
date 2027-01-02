#ifndef BUTTON_H
#define BUTTON_H

#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <errno.h>

int button_init(void);
void button_enable(void);

#endif
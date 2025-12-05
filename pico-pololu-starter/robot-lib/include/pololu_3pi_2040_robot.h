/**
 * @file pololu_3pi_2040_robot.h
 * @brief Main header file for Pololu 3pi+ 2040 Robot library
 * 
 * This header includes all the necessary components to control
 * the Pololu 3pi+ 2040 Robot including display, motors, sensors, and IMU.
 */

#ifndef POLOLU_3PI_2040_ROBOT_API_H
#define POLOLU_3PI_2040_ROBOT_API_H

// Include Pico SDK headers
#include <pico/stdlib.h>
#include <hardware/adc.h>
#include <hardware/pio.h>
#include <hardware/pwm.h>
#include <hardware/spi.h>
#include <hardware/i2c.h>

// Include robot library components
#include <display.h>
#include <motors.h>
#include <ir_sensors.h>
#include <imu.h>

// Include PIO programs
#include "quadrature_encoder.pio.h"

// Fonts
extern const uint8_t font_8x8[];
extern const uint8_t font_8x16[];

#endif // POLOLU_3PI_2040_ROBOT_API_H

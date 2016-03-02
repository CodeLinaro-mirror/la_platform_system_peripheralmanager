/*
 * Copyright (C) 2016 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef SYSTEM_PERIPHERALMANAGER_GPIO_H_
#define SYSTEM_PERIPHERALMANAGER_GPIO_H_

#include <sys/cdefs.h>
#include <sys/types.h>

__BEGIN_DECLS

// Edge trigger types.
enum {
  NONE_EDGE,
  RISING_EDGE,
  FALLING_EDGE,
  BOTH_EDGE,
};

// GPIO direction types.
enum {
  DIRECTION_IN,
  DIRECTION_OUT_INITIALLY_HIGH,
  DIRECTION_OUT_INITIALLY_LOW,
};

// Possible active types.
enum {
  ACTIVE_LOW,
  ACTIVE_HIGH,
};

typedef struct BGpio BGpio;

// Sets the GPIO direction to output.
//
// The physical initial value may be different from the logical value based
// on the active low status
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    direction: One of DIRECTION_IN, DIRECTION_OUT_INITIALLY_HIGH,
//        DIRECTION_OUT_INITIALLY_LOW.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_setDirection(const BGpio* gpio, int direction);

// Sets the interrupt edge trigger type.
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    type: One of NONE_EDGE, RISING_EDGE, FALLING_EDGE or BOTH_EDGE.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_setEdgeTriggerType(const BGpio* gpio, int type);

// Sets the GPIO’s active low/high status.
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    type: One of ACTIVE_HIGH, ACTIVE_LOW.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_setActiveType(const BGpio* gpio, int type);

// Sets the GPIO value (for output GPIO only).
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    value: Value to set.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_setValue(const BGpio* gpio, int value);

// Gets the GPIO value (for input GPIO only).
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    value: Output pointer to the value of the GPIO.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_getValue(const BGpio* gpio, int* value);

// Returns a file descriptor that can be used to poll on new data.
//
// Can be passed to select/epoll to wait for data to become available.
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
//    fd: Output pointer to the file descriptor number.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BGpio_getPollingFd(const BGpio* gpio, int* fd);

// Destroys a BGpio struct.
//
// Arguments:
//    gpio: Pointer to the BGpio struct.
void BGpio_delete(BGpio* gpio);

__END_DECLS

#endif  // SYSTEM_PERIPHERALMANAGER_GPIO_H_

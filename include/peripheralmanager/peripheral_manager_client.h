/*
 * Copyright (C) 2015 The Android Open Source Project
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

#ifndef SYSTEM_PERIPHERALMANAGER_PERIPHERAL_MANAGER_CLIENT_H_
#define SYSTEM_PERIPHERALMANAGER_PERIPHERAL_MANAGER_CLIENT_H_

#include <sys/cdefs.h>

#include "peripheralmanager/errors.h"
#include "peripheralmanager/gpio.h"
#include "peripheralmanager/spi_device.h"

__BEGIN_DECLS

typedef struct BPeripheralManagerClient BPeripheralManagerClient;

// Returns the list of GPIOs.
//
// This does not take ownership into account.
// The list must be freed by the caller.
//
// Arguments:
//    client: Pointer to the BPeripheralManagerClient struct.
//    num_gpio: Output pointer to the number of element in the list.
//
// Returns:
//    The list of gpios.
char** BPeripheralManagerClient_listGpio(const BPeripheralManagerClient* client,
                                         int* num_gpio);

// Returns the list of available GPIOs.
//
// The list must be freed by the caller.
//
// Arguments:
//    client: Pointer to the BPeripheralManagerClient struct.
//    num_buses: Output pointer to the number of element in the list.
//
// Returns:
//    The list of buses.
char** BPeripheralManagerClient_listAvailableGpio(
    const BPeripheralManagerClient* client, int* num_gpio);

// Opens a GPIO and takes ownership of it.
//
// Arguments:
//    client: Pointer to the BPeripheralManagerClient struct.
//    name: Name of the GPIO.
//    gpio: Output pointer to the BGpio struct. Empty on error.
//
// Returns:
//    Error code (one of peripheral_error_t).
int BPeripheralManagerClient_openGpio(const BPeripheralManagerClient* client,
                                      const char* name,
                                      BGpio** gpio);

int BPeripheralManagerClient_openSpiDevice(
    const BPeripheralManagerClient* client, const char* name, BSpiDevice** dev);

// Creates a new client.
//
// Returns:
//    A pointer to the created client. nullptr on errors.
BPeripheralManagerClient* BPeripheralManagerClient_new();

// Destroys the peripheral manager client.
//
// Arguments:
//    client: Pointer to the BPeripheralManagerClient struct.
void BPeripheralManagerClient_delete(BPeripheralManagerClient* client);

__END_DECLS

#endif  //  SYSTEM_PERIPHERALMANAGER_PERIPHERAL_MANAGER_CLIENT_H_

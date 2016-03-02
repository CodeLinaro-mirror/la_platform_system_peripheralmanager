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

#include <utils/StrongPointer.h>
#include <memory>

#include "gpio_impl.h"
#include "peripheral_manager_client_impl.h"
#include "peripheralmanager/peripheral_manager_client.h"

struct BPeripheralManagerClient {
  PeripheralManagerClientImpl* impl;
};

struct BGpio {
  GpioImpl* impl;
};

BPeripheralManagerClient* BPeripheralManagerClient_new() {
  std::unique_ptr<PeripheralManagerClientImpl> impl(
      new PeripheralManagerClientImpl);
  if (impl->Init()) {
    return new BPeripheralManagerClient{impl.release()};
  }

  return NULL;
}

void BPeripheralManagerClient_delete(BPeripheralManagerClient* client) {
  delete client->impl;
  delete client;
}

int BPeripheralManagerClient_openGpio(const BPeripheralManagerClient* client,
                                      const char* name,
                                      BGpio** gpio) {
  std::unique_ptr<GpioImpl> tmp;
  int ret = client->impl->OpenGpio(name, &tmp);
  if (tmp) {
    *gpio = new BGpio{tmp.release()};
  }
  return ret;
}

int BGpio_setDirection(const BGpio* gpio, int direction) {
  android::GpioDirection dir;
  if (!DirectionFromInt(direction, &dir))
    return PERIPHERAL_IO_UNKNOWN_ERROR;

  return gpio->impl->SetDirection(dir);
}

int BGpio_setEdgeTriggerType(const BGpio* gpio, int type) {
  android::GpioEdgeType t;
  if (!EdgeTypeFromInt(type, &t))
    return PERIPHERAL_IO_UNKNOWN_ERROR;

  return gpio->impl->SetEdgeTriggerType(t);
}

int BGpio_setActiveType(const BGpio* gpio, int type) {
  android::GpioActiveType t;
  if (!ActiveTypeFromInt(type, &t))
    return PERIPHERAL_IO_UNKNOWN_ERROR;

  return gpio->impl->SetActiveType(t);
}

int BGpio_setValue(const BGpio* gpio, int value) {
  return gpio->impl->SetValue(value);
}

int BGpio_getValue(const BGpio* gpio, int* value) {
  return gpio->impl->GetValue(value);
}

int BGpio_getPollingFd(const BGpio* gpio, int* fd) {
  return gpio->impl->GetPollingFd(fd);
}

void BGpio_delete(BGpio* gpio) {
  delete gpio->impl;
  delete gpio;
}

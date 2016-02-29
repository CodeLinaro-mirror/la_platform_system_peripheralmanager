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

#ifndef SYSTEM_PERIPHERALMANAGER_DAEMON_PERIPHERAL_MANAGER_CLIENT_H_
#define SYSTEM_PERIPHERALMANAGER_DAEMON_PERIPHERAL_MANAGER_CLIENT_H_

#include <map>
#include <memory>
#include <string>

#include <base/macros.h>

#include <android/os/BnPeripheralManagerClient.h>

#include "gpio_manager.h"

using android::binder::Status;
using android::os::BnPeripheralManagerClient;

namespace android {

class PeripheralManagerClient : public BnPeripheralManagerClient {
 public:
  PeripheralManagerClient();
  ~PeripheralManagerClient();

  // Binder functions.
  virtual Status OpenGpio(const std::string& name) override;

  virtual Status ReleaseGpio(const std::string& name) override;

  virtual Status SetGpioEdge(const std::string& name, int type) override;

  virtual Status SetGpioActiveType(const std::string& name, int type) override;

  virtual Status SetGpioDirection(const std::string& name,
                                  int direction) override;

  virtual Status SetGpioValue(const std::string& name, bool value) override;

  virtual Status GetGpioValue(const std::string& name, bool* value) override;

  virtual Status GetGpioFileDescriptor(const std::string& name,
                                       ScopedFd* fd) override;

 private:
  std::map<std::string, std::unique_ptr<GpioPin>> gpios_;
  DISALLOW_COPY_AND_ASSIGN(PeripheralManagerClient);
};

}  // namespace android

#endif  // SYSTEM_PERIPHERALMANAGER_DAEMON_PERIPHERAL_MANAGER_CLIENT_H_

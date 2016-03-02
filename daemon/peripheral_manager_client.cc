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

#include "peripheral_manager_client.h"

#include <base/logging.h>
#include <peripheralmanager/errors.h>

namespace android {

PeripheralManagerClient::PeripheralManagerClient() {}
PeripheralManagerClient::~PeripheralManagerClient() {}

Status PeripheralManagerClient::OpenGpio(const std::string& name) {
  auto gpio = GpioManager::GetGpioManager()->OpenGpioPin(name);
  if (!gpio) {
    LOG(WARNING) << "Failed to open GPIO " << name;
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
  }

  gpios_.emplace(name, std::move(gpio));
  return Status::ok();
}

Status PeripheralManagerClient::ReleaseGpio(const std::string& name) {
  gpios_.erase(name);
  return Status::ok();
}

Status PeripheralManagerClient::SetGpioEdge(const std::string& name, int type) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  gpios_.find(name)->second->SetEdgeType(GpioEdgeType(type));
  return Status::ok();
}

Status PeripheralManagerClient::SetGpioActiveType(const std::string& name,
                                                  int type) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  gpios_.find(name)->second->SetActiveType(GpioActiveType(type));
  return Status::ok();
}

Status PeripheralManagerClient::SetGpioDirection(const std::string& name,
                                                 int direction) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  gpios_.find(name)->second->SetDirection(GpioDirection(direction));
  return Status::ok();
}

Status PeripheralManagerClient::SetGpioValue(const std::string& name,
                                             bool value) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  gpios_.find(name)->second->SetValue(value);
  return Status::ok();
}

Status PeripheralManagerClient::GetGpioValue(const std::string& name,
                                             bool* value) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  gpios_.find(name)->second->GetValue(value);
  return Status::ok();
}

Status PeripheralManagerClient::GetGpioPollingFd(const std::string& name,
                                                 ScopedFd* fd) {
  if (!gpios_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (gpios_.find(name)->second->GetPollingFd(fd))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

}  // namespace android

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

#include "gpio_impl.h"

#include <binder/Status.h>

#include "peripheralmanager/errors.h"

using android::binder::Status;
using android::os::IPeripheralManagerClient;

GpioImpl::GpioImpl(const std::string name,
                   android::sp<IPeripheralManagerClient> client)
    : name_(name), client_(client) {}

int GpioImpl::SetDirection(int direction) {
  Status ret = client_->SetGpioDirection(name_, direction);
  return ret.serviceSpecificErrorCode();
}

int GpioImpl::SetEdgeTriggerType(int type) {
  Status ret = client_->SetGpioEdge(name_, type);
  return ret.serviceSpecificErrorCode();
}

int GpioImpl::SetActiveType(int type) {
  Status ret = client_->SetGpioActiveType(name_, type);
  return ret.serviceSpecificErrorCode();
}

int GpioImpl::SetValue(int value) {
  Status ret = client_->SetGpioValue(name_, value != 0);
  return ret.serviceSpecificErrorCode();
}

int GpioImpl::GetValue(int* value) {
  bool val = true;
  Status ret = client_->GetGpioValue(name_, &val);
  if (ret.serviceSpecificErrorCode() == PERIPHERAL_IO_OK) {
    *value = val ? 1 : 0;
  }
  return ret.serviceSpecificErrorCode();
}

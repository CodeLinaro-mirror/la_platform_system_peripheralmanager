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

#include <vector>

#include <peripheralmanager/i2c_device.h>

#include "i2c_device_impl.h"

using android::sp;
using android::os::IPeripheralManagerClient;
using android::binder::Status;

I2cDeviceImpl::I2cDeviceImpl(const std::string& name,
                             uint32_t address,
                             sp<IPeripheralManagerClient> client)
    : name_(name), address_(address), client_(client) {}

I2cDeviceImpl::~I2cDeviceImpl() {
  client_->ReleaseI2cDevice(name_, address_);
}

int I2cDeviceImpl::ReadRegByte(uint8_t reg, uint8_t* val) {
  int32_t tmp_val;
  int ret = client_->I2cReadRegByte(name_, address_, reg, &tmp_val).serviceSpecificErrorCode();
  if (!ret) {
    *val = tmp_val;
  }
  return ret;
}

int I2cDeviceImpl::ReadRegWord(uint8_t reg, uint16_t* val) {
  int32_t tmp_val;
  int ret = client_->I2cReadRegWord(name_, address_, reg, &tmp_val).serviceSpecificErrorCode();
  if (!ret) {
    *val = tmp_val;
  }
  return ret;
}
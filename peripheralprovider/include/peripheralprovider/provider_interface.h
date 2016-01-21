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

#ifndef PERIPHERALMANAGER_PERIPHERALPROVIDER_PROVIDER_INTERFACE_H_
#define PERIPHERALMANAGER_PERIPHERALPROVIDER_PROVIDER_INTERFACE_H_

#include <string>
#include <vector>

namespace peripheralprovider {

enum Status {
  Ok,
  UnsupportedOperation,
  ConflictingConfiguration
};

class ProviderInterface {
 public:
  virtual ~ProviderInterface() {};

  virtual bool Init() = 0;

  virtual Status EnableGPIO(const std::string& pin_name, std::string* path) = 0;
  virtual Status ReleaseGPIO(const std::string& pin_name) = 0;

  virtual std::vector<std::string> ListGPIOPins() = 0;

  virtual Status EnableI2C(const std::string& bus_name, std::string* path) = 0;
  virtual Status ReleaseI2C(const std::string& bus_name) = 0;
  virtual std::vector<std::string> ListI2CBuses() = 0;

  virtual Status EnableSPI(const std::string& bus_name, std::string* path) = 0;
  virtual Status ReleaseSPI(const std::string& bus_name) = 0;
  virtual std::vector<std::string> ListSPIBuses() = 0;
};

}  // namespace peripheralprovider

#endif  // PERIPHERALMANAGER_PERIPHERALPROVIDER_PROVIDER_INTERFACE_H_

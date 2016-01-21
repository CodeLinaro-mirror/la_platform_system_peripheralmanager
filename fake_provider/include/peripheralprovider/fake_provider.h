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

#include "peripheralprovider/provider_interface.h"

class FakeProvider : public peripheralprovider::ProviderInterface {
 public:
  FakeProvider() = default;
  ~FakeProvider() override{};

  bool Init() override;

  peripheralprovider::Status EnableGPIO(const std::string& pin_name,
                                        std::string* path) override;
  peripheralprovider::Status ReleaseGPIO(const std::string& pin_name) override;
  std::vector<std::string> ListGPIOPins() override;

  peripheralprovider::Status EnableI2C(const std::string& bus_name,
                                       std::string* path) override;
  peripheralprovider::Status ReleaseI2C(const std::string& bus_name) override;
  std::vector<std::string> ListI2CBuses() override;

  peripheralprovider::Status EnableSPI(const std::string& bus_name,
                                       std::string* path) override;
  peripheralprovider::Status ReleaseSPI(const std::string& bus_name) override;
  std::vector<std::string> ListSPIBuses() override;
};

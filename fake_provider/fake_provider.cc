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

#include <string>
#include <vector>

#include "peripheralprovider/fake_provider.h"
#include "peripheralprovider/provider_builder.h"

using peripheralprovider::Status;
using std::string;
using std::vector;

bool FakeProvider::Init() {
  return true;
}

Status FakeProvider::EnableGPIO(const string& pin_name, string* path) {
  return Status::Ok;
}

Status FakeProvider::ReleaseGPIO(const string& pin_name) {
  return Status::Ok;
}

vector<string> FakeProvider::ListGPIOPins() {
  return vector<string>();
}

Status FakeProvider::EnableSPI(const string& bus_name, string* path) {
  return Status::Ok;
}

Status FakeProvider::ReleaseSPI(const string& bus_name) {
  return Status::Ok;
}

vector<string> FakeProvider::ListSPIBuses() {
  return vector<string>();
}

Status FakeProvider::EnableI2C(const string& bus_name, string* path) {
  return Status::Ok;
}

Status FakeProvider::ReleaseI2C(const string& bus_name) {
  return Status::Ok;
}

vector<string> FakeProvider::ListI2CBuses() {
  return vector<string>();
}

peripheralprovider::ProviderInterface* peripheralprovider::CreateProvider() {
  return new FakeProvider();
}

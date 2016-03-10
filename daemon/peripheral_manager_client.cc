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

Status PeripheralManagerClient::ListGpio(std::vector<std::string>* gpios) {
  *gpios = GpioManager::GetGpioManager()->GetGpioPins();
  return Status::ok();
}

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

Status PeripheralManagerClient::ListSpiBuses(std::vector<std::string>* buses) {
  *buses = SpiManager::GetSpiManager()->GetSpiDevBuses();
  return Status::ok();
}

Status PeripheralManagerClient::OpenSpiDevice(const std::string& name) {
  std::unique_ptr<SpiDevice> device =
      SpiManager::GetSpiManager()->OpenSpiDevice(name);

  if (!device) {
    LOG(WARNING) << "Failed to open device " << name;
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
  }

  spi_devices_.emplace(name, std::move(device));
  return Status::ok();
}

Status PeripheralManagerClient::ReleaseSpiDevice(const std::string& name) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  spi_devices_.erase(name);
  return Status::ok();
}

Status PeripheralManagerClient::SpiDeviceWriteByte(const std::string& name,
                                                   int8_t byte) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (spi_devices_.find(name)->second->WriteByte(byte))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceWriteBuffer(
    const std::string& name,
    const std::vector<uint8_t>& buffer) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (spi_devices_.find(name)->second->WriteBuffer(buffer.data(),
                                                   buffer.size()))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceTransfer(
    const std::string& name,
    const std::unique_ptr<std::vector<uint8_t>>& tx_data,
    std::unique_ptr<std::vector<uint8_t>>* rx_data,
    int size) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  uint8_t* data_sent = tx_data ? tx_data->data() : nullptr;
  if (!rx_data) {
    if (spi_devices_.find(name)->second->Transfer(data_sent, nullptr, size)) {
      return Status::ok();
    }
  } else {
    rx_data->reset(new std::vector<uint8_t>(size));
    if (spi_devices_.find(name)->second->Transfer(data_sent, (*rx_data)->data(),
                                                  size)) {
      return Status::ok();
    }
  }

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceSetMode(const std::string& name,
                                                 int mode) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (spi_devices_.find(name)->second->SetMode(SpiMode(mode)))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceSetFrequency(const std::string& name,
                                                      int frequency_hz) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (frequency_hz > 0 &&
      spi_devices_.find(name)->second->SetFrequency(frequency_hz))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceSetBitJustification(
    const std::string& name,
    bool lsb_first) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (spi_devices_.find(name)->second->SetBitJustification(lsb_first))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

Status PeripheralManagerClient::SpiDeviceSetBitsPerWord(const std::string& name,
                                                        int nbits) {
  if (!spi_devices_.count(name))
    return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_DEVICE);

  if (spi_devices_.find(name)->second->SetBitsPerWord(nbits))
    return Status::ok();

  return Status::fromServiceSpecificError(PERIPHERAL_IO_UNKNOWN_ERROR);
}

}  // namespace android

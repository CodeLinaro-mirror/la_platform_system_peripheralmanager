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

#include "spi_driver_spidev.h"

#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>
#include <string>

#include <base/logging.h>

namespace android {
namespace {

const char kSpiDevPath[] = "/dev/spidev";

}  // namespace

SpiDriverSpiDev::SpiDriverSpiDev(CharDeviceFactory* char_device_factory)
    : fd_(-1), char_device_factory_(char_device_factory) {}

SpiDriverSpiDev::~SpiDriverSpiDev() {
  if (fd_ >= 0 && char_interface_ != nullptr) {
    char_interface_->Close(fd_);
  }
}

bool SpiDriverSpiDev::Init(uint32_t bus_id, uint32_t cs) {
  if (fd_ >= 0) {
    return false;
  }

  // Get a char device. If char_device_factory_ is set
  // then this is a unittest and the char device is provided
  // by the test. Otherwise create a normal CharDevice.
  if (!char_device_factory_) {
    char_interface_.reset(new CharDevice());
  } else {
    char_interface_ = char_device_factory_->NewCharDevice();
  }

  std::string path =
      kSpiDevPath + std::to_string(bus_id) + "." + std::to_string(cs);

  int fd = char_interface_->Open(path.c_str(), O_RDWR);
  if (fd < 0)
    return false;

  fd_ = fd;
  return true;
}

// TODO(leecam): Wire up these IOCTLs once the client code lands.
bool SpiDriverSpiDev::Transfer(const void* tx_data, void* rx_data, size_t len) {
  LOG(INFO) << "SPI Transfer";
  return true;
}

bool SpiDriverSpiDev::SetFrequency(uint32_t speed_hz) {
  if (fd_ < 0)
    return false;
  // Get the max speed and ensure speed_hz is less than it.
  uint32_t max_speed = 0;
  if (char_interface_->Ioctl(fd_, SPI_IOC_RD_MAX_SPEED_HZ, &max_speed) != 0)
    return false;
  if (speed_hz > max_speed)
    speed_hz = max_speed;

  speed_hz_ = speed_hz;
  return true;
}

bool SpiDriverSpiDev::SetMode(SpiMode mode) {
  return true;
}

bool SpiDriverSpiDev::SetBitJustification(bool lsb_first) {
  return true;
}

bool SpiDriverSpiDev::SetBitsPerWord(uint32_t bits_per_word) {
  return true;
}

}  // namespace android

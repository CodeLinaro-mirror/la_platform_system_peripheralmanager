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

#ifndef SYSTEM_PERIPHERALMANAGER_ERRORS_H_
#define SYSTEM_PERIPHERALMANAGER_ERRORS_H_

#include <sys/cdefs.h>

/// @defgroup Errors Peripheral IO Errors
/// @brief Error Codes
/// @{

/// Peripherial IO common error codes
enum peripheral_error_t {
  PERIPHERAL_IO_OK,  /**<  Ok */
  PERIPHERAL_IO_UNKNOWN_DEVICE,   /**<  Unknown device */
  PERIPHERAL_IO_DEVICE_IN_USE,   /**<  Device in use */
  PERIPHERAL_IO_FUNCTION_NOT_IMPLEMENTED,   /**<  Function not supported on device. */
  PERIPHERAL_IO_UNKNOWN_ERROR,  /**<  Generic error */
};

/// @}

#endif  // SYSTEM_PERIPHERALMANAGER_ERRORS_H_

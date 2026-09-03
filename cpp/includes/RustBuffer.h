/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/
 */
#pragma once

#include "Bridging.h"
#include "ForeignBytes.h"
#include "UniffiCallInvoker.h"
#include <jsi/jsi.h>

// capacity and len are u64 in uniffi-core's #[repr(C)] RustBuffer regardless of
// pointer width, so they cannot be size_t: on 32-bit ABIs that shrinks the
// struct to 12 bytes against Rust's 20 and every buffer crossing the FFI is
// misread.
struct RustBuffer {
  uint64_t capacity;
  uint64_t len;
  uint8_t *data;
};

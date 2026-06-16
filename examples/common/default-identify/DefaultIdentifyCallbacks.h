/*
 *
 *    Copyright (c) 2024 Project CHIP Authors
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

#pragma once

#include <app/clusters/identify-server/identify-server.h>

/**
 * Default Identify cluster callback implementations.
 *
 * These provide a common logging-only implementation of the Identify cluster
 * callbacks (OnIdentifyStart, OnIdentifyStop, OnTriggerEffect) that are
 * duplicated across many example applications.
 *
 * Applications can use these directly when no hardware-specific identify
 * behavior is needed.
 */
void DefaultOnIdentifyStart(::Identify * identify);
void DefaultOnIdentifyStop(::Identify * identify);
void DefaultOnTriggerEffect(::Identify * identify);

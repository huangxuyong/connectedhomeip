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

#include "NamedPipeCommands.h"

#include <lib/core/CHIPError.h>
#include <lib/support/logging/CHIPLogging.h>

#include <string>
#include <sys/types.h>
#include <unistd.h>

/**
 * A reusable helper that wraps the common boilerplate for starting and stopping
 * NamedPipeCommands with a FIFO path based on the process ID.
 *
 * Usage:
 *   NamedPipeCommandsHandler handler("/tmp/chip_my_app_fifo_", &myDelegate);
 *   handler.Start();   // in ApplicationInit()
 *   handler.Stop();    // in ApplicationShutdown()
 */
class NamedPipeCommandsHandler
{
public:
    NamedPipeCommandsHandler(const char * fifoPathPrefix, NamedPipeCommandDelegate * delegate) :
        mFifoPathPrefix(fifoPathPrefix), mDelegate(delegate)
    {}

    CHIP_ERROR Start()
    {
        std::string path = mFifoPathPrefix + std::to_string(getpid());
        CHIP_ERROR err   = mNamedPipeCommands.Start(path, mDelegate);
        if (err != CHIP_NO_ERROR)
        {
            ChipLogError(NotSpecified, "Failed to start CHIP NamedPipeCommands");
            mNamedPipeCommands.Stop();
        }
        return err;
    }

    CHIP_ERROR Stop() { return mNamedPipeCommands.Stop(); }

private:
    std::string mFifoPathPrefix;
    NamedPipeCommandDelegate * mDelegate = nullptr;
    NamedPipeCommands mNamedPipeCommands;
};

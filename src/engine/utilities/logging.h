#pragma once

#include <string>

#include "spdlog/spdlog.h"


namespace spdlog
{
    // Logs to the console and to `filename` (relative paths are relative to the working directory)
    void initialise(const std::string& filename = "medusa.log");

    std::shared_ptr<spdlog::logger> clone_default(const std::string& name);
}

namespace logging = spdlog;

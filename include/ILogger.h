#pragma once
#include "Export.h"
#include <string>

class DOMINO_API ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& message) = 0;
    virtual void logError(const std::string& message) = 0;
};
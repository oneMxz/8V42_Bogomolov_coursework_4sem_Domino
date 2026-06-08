#pragma once
#include "ILogger.h"
#include "Export.h"

class DOMINO_API ConsoleLogger : public ILogger {
public:
    void log(const std::string& message) override;
    void logError(const std::string& message) override;
};
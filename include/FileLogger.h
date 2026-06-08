#pragma once
#include "ILogger.h"
#include "Export.h"
#include <fstream>
#include <string>

class DOMINO_API FileLogger : public ILogger {
private:
    std::ofstream _file;
public:
    FileLogger(const std::string& filename);
    ~FileLogger();
    void log(const std::string& message) override;
    void logError(const std::string& message) override;
};
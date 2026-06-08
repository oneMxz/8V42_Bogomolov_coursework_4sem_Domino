#pragma once
#include <memory>
#include <string>
#include "ILogger.h"
#include "Export.h"

enum class LoggerType { Console, File };

class DOMINO_API LoggerFactory {
public:
    static DOMINO_API std::unique_ptr<ILogger> createLogger(LoggerType type, const std::string& filepath = "");
};
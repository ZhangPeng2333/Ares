#ifndef ARES_INCLUDE_ARES_LOGGER_LOG_H
#define ARES_INCLUDE_ARES_LOGGER_LOG_H

#include <cstdint>
#include <string_view>
#include <ares/export.h>

namespace ares{

class ARES_API LogLevel final{

public:
    enum class Level : std::uint8_t
    {
        LOG_LV_DEBUG = 1, // 记录调试细节，如变量值，程序执行流程等
        LOG_LV_INFO = 2, // 记录正常运行的信息，如服务启动，数据库连接成功，玩家连接成功等
        LOG_LV_WARN = 3, // 可能存在问题，但是程序还能继续执行
        LOG_LV_ERROR = 4, // 操作故障，或功能异常需要检查处理
        LOG_LV_FATAL = 5, // 严重故障且 程序继续执行可能存在较大问题
        LOG_LV_OFF = 6, // 关闭日志
    };

    [[nodiscard]] static std::string_view ToString(Level level) noexcept;
    [[nodiscard]] static LogLevel::Level FromStiring(std::string_view value) noexcept;

};


}


#endif


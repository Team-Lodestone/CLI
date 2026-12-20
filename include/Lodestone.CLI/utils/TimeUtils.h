//
// Created by zero on 12/20/26.
//

#ifndef LODESTONE_TIMEUTILS_H
#define LODESTONE_TIMEUTILS_H
#include <chrono>
#include <cstdint>
#include <string>

namespace LodestoneCLI::Utils {
    class TimeUtils {
    public:
        /**
         * @brief Converts a uint64_t (long) time in milliseconds into a human-readable format
         * in the user's current time zone.
         *
         * @param ms uint64_t date/time (in milliseconds)
         * @return Human-readable date/time formatted as a string
         */
        static std::string formatToLocalTime(const std::uint64_t ms) {
            const auto tp = std::chrono::sys_time{
                std::chrono::milliseconds{ms}
            };
            auto local_tp = std::chrono::zoned_time{std::chrono::current_zone(), tp};
            return std::format("{:%Y-%m-%d %H:%M:%S}", local_tp);
        }
    };
}

#endif //LODESTONE_TIMEUTILS_H

/** @file TimeUtils.h
*
 * @author Zero_DSRS_VX
 * @date 12/20/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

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
            const auto tp = std::chrono::system_clock::time_point{
                std::chrono::milliseconds{ms}
            };

            const std::time_t time = std::chrono::system_clock::to_time_t(tp);

            std::tm local_tm{};

#ifdef _WIN32
            localtime_s(&local_tm, &time);
#else
            localtime_r(&time, &local_tm);
#endif

            char buffer[32]{};

            std::strftime(
                buffer,
                sizeof(buffer),
                "%Y-%m-%d %H:%M:%S",
                &local_tm
            );

            return buffer;
        }
    };
}

#endif //LODESTONE_TIMEUTILS_H

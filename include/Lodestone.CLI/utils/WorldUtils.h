/** @file WorldUtils.h
*
 * @author Zero_DSRS_VX
 * @date 12/20/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#ifndef LODESTONE_WORLDUTILS_H
#define LODESTONE_WORLDUTILS_H

#include "Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h"
#include "Lodestone.Conversion/io/options/versioned/VersionedOptions.h"
#include "Lodestone.Conversion/registry/Registries.h"
#include "Lodestone.Core/Lodestone.h"
#include "Lodestone.Level/world/World.h"

namespace LodestoneCLI::Utils {
    template <typename T>
    requires std::three_way_comparable<std::remove_cvref_t<T>>
    class WorldUtils {
    public:
        static const lodestone::conversion::io::interfaces::IDelegateIO<T> *
        getWorldDelegate(const std::string_view from_version) {
            const auto lodestone = lodestone::core::Lodestone::getInstance();

            //region Validate to/from versions
            const auto versionRegistry = lodestone->getVersionRegistry();

            std::string from(from_version);
            std::ranges::replace(from, '.', '_');

            const auto separator = from.find(':');

            if (separator == std::string::npos) {
                LODESTONE_ERROR("Invalid version format");
                return nullptr;
            }

            const auto versionEdition = from.substr(0, separator);
            const auto versionName = from.substr(separator + 1);

            if (!versionRegistry.isValid(versionEdition, versionName)) {
                LODESTONE_ERROR(from + " is not a valid version!");
                return nullptr;
            }
            //endregion

            const auto &registry = lodestone::conversion::registry::IODelegateRegistry::getInstance();
            const auto edition = from.substr(0, from.find(':'));
            const std::string delegatePath = "minecraft/" + edition + "/io";

            const lodestone::common::registry::Identifier worldIo{
                "lodestone",
                delegatePath.c_str()
            };
            const auto delegate = registry.get(worldIo);
            return delegate;
        }

        static std::unique_ptr<lodestone::level::world::World> readWorld(
            const std::filesystem::path &input_path, std::string_view from_version) {
            const auto lodestone = lodestone::core::Lodestone::getInstance();

            const auto delegate = getWorldDelegate(from_version);

            std::string from(from_version);
            std::ranges::replace(from, '.', '_');

            const auto separator = from.find(':');

            if (separator == std::string::npos) {
                LODESTONE_ERROR("Invalid version format");
                return nullptr;
            }

            const auto versionEdition = from.substr(0, separator);
            const auto versionName = from.substr(separator + 1);
            const auto edition = from.substr(0, from.find(':'));

            const auto versionRegistry = lodestone->getVersionRegistry();
            const auto fromVersionId = versionRegistry.getVersionId(versionEdition, versionName);
            if (!fromVersionId) {
                LODESTONE_ERROR("Could not resolve input version ID");
                return nullptr;
            }

            if (!delegate) {
                LODESTONE_ERROR("No World IO delegate registered for edition: " + edition);
                return nullptr;
            }

            std::unique_ptr<lodestone::level::world::World> world;
            if (auto fromSaveType = delegate->getSaveType(fromVersionId.value());
                fromSaveType == lodestone::conversion::io::interfaces::SaveType::Level) {
                auto level = delegate->readLevel(
                    lodestone::conversion::io::options::fs::FilesystemPathOptions{
                        input_path
                    },
                    lodestone::conversion::io::options::versioned::VersionedOptions{
                        fromVersionId.value()
                    }
                );
                if (level == nullptr) {
                    throw std::runtime_error("Could not read level!");
                }

                world = std::make_unique<lodestone::level::world::World>();

                // TODO: Customize dimension IDs
                world->addLevel(lodestone::level::world::World::LevelIdentifiers::PRIMARY, std::move(level).value());
            } else {
                auto result = delegate->readWorld(
                    lodestone::conversion::io::options::fs::FilesystemPathOptions{
                        input_path
                    },
                    lodestone::conversion::io::options::versioned::VersionedOptions{
                        fromVersionId.value()
                    }
                );
                if (!result) {
                    LODESTONE_ERROR("Failed to read world!");
                } else {
                    world = std::move(result.value());
                }
            }
            if (world) {
                LODESTONE_INFO("Successfully read level(s)/world!");
            }
            return world;
        }

        static void writeWorld(const std::filesystem::path &output_path, const std::string_view &to_version,
                               std::unique_ptr<lodestone::level::world::World> world) {
            const auto lodestone = lodestone::core::Lodestone::getInstance();
            const auto versionRegistry = lodestone->getVersionRegistry();

            const auto separator = to_version.find(':');

            const auto version = std::string(to_version);
            const auto versionEdition = version.substr(0, separator);
            const auto versionName = version.substr(separator + 1);

            if (!versionRegistry.isValid(versionEdition, versionName)) {
                LODESTONE_ERROR(version + " is not a valid version!");
                return;
            }

            const auto edition = version.substr(0, version.find(':'));

            const auto delegate = getWorldDelegate(to_version);
            const auto toVersion = versionRegistry.getVersionId(versionEdition, versionName);
            if (!toVersion) {
                LODESTONE_ERROR("Could not resolve output version ID");
                return;
            }

            if (!delegate) {
                LODESTONE_ERROR("No IO delegate registered for edition: " + edition);
                return;
            }

            if (auto toSaveFormat = delegate->getSaveType(toVersion.value());
                toSaveFormat == lodestone::conversion::io::interfaces::SaveType::Level) {
                const auto &levels = world->getLevels();
                const bool singleLevel = levels.size() == 1;

                for (const auto &[dim, level]: levels) {
                    if (!level)
                        continue;

                    // Write single level to output path directly
                    // If multiple dimensions, dimensions are placed into output path / dimension ID
                    // Only applies for worlds being converted to formats which are level only
                    auto outputFile = singleLevel
                                          ? output_path
                                          : output_path / dim.toString();

                    if (outputFile.extension() != ".dat")
                        outputFile.replace_extension(".dat");

                    if (const auto parent = outputFile.parent_path(); !parent.empty())
                        std::filesystem::create_directories(parent);

                    // TODO: Add options
                    auto result = delegate->writeLevel(
                        lodestone::conversion::io::options::fs::FilesystemPathOptions{
                            outputFile
                        },
                        lodestone::conversion::io::options::versioned::VersionedOptions{
                            static_cast<int>(toVersion.value())
                        },
                        level
                    );
                    if (!result) {
                        LODESTONE_ERROR("Failed to write level!");
                    }
                }
            } else {
                // TODO: Add options
                auto result = delegate->writeWorld(lodestone::conversion::io::options::fs::FilesystemPathOptions{
                                                       output_path
                                                   },
                                                   lodestone::conversion::io::options::versioned::VersionedOptions{
                                                       static_cast<int>(toVersion.value())
                                                   }, world);
                if (!result) {
                    LODESTONE_ERROR("Failed to write level!");
                }

                LODESTONE_INFO("Successfully wrote level(s)/world!");
            }
        }
    };
}

#endif //LODESTONE_WORLDUTILS_H

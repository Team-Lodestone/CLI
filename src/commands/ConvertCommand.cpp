//
// Created by zero on 11/19/26.
//

#include "Lodestone.CLI/commands/ConvertCommand.h"

#include "Lodestone.Core/Lodestone.h"

#include <iostream>
#include <ranges>

#include "Lodestone.CLI/commands/CommandBuilder.h"
#include "Lodestone.CLI/utils/IdentifierUtils.h"
#include "Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h"
#include "Lodestone.Conversion/registry/Registries.h"
#include "Lodestone.Level/world/World.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::ConvertCommand::registerCommand() {
    const auto inputOption = OptionBuilder::create()
            ->setOptionName("input")
            .setOptionDescription("Level/World to be converted")
            .addRequirement(OptionRequirements::EXISTING_FILE_OR_DIR)
            .addAlias("-i")
            .setCallback(input_path)
            .isRequired(true)
            .build();

    const auto outputOption = OptionBuilder::create()
            ->setOptionName("output")
            .setOptionDescription("Converted level/world destination")
            .addAlias("-o")
            .setCallback(output_path)
            .isRequired(true)
            .build();

    const auto fromOption = OptionBuilder::create()
            ->setOptionName("from")
            .setOptionDescription("Source version")
            .addAlias("-f")
            .setCallback(m_fromVersion)
            .isRequired(true)
            .build();

    const auto toOption = OptionBuilder::create()
            ->setOptionName("to")
            .setOptionDescription("Destination version")
            .addAlias("-t")
            .setCallback(m_toVersion)
            .isRequired(true)
            .build();

    // TODO: --io-from / --io-to options

    auto command = CommandBuilder::create();

    command
            ->setCommandName("convert")
            .setCommandDescription("Converts a level/world to another format or version")
            .addOption(inputOption)
            .addOption(outputOption)
            .addOption(fromOption)
            .addOption(toOption)
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::ConvertCommand::execute() {
    const auto lodestone = lodestone::core::Lodestone::getInstance();

    LOG_INFO("Input:       " + input_path.string());
    LOG_INFO("Output:      " + output_path.string());
    LOG_INFO("From:        " + m_fromVersion);
    LOG_INFO("To:          " + m_toVersion);

    //region Validate to/from versions
    const auto versionRegistry = lodestone->getVersionRegistry();

    std::ranges::replace(m_fromVersion, '.', '_');
    std::ranges::replace(m_toVersion, '.', '_');

    // for (auto &version: versionRegistry.getVersions("java")) {
    //     LOG_INFO("Registered: java:" + version);
    // }
    const auto separator = m_fromVersion.find(':');

    if (separator == std::string::npos) {
        LOG_ERROR("Invalid version format");
        return;
    }

    const auto from_edition = m_fromVersion.substr(0, separator);
    const auto from_versionName = m_fromVersion.substr(separator + 1);

    if (!versionRegistry.isValid(from_edition, from_versionName)) {
        LOG_ERROR(m_fromVersion + " is not a valid version!");
        return;
    }

    const auto to_edition = m_toVersion.substr(0, separator);
    const auto to_versionName = m_toVersion.substr(separator + 1);

    if (!versionRegistry.isValid(to_edition, to_versionName)) {
        LOG_ERROR(m_toVersion + " is not a valid version!");
        return;
    }
    //endregion

    //region Read world
    const auto &registry = lodestone::conversion::registry::IODelegateRegistry::getInstance();
    const auto fromEdition = m_fromVersion.substr(0, m_fromVersion.find(':'));
    const std::string delegatePath = "minecraft/" + fromEdition + "/io";

    const lodestone::common::registry::Identifier worldIo{
        "lodestone",
        delegatePath.c_str()
    };
    const auto delegate = registry.get(worldIo);

    const auto fromVersion = versionRegistry.getVersionId(from_edition, from_versionName);
    if (!fromVersion) {
        LOG_ERROR("Could not resolve input version ID");
        return;
    }

    if (!delegate) {
        LOG_ERROR("No World IO delegate registered for edition: " + fromEdition);
        return;
    }

    std::unique_ptr<lodestone::level::world::World> fromWorld;
    if (auto fromSaveType = delegate->getSaveType(fromVersion.value());
        fromSaveType == lodestone::conversion::io::interfaces::SaveType::Level) {
        auto level = delegate->readLevel(
            lodestone::conversion::io::options::fs::FilesystemPathOptions{
                input_path
            },
            lodestone::conversion::io::options::versioned::VersionedOptions{
                fromVersion.value()
            }
        );
        if (level == nullptr) {
            throw std::runtime_error("Could not read level!");
        }

        fromWorld = std::make_unique<lodestone::level::world::World>();

        // TODO: Customize dimension IDs
        fromWorld->addLevel(lodestone::level::world::World::Dimension::OVERWORLD, std::move(level));
    } else {
        fromWorld = delegate->readWorld(
            lodestone::conversion::io::options::fs::FilesystemPathOptions{
                input_path
            },
            lodestone::conversion::io::options::versioned::VersionedOptions{
                fromVersion.value()
            }
        );
    }
    //endregion
    if (fromWorld) {
        LOG_INFO("Successfully read level/world!");
    }

    //region Write world
    const auto toEdition = m_toVersion.substr(0, m_toVersion.find(':'));
    const std::string toDelegatePath = "minecraft/" + toEdition + "/io";

    const lodestone::common::registry::Identifier toWorldIo{
        "lodestone",
        toDelegatePath.c_str()
    };
    const auto toDelegate = registry.get(toWorldIo);
    const auto toVersion = versionRegistry.getVersionId(to_edition, to_versionName);
    if (!toVersion) {
        LOG_ERROR("Could not resolve input version ID");
        return;
    }

    if (!toDelegate) {
        LOG_ERROR("No IO delegate registered for edition: " + toEdition);
        return;
    }

    if (auto toSaveFormat = delegate->getSaveType(toVersion.value());
        toSaveFormat == lodestone::conversion::io::interfaces::SaveType::Level) {
        const auto &levels = fromWorld->getLevels();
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
            toDelegate->writeLevel(
                lodestone::conversion::io::options::fs::FilesystemPathOptions{
                    outputFile
                },
                lodestone::conversion::io::options::versioned::VersionedOptions{
                    static_cast<int>(toVersion.value())
                },
                level
            );
        }
    } else {
        // TODO: Add options
        toDelegate->writeWorld(lodestone::conversion::io::options::fs::FilesystemPathOptions{
                                   output_path
                               },
                               lodestone::conversion::io::options::versioned::VersionedOptions{
                                   static_cast<int>(toVersion.value())
                               }, fromWorld);

        LOG_INFO("Successfully wrote world!");
    }

    //endregion
}

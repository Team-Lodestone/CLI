/** @file ConvertCommand.cpp
*
 * @author Zero_DSRS_VX
 * @date 11/19/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#include "Lodestone.CLI/commands/ConvertCommand.h"

#include <iostream>
#include <ranges>

#include "Lodestone.CLI/commands/CommandBuilder.h"
#include "Lodestone.CLI/utils/WorldUtils.h"
#include "Lodestone.Conversion/io/options/fs/FilesystemPathOptions.h"
#include "Lodestone.Conversion/registry/Registries.h"
#include "Lodestone.Level/world/World.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::ConvertCommand::registerCommand() {
    const auto inputOption = OptionBuilder::create()
            ->setOptionName("input")
            .setOptionDescription("Level/World to be converted")
            .addRequirement(OptionRequirements::EXISTING_FILE_OR_DIR)
            .addAlias("-i")
            .setCallback(this->input_path)
            .isRequired(true)
            .build();

    const auto outputOption = OptionBuilder::create()
            ->setOptionName("output")
            .setOptionDescription("Converted level/world destination")
            .addAlias("-o")
            .setCallback(this->output_path)
            .isRequired(true)
            .build();

    const auto fromOption = OptionBuilder::create()
            ->setOptionName("from")
            .setOptionDescription("Source version")
            .addAlias("-f")
            .setCallback(this->m_fromVersion)
            .isRequired(true)
            .build();

    const auto toOption = OptionBuilder::create()
            ->setOptionName("to")
            .setOptionDescription("Destination version")
            .addAlias("-t")
            .setCallback(this->m_toVersion)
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
    LODESTONE_INFO("Input:       " + this->input_path.string());
    LODESTONE_INFO("Output:      " + this->output_path.string());
    LODESTONE_INFO("From:        " + this->m_fromVersion);
    LODESTONE_INFO("To:          " + this->m_toVersion);

    auto fromWorld = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);
    Utils::WorldUtils::writeWorld(this->output_path, this->m_toVersion, std::move(fromWorld));
}

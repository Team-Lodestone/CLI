/** @file ValidateCommand.cpp
*
 * @author Zero_DSRS_VX
 * @date 11/19/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#include "Lodestone.CLI/commands/ValidateCommand.h"

#include "Lodestone.CLI/utils/WorldUtils.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::ValidateCommand::registerCommand() {
    auto command = CommandBuilder::create();

    const auto inputOption = OptionBuilder::create()
            ->setOptionName("input")
            .setOptionDescription("File location of level/world")
            .addRequirement(OptionRequirements::EXISTING_FILE_OR_DIR)
            .addAlias("-i")
            .setCallback(this->input_path)
            .isRequired(true)
            .build();

    const auto fromOption = OptionBuilder::create()
            ->setOptionName("from")
            .setOptionDescription("Source version")
            .addAlias("-f")
            .setCallback(this->m_fromVersion)
            .isRequired(true)
            .build();

    command
            ->setCommandName("validate")
            .setCommandDescription("Validates a world against the expected format/version")
            .addOption(inputOption)
            .addOption(fromOption)
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::ValidateCommand::execute() {
    LODESTONE_INFO("Input:       " + this->input_path.string());
    LODESTONE_INFO("From:        " + this->m_fromVersion);

    const auto fromWorld = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);
    LODESTONE_INFO("TODO: Not implemented yet!");
}

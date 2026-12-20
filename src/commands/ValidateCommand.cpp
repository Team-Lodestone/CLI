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

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::ValidateCommand::registerCommand() {
    auto command = CommandBuilder::create();

    command
            ->setCommandName("validate")
            .setCommandDescription("Validates a world against the expected format/version")
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::ValidateCommand::execute() {
}

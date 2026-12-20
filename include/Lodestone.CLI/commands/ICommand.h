/** @file ICommand.h
*
 * @author Zero_DSRS_VX
 * @date 11/19/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#ifndef LODESTONE_CLI_ICOMMAND_H
#define LODESTONE_CLI_ICOMMAND_H

#pragma once

#include "Lodestone.CLI/commands/CommandBuilder.h"

namespace LodestoneCLI::Commands {
    class ICommand {
    public:
        virtual ~ICommand() = default;

        virtual std::shared_ptr<CommandBuilder> registerCommand() = 0;

        virtual void execute() = 0;
    };
}

#endif //LODESTONE_CLI_ICOMMAND_H

/** @file ConvertCommand.h
*
 * @author Zero_DSRS_VX
 * @date 11/19/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#ifndef LODESTONE_CLI_CONVERT_COMMAND_H
#define LODESTONE_CLI_CONVERT_COMMAND_H

#include "CommandBuilder.h"
#include "Lodestone.CLI/commands/ICommand.h"

namespace LodestoneCLI::Commands {
    class ConvertCommand : public ICommand {
    public:
        std::shared_ptr<CommandBuilder> registerCommand() override;

        void execute() override;

    private:
        // Required parameters
        std::filesystem::path input_path;
        std::filesystem::path output_path;

        std::string m_fromVersion;
        std::string m_toVersion;
    };
}

#endif //LODESTONE_CLI_CONVERT_COMMAND_H

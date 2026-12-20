//
// Created by zero on 11/19/26.
//

#ifndef LODESTONE_CLI_INFO_COMMAND_H
#define LODESTONE_CLI_INFO_COMMAND_H

#include "Lodestone.CLI/commands/ICommand.h"

namespace LodestoneCLI::Commands {
    class InfoCommand : public ICommand {
    public:
        std::shared_ptr<CommandBuilder> registerCommand() override;

        void execute() override;
    private:
        // Required parameters
        std::filesystem::path input_path;

        std::string m_fromVersion;
    };
}

#endif //LODESTONE_CLI_INFO_COMMAND_H

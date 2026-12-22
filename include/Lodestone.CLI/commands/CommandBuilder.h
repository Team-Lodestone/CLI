/** @file CommandBuilder.h
*
 * @author Zero_DSRS_VX
 * @date 11/25/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#ifndef LODESTONE_CLI_COMMAND_BUILDER_H
#define LODESTONE_CLI_COMMAND_BUILDER_H

#include <filesystem>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "OptionBuilder.h"

namespace LodestoneCLI::Commands {
    class CommandBuilder {
    public:
        static std::shared_ptr<CommandBuilder> create();

        //region Setters
        CommandBuilder &setCommandName(const std::string &commandName);

        CommandBuilder &setCommandDescription(const std::string &commandDescription);

        CommandBuilder& setFallthrough(bool fallthrough);

        CommandBuilder &addOption(const OptionBuilder &option);

        LodestoneCLI::Commands::CommandBuilder &addSubcommand(const CommandBuilder &subcommand);

        CommandBuilder &setCallback(std::function<void()> callback) {
            this->m_callback = std::move(callback);
            return *this;
        }

        //endregion

        //region Getters
        std::string getCommandName();

        std::string getCommandDescription();

        std::function<void()> getCallback() {
            return this->m_callback;
        };
        //endregion

        void build(CLI::App *app);

    private:
        std::string m_commandName;
        std::string m_commandDescription;

        bool m_fallthrough = false;

        std::vector<OptionBuilder> m_options;
        std::vector<CommandBuilder> m_subcommands;

        std::function<void()> m_callback;
    };
}

#endif //LODESTONE_CLI_COMMAND_BUILDER_H

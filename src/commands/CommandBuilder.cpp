/** @file CommandBuilder.cpp
*
 * @author Zero_DSRS_VX
 * @date 11/25/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#include "Lodestone.CLI/commands/CommandBuilder.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::CommandBuilder::create() {
    return std::make_shared<CommandBuilder>();
}

//region Setters
LodestoneCLI::Commands::CommandBuilder &LodestoneCLI::Commands::CommandBuilder::setCommandName(
    const std::string &commandName) {
    this->m_commandName = commandName;
    return *this;
}

LodestoneCLI::Commands::CommandBuilder &LodestoneCLI::Commands::CommandBuilder::setCommandDescription(
    const std::string &commandDescription) {
    this->m_commandDescription = commandDescription;
    return *this;
}

LodestoneCLI::Commands::CommandBuilder &LodestoneCLI::Commands::CommandBuilder::setFallthrough(const bool fallthrough) {
    this->m_fallthrough = fallthrough;
    return *this;
}

LodestoneCLI::Commands::CommandBuilder &LodestoneCLI::Commands::CommandBuilder::addOption(const OptionBuilder &option) {
    this->m_options.push_back(option);
    return *this;
}

LodestoneCLI::Commands::CommandBuilder &LodestoneCLI::Commands::CommandBuilder::addSubcommand(
    const CommandBuilder &subcommand) {
    this->m_subcommands.push_back(subcommand);
    return *this;
}

//endregion

//region Getters
std::string LodestoneCLI::Commands::CommandBuilder::getCommandName() {
    return this->m_commandName;
}

std::string LodestoneCLI::Commands::CommandBuilder::getCommandDescription() {
    return this->m_commandDescription;
}

//endregion

void LodestoneCLI::Commands::CommandBuilder::build(CLI::App *app) {
    auto *command =
            app->add_subcommand(this->getCommandName(), this->getCommandDescription())->
            fallthrough(this->m_fallthrough)->positionals_at_end(true);

    for (CommandBuilder &subcommand: this->m_subcommands) {
        subcommand.build(app);
    }

    for (const OptionBuilder &option: this->m_options) {
        std::vector<std::string> aliases = option.getAliases();

        // Join aliases for CLI11
        // Otherwise, use option name as only name
        CLI::Option *cli_option;
        if (!aliases.empty()) {
            std::ostringstream oss;
            aliases.push_back("--" + option.getName());
            for (size_t i = 0; i < aliases.size(); ++i) {
                if (i > 0) {
                    oss << ",";
                }
                oss << aliases[i];
            }

            const std::string joinedAliases = oss.str();

            cli_option = command->add_option(joinedAliases, option.getCallback(), option.getDescription());
        } else {
            cli_option = command->add_option(option.getName(), option.getCallback(), option.getDescription());
        }

        if (option.isRequired()) {
            cli_option->required();
        }

        for (const OptionRequirement &requirement: option.getRequirements()) {
            cli_option->check(requirement.toValidator());
        }
    }

    command->callback([this] {
        if (this->m_callback) {
            this->m_callback();
        }
    });
}

/** @file VisualizeCommand.cpp
*
 * @author Zero_DSRS_VX
 * @date 12/20/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#include "Lodestone.CLI/commands/VisualizeCommand.h"

#include "Lodestone.CLI/utils/WorldUtils.h"
#include "Lodestone.Common/util/Logging.h"
#include "Lodestone.Viewer/Visualizer.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::VisualizeCommand::registerCommand() {
    const auto inputOption = OptionBuilder::create()
            ->setOptionName("input")
            .setOptionDescription("File location of level/world")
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

    auto command = CommandBuilder::create();

    command
            ->setCommandName("visualize")
            .setCommandDescription("Creates a visual representation of a given level/world")
            .addOption(inputOption)
            .addOption(outputOption)
            .addOption(fromOption)
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::VisualizeCommand::execute() {
    LOG_INFO("Input:       " + this->input_path.string());
    LOG_INFO("Output:      " + this->output_path.string());
    LOG_INFO("From:        " + this->m_fromVersion);

    const auto fromWorld = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);
    lodestone::viewer::Visualizer::createAll(this->output_path, fromWorld.get());
}

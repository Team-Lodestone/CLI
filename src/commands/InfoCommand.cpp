/** @file InfoCommand.cpp
*
 * @author Zero_DSRS_VX
 * @date 11/19/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#include "Lodestone.CLI/commands/InfoCommand.h"

#include "Lodestone.CLI/utils/TimeUtils.h"
#include "Lodestone.CLI/utils/WorldUtils.h"
#include "Lodestone.Common/util/Logging.h"
#include "Lodestone.Conversion/io/interfaces/IDelegateIO.h"
#include "Lodestone.Core/Lodestone.h"
#include "Lodestone.Level/world/World.h"

std::shared_ptr<LodestoneCLI::Commands::CommandBuilder> LodestoneCLI::Commands::InfoCommand::registerCommand() {
    const auto inputOption = OptionBuilder::create()
            ->setOptionName("input")
            .setOptionDescription("File location of level/world")
            .addRequirement(OptionRequirements::EXISTING_FILE_OR_DIR)
            .addAlias("-i")
            .setCallback(this->input_path)
            .isRequired(true)
            .build();

    // TODO: Future - auto detect game version automatically
    const auto fromOption = OptionBuilder::create()
            ->setOptionName("from")
            .setOptionDescription("Source version")
            .addAlias("-f")
            .setCallback(this->m_fromVersion)
            .isRequired(true)
            .build();

    auto command = CommandBuilder::create();

    command
            ->setCommandName("info")
            .setCommandDescription("Displays information about a given level/world")
            .addOption(inputOption)
            .addOption(fromOption)
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::InfoCommand::execute() {
    LOG_INFO("Input:       " + this->input_path.string());
    LOG_INFO("From:        " + this->m_fromVersion);

    const auto world = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);

    //region List Level/World Info
    LOG_INFO("World creation time: " + Utils::TimeUtils::formatToLocalTime(world->getCreationTime()));

    LOG_INFO("Dimensions:");
    // List level/dimension information
    for (const auto &[id, lvl]: world->getLevels()) {
        const auto bounds = lvl->getBlockBounds();
        const auto spawnPos = lvl->getSpawnPos();

        LOG_INFO("\tDimension ID: " + id.getString());
        LOG_INFO("\tDimension creation time: " + Utils::TimeUtils::formatToLocalTime(lvl->getCreationTime()));
        LOG_INFO(std::format("\tSpawn XYZ: {}, {}, {}", spawnPos.x, spawnPos.y, spawnPos.z));

        LOG_INFO("\tDimension bounds: ");
        LOG_INFO(std::format("\t\tMinimum: {}, {}. {}", bounds.min.x, bounds.min.y, bounds.min.z));
        LOG_INFO(std::format("\t\tMaximum: {}, {}, {}", bounds.max.x, bounds.max.y, bounds.max.z));
    }

    //endregion
}

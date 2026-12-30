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

#include "BinaryIO/stream/BinaryOutputStream.h"
#include "Lodestone.CLI/utils/WorldUtils.h"
#include "Lodestone.Common/util/Logging.h"
#include "Lodestone.Visualizer/Visualizer.h"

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
    auto heightMapCommand = CommandBuilder::create();

    heightMapCommand
            ->setCommandName("heightmap")
            .setCommandDescription("Generates a height map for a given level/world")
            .addOption(inputOption)
            .addOption(outputOption)
            .addOption(fromOption)
            .setCallback([this] {
                generateHeightMap();
            });

    command
            ->setCommandName("visualize")
            .setCommandDescription("Creates a visual representation of a given level/world")
            .setFallthrough(true)
            .addOption(inputOption)
            .addOption(outputOption)
            .addOption(fromOption)
            .addSubcommand(*heightMapCommand)
            .setCallback([this] {
                execute();
            });

    return command;
}

void LodestoneCLI::Commands::VisualizeCommand::execute() {
    LODESTONE_INFO("Input:       " + this->input_path.string());
    LODESTONE_INFO("Output:      " + this->output_path.string());
    LODESTONE_INFO("From:        " + this->m_fromVersion);

    const auto fromWorld = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);
    lodestone::visualizer::Visualizer::createMap(this->output_path, fromWorld.get());
}

void LodestoneCLI::Commands::VisualizeCommand::generateHeightMap() const {
    LODESTONE_INFO("Input:       " + this->input_path.string());
    LODESTONE_INFO("Output:      " + this->output_path.string());
    LODESTONE_INFO("From:        " + this->m_fromVersion);

    const auto world = Utils::WorldUtils::readWorld(this->input_path, this->m_fromVersion);
    const auto &levels = world->getLevels();
    const bool singleLevel = levels.size() == 1;
    for (const auto &[id, lvl]: levels) {
        if (!lvl)
            continue;

        // Write single level to output path directly
        // If multiple dimensions, dimensions are placed into output path / dimension ID
        // Only applies for worlds being converted to formats which are level only
        auto outputFile = singleLevel
                              ? output_path
                              : output_path / id.toString();

        if (outputFile.extension() != ".dat")
            outputFile.replace_extension(".dat");

        if (const auto parent = outputFile.parent_path(); !parent.empty())
            std::filesystem::create_directories(parent);

        const auto heightmap = lodestone::visualizer::Visualizer::getHeightmap(lvl.get());

        auto [min, max] = lvl->getBlockBounds();

        const int width = max.x - min.x + 1;
        const int length = max.z - min.z + 1;
        LODESTONE_INFO("World width: " + std::to_string(width));
        LODESTONE_INFO("World length: " + std::to_string(length));

        std::ofstream strm(outputFile, std::ios::binary);
        bio::stream::BinaryOutputStream bos(strm);
        bos.writeBytes(reinterpret_cast<const uint8_t*>(heightmap), width * length * sizeof(int16_t));
        LODESTONE_INFO("Wrote heightmap to file: " + outputFile.string());
        strm.close();
    }
}

/** @file VisualizeCommand.h
*
 * @author Zero_DSRS_VX
 * @date 12/20/26
 *
 * @device PC
 *
 * @copyright Copyright (c) 2026 Team Lodestone
 * @license This project is licensed under the LGPL 3.0 license, see the LICENSE file for details.
 */

#ifndef LODESTONE_VISUALIZECOMMAND_H
#define LODESTONE_VISUALIZECOMMAND_H

#include "Lodestone.CLI/commands/CommandBuilder.h"
#include "Lodestone.CLI/commands/ICommand.h"

namespace LodestoneCLI::Commands {
    class VisualizeCommand : public ICommand {
    public:
        std::shared_ptr<CommandBuilder> registerCommand() override;

        void execute() override;

        void generateHeightMap() const;

    private:
        // Required parameters
        std::filesystem::path input_path;
        std::filesystem::path output_path;

        std::string m_fromVersion;
    };
}

#endif //LODESTONE_VISUALIZECOMMAND_H
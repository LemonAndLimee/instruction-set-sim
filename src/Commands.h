#include <memory>

#include "ArchitectureLibrary.h"

#pragma once

namespace Commands
{

/**
 * \brief  Loops waiting for and executing user commands. This becomes the program event loop,
 *         so it is not exited until the program end.
 */
void commandLoop(std::shared_ptr<ArchitectureLibrary> lib);

}
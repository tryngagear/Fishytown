#include "settlement_core/filesystem.h"
#include "physfs.h"
#include "settlement_core/logger.h"

using namespace core;

bool core::InitializePhysFS()
{
    if(!PHYSFS_init(0)) {
        LogError("Failed to initialize PhysFS: %s", PHYSFS_getLastError());
        return false;
    }

    return true;
}

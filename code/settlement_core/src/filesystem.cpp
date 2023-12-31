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

bool core::TerminatePhysFS()
{
    if(!PHYSFS_deinit()) {
        LogError("Failed to terminate PhysFS: %s", PHYSFS_getLastError());
        return false;
    }

    return true;
}

bool core::Mount(cstring path, cstring mountPoint)
{
    if(!PHYSFS_mount(path, mountPoint, 1)) {
        LogError("Failed to mount %s to %s: %s", path, mountPoint, PHYSFS_getLastError());
        return false;
    }

    return true;
}

bool core::Unmount(cstring path)
{
    if(!PHYSFS_unmount(path)) {
        LogError("Failed to unmount %s: %s", path, PHYSFS_getLastError());
        return false;
    }

    return true;
}

bool core::Exists(cstring filepath)
{
    return PHYSFS_exists(filepath);
}

#include "settlement_core/filesystem/vfs.h"
#include "physfs.h"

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

bool core::IsDirectory(cstring path)
{
    PHYSFS_Stat stat;
    return IsDirectory(path, stat);
}

bool core::IsDirectory(cstring path, PHYSFS_Stat& stat)
{
    if(!PHYSFS_stat(path, &stat)) {
        LogError("Failed to stat %s: %s", path, PHYSFS_getLastError());
        return false;
    }

    return stat.filetype == PHYSFS_FILETYPE_DIRECTORY;
}

bool core::IsFile(cstring path)
{
    PHYSFS_Stat stat;
    return IsFile(path, stat);
}

bool core::IsFile(cstring path, PHYSFS_Stat& stat)
{
    if(!PHYSFS_stat(path, &stat)) {
        LogError("Failed to stat %s: %s", path, PHYSFS_getLastError());
        return false;
    }

    return stat.filetype == PHYSFS_FILETYPE_REGULAR;
}

std::string_view core::GetBaseDir()
{
    auto baseDir = PHYSFS_getBaseDir();
    if(!baseDir) {
        LogError("Failed to get base dir: %s", PHYSFS_getLastError());
        return nullptr;
    }

    return baseDir;
}

std::string_view core::GetRealDir(cstring path)
{
    auto realDir = PHYSFS_getRealDir(path);
    if(!realDir) {
        LogError("Failed to get real dir of %s: %s", path, PHYSFS_getLastError());
        return nullptr;
    }

    return realDir;
}

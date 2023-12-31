#include "settlement_core/file/filesystem.h"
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

uchar* core::ReadFileBinary(cstring filepath, u64& size)
{
    if(!IsFile(filepath)) {
        LogError("%s is not a file", filepath);
        return nullptr;
    }

    PHYSFS_File* file = PHYSFS_openRead(filepath);
    if(!file) {
        LogError("Failed to open %s for reading: %s", filepath, PHYSFS_getLastError());
        return nullptr;
    }

    size = PHYSFS_fileLength(file);
    uchar* buffer = new uchar[size];

    if(PHYSFS_readBytes(file, buffer, size) == -1) {
        LogError("Failed to read %s: %s", filepath, PHYSFS_getLastError());
        delete[] buffer;
        return nullptr;
    }

    PHYSFS_close(file);

    return buffer;
}

std::string core::ReadFileText(cstring filepath)
{
    u64 size;
    auto buffer = ReadFileBinary(filepath, size);

    if(!buffer) {
        return "";
    }

    std::string text(reinterpret_cast<char*>(buffer), size);
    delete[] buffer;

    return text;
}

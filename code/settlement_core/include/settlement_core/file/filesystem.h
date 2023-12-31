#ifndef CORE_FILE_FILESYSTEM_H
#define CORE_FILE_FILESYSTEM_H

#include <vector>
#include <string_view>
#include <string>

#include "settlement_core/types.h"
#include "settlement_core/logger.h"

/*
/ PHYSFS wrapper functions
/ This shouldnt depend on any other file system code
*/

// PHYSFS forward declaration
struct PHYSFS_Stat;

namespace core
{
    bool InitializePhysFS();
    bool TerminatePhysFS();

    bool Mount(cstring path, cstring mountPoint);
    bool Unmount(cstring path);

    bool Exists(cstring path);

    bool IsDirectory(cstring path);
    bool IsDirectory(cstring path, PHYSFS_Stat& stat);

    bool IsFile(cstring path);
    bool IsFile(cstring path, PHYSFS_Stat& stat);

    std::string_view GetBaseDir();
    std::string_view GetRealDir(cstring path);

    uchar* ReadFileBinary(cstring filepath, u64& size);
    std::string ReadFileText(cstring filepath);
}

#endif // CORE_FILE_FILESYSTEM_H
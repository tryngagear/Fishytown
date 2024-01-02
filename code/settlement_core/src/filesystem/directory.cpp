#include "settlement_core/filesystem/directory.h"
#include "physfs.h"
#include "settlement_core/filesystem/vfs.h"

using namespace core;

DirectoryList::DirectoryList(char** list) : list(list)
{
    count = 0;
    while(list[count] != nullptr) {
        ++count;
    }
}

DirectoryList::~DirectoryList()
{
    PHYSFS_freeList(list);
}

DirectoryList core::GetDirectoryFileList(cstring directory)
{
    PHYSFS_Stat stat;
    if(!IsDirectory(directory, stat)) {
        LogError("%s is not a directory", directory);
        return DirectoryList(nullptr);
    }

    auto files = PHYSFS_enumerateFiles(directory);
    if(!files) {
        LogError("Failed to enumerate files in %s: %s", directory, PHYSFS_getLastError());
        return DirectoryList(nullptr);
    }

    return DirectoryList(files); 
}

#ifndef CORE_FILESYSTEM_H
#define CORE_FILESYSTEM_H

#include "settlement_core/types.h"

namespace core
{
    //
    // Filesystem
    //

    bool InitializePhysFS();
    bool TerminatePhysFS();

    bool Mount(cstring path, cstring mountPoint);
    bool Unmount(cstring path);

    bool Exists(cstring filepath);


    //
    // Watcher
    //


}

#endif // CORE_FILESYSTEM_H
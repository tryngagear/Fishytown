#ifndef CORE_FILE_FILESYSTEM_H
#define CORE_FILE_FILESYSTEM_H

#include <vector>
#include <string_view>
#include <string>

#include "settlement_core/types.h"
#include "settlement_core/logger.h"

/*
/ PHYSFS wrapper functions
/ This shouldnt depend on any other filesystem code
*/

// PHYSFS forward declaration
struct PHYSFS_Stat;

namespace core
{
    /**
     * @brief Initializes the PhysFS library
     * @return true if successful
     */
    bool InitializePhysFS();

    /**
     * @brief Terminates the PhysFS library
     * @return true if successful
     */
    bool TerminatePhysFS();

    /**
     * @brief Mounts a new archive to the virtual file system.
     * @param path The path to the archive that should be mounted.
     * @param mountPoint The location in the virtual file system where the archive should be mounted.
     * @return true if the archive was successfully mounted, false otherwise.
     */
    bool Mount(cstring path, cstring mountPoint);

    /**
     * @brief Unmounts an archive from the virtual file system.
     * @param path The path to the archive that should be unmounted.
     * @return true if the archive was successfully unmounted, false otherwise.
     */
    bool Unmount(cstring path);

    /**
     * @brief Checks if a file or directory exists at the given path in the virtual file system.
     * @param path The path to the file or directory.
     * @return true if the file or directory exists, false otherwise.
     */
    bool Exists(cstring path);

    /**
     * @brief Checks if a directory exists at the given path in the virtual file system.
     * @param path The path to the directory.
     * @return true if the directory exists, false otherwise.
     */
    bool IsDirectory(cstring path);

    /**
     * @brief Checks if a directory exists at the given path in the virtual file system and provides additional information.
     * @param path The path to the directory.
     * @param stat A reference to a PHYSFS_Stat object that will be filled with information about the directory.
     * @return true if the directory exists, false otherwise.
     */
    bool IsDirectory(cstring path, PHYSFS_Stat& stat);

    /**
     * @brief Checks if a file exists at the given path in the virtual file system.
     * @param path The path to the file.
     * @return true if the file exists, false otherwise.
     */
    bool IsFile(cstring path);

    /**
     * @brief Checks if a file exists at the given path in the virtual file system and provides additional information.
     * @param path The path to the file.
     * @param stat A reference to a PHYSFS_Stat object that will be filled with information about the file.
     * @return true if the file exists, false otherwise.
     */
    bool IsFile(cstring path, PHYSFS_Stat& stat);

    /**
     * @brief Returns the base directory of the virtual file system.
     * @return A cstring representing the base directory.
     */
    cstring GetBaseDir();

    /**
     * @brief Returns the real directory of a file or directory in the virtual file system.
     * @param path The path to the file or directory.
     * @return A cstring representing the real directory.
     */
    cstring GetRealDir(cstring path);
}

#endif // CORE_FILE_FILESYSTEM_H
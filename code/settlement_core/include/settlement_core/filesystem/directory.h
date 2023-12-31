#ifndef CORE_FILE_DIRECTORY_H
#define CORE_FILE_DIRECTORY_H

#include <string_view>

#include "settlement_core/types.h"
#include "settlement_core/logger.h"

namespace core
{
    /**
     * @brief A RAII wrapper around a PHYSFS list
     */
    class DirectoryList
    {
        char** list;
        u32 count;

        public:
            DirectoryList(char** list);
            ~DirectoryList();

            char** GetList() { return list; }
            u32 GetCount() const { return count; }

            std::string_view operator[] (u32 index) const 
            { 
                if(index >= count) {
                    LogError("DirectoryList index out of bounds: %d", index);
                    return nullptr;
                }

                return list[index];
            }
    };

    /**
     * @brief Gets a list of files and directories in the given directory
     * @param directory The directory paht in the virtual file system
     * @return A DirectoryList object
     */
    DirectoryList GetDirectoryFileList(cstring directory);
}

#endif // CORE_FILE_DIRECTORY_H

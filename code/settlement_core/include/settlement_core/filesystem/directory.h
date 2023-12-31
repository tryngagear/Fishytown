#ifndef CORE_FILE_DIRECTORY_H
#define CORE_FILE_DIRECTORY_H

#include <string_view>

#include "settlement_core/types.h"
#include "settlement_core/logger.h"

namespace core
{
    // RAII wrapper for physfs char** directory list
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

    class Directory
    {
        public:
            Directory(cstring path);
            ~Directory();

            DirectoryList GetFileList() const;
    };

    DirectoryList GetDirectoryFileList(cstring directory);
}

#endif // CORE_FILE_DIRECTORY_H

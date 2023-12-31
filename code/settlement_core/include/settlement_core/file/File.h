#ifndef CORE_FILE_FILE_H
#define CORE_FILE_FILE_H

#include <string>
#include <string_view>

#include "settlement_core/types.h"

namespace core
{
    class File
    {
        std::string filepath;
        uchar* data;
        u64 size;

        bool valid = false;

        public:
            File(cstring filepath);
            File(cstring filepath, uchar* data, u32 size);
            ~File();

        uchar* Read(u32& size, bool forceReload = false);
        std::string ReadText(bool forceReload = false);

        std::string_view GetFilepath() const { return filepath; }
        u64 GetSize() const { return size; }
        bool IsValid() const { return valid; }
    };
}

#endif // CORE_FILE_FILE_H

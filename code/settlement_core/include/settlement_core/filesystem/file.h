#ifndef CORE_FILE_FILE_H
#define CORE_FILE_FILE_H

#include <string>
#include <string_view>
#include <memory>
#include <optional>

#include "settlement_core/types.h"

namespace core
{
    class File
    {
        struct FileData
        {
            uchar* data;
            s64 size;
        };

        std::unique_ptr<FileData> fileData;

        public:
            File() = default;
            File(uchar* data, s64 size);

            File(const File& other) = delete;
            File& operator=(const File& other) = delete;

            File(File&& other) noexcept;
            File& operator=(File&& other) noexcept
            {
                fileData = std::move(other.fileData);
                return *this;
            }

            ~File();

        u64 GetSize() const { return fileData->size; }
        bool IsEmpty() const { return fileData->size == 0; }
        bool IsValid() const { return fileData->data != nullptr; }

        const uchar* GetData() const { return fileData->data; }
        const char* GetString() const { return reinterpret_cast<const char*>(fileData->data); }
    };

    std::optional<File> ReadFile(cstring filepath);
}

#endif // CORE_FILE_FILE_H

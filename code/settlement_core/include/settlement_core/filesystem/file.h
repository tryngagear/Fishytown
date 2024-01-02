#ifndef CORE_FILE_FILE_H
#define CORE_FILE_FILE_H

#include <string>
#include <string_view>
#include <memory>
#include <optional>

#include "settlement_core/types.h"

namespace core
{
    /**
     * @brief File is a thin wrapper around a file loaded from the virtual file system.
     */
    class File
    {
        struct FileData
        {
            uchar* data;
            s64 size;
        };

        FileData fileData;

        public:
            File() = default;
            File(uchar* data, s64 size);

            File(const File& other) = delete;
            File& operator=(const File& other) = delete;

            File(File&& other) noexcept;
            File& operator=(File other) noexcept
            {
                std::swap(fileData, other.fileData);
                return *this;
            }

            ~File();

        u64 GetSize() const { return fileData.size; }
        bool IsEmpty() const { return fileData.size <= 0; }
        bool IsValid() const { return fileData.data != nullptr; }

        const uchar* GetData() const { return fileData.data; }
        std::string_view GetString() const;
    };

    /**
     * @brief Reads a file from the virtual file system
     * @param filepath The path to the file
     * @return An optional File object
     */
    std::optional<File> ReadFile(cstring filepath);
}

#endif // CORE_FILE_FILE_H

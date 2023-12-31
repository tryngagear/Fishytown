#include "settlement_core/filesystem/file.h"
#include "physfs.h"
#include "settlement_core/logger.h"
#include "settlement_core/filesystem/vfs.h"

using namespace core;

File::File(uchar* data, s64 size)
{
    fileData.data = data;
    fileData.size = size;
}

File::~File()
{
    if(fileData.data) {
        delete[] fileData.data;
    }

    fileData.data = nullptr;
    fileData.size = 0;
}

File::File(File&& other) noexcept
{
    fileData = std::exchange(other.fileData, {});
}

std::string_view File::GetString() const
{
    std::string_view view(reinterpret_cast<cstring>(fileData.data), fileData.size);
    return view;
}

std::optional<File> core::ReadFile(cstring filepath)
{
    if(!IsFile(filepath)) {
        LogError("%s is not a file", filepath);
        return std::nullopt;
    }

    PHYSFS_File* file = PHYSFS_openRead(filepath);
    if(!file) {
        LogError("Failed to open %s for reading: %s", filepath, PHYSFS_getLastError());
        return std::nullopt;
    }

    auto size = PHYSFS_fileLength(file);
    uchar* buffer = new uchar[size];

    auto read = PHYSFS_readBytes(file, buffer, size);
    PHYSFS_close(file);

    if(read <= -1) {
        LogError("Failed to read %s: %s", filepath, PHYSFS_getLastError());
        delete[] buffer;
        return std::nullopt;
    }
    else if(read < size) {
        LogWarn("Read %d bytes from %s, expected %d", read, filepath, size);
        LogDebug("Last error: %s", PHYSFS_getLastError());
    }

    return File(buffer, size);
}

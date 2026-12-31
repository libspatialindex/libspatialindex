#include "NativeTestSupport.h"

#include <cstdio>
#include <sys/stat.h>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace {

#ifdef _WIN32
std::wstring widen(const std::string& utf8) {
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &out[0], n);
    out.resize(static_cast<size_t>(n - 1));
    return out;
}
#endif

// Checks for and removes a file by its UTF-8 name, independently of the
// library, so that a file created under a mis-encoded name is not found.
bool utf8FileExists(const std::string& name) {
#ifdef _WIN32
    struct _stat64 st;
    return _wstat64(widen(name).c_str(), &st) == 0;
#else
    struct stat st;
    return stat(name.c_str(), &st) == 0;
#endif
}

void removeUtf8File(const std::string& name) {
#ifdef _WIN32
    _wremove(widen(name).c_str());
#else
    std::remove(name.c_str());
#endif
}

} // namespace

TEST(DiskStorageManagerTest, UsesUtf8FileNames) {
    // "Воздух" (Cyrillic) encoded as UTF-8: not representable in most
    // Windows ANSI code pages.
    std::string baseName("sidx_test_\xD0\x92\xD0\xBE\xD0\xB7\xD0\xB4\xD1\x83\xD1\x85");
    const std::string indexFile = baseName + ".idx";
    const std::string dataFile = baseName + ".dat";
    removeUtf8File(indexFile);
    removeUtf8File(dataFile);

    const sidx_test::Rect rect(1.0, 2.0, 3.0, 4.0);
    SpatialIndex::id_type indexIdentifier;
    {
        std::unique_ptr<SpatialIndex::IStorageManager> storage(
            SpatialIndex::StorageManager::createNewDiskStorageManager(baseName, 4096));
        std::unique_ptr<SpatialIndex::ISpatialIndex> tree(
            SpatialIndex::RTree::createNewRTree(
                *storage, 0.7, 10, 10, 2, SpatialIndex::RTree::RV_RSTAR, indexIdentifier));
        sidx_test::insertRect(*tree, 42, rect);
    }

    EXPECT_TRUE(utf8FileExists(indexFile));
    EXPECT_TRUE(utf8FileExists(dataFile));

    {
        std::unique_ptr<SpatialIndex::IStorageManager> storage(
            SpatialIndex::StorageManager::loadDiskStorageManager(baseName));
        std::unique_ptr<SpatialIndex::ISpatialIndex> tree(
            SpatialIndex::RTree::loadRTree(*storage, indexIdentifier));
        sidx_test::IdVisitor visitor;
        SpatialIndex::Region query = sidx_test::regionFromRect(rect);
        tree->intersectsWithQuery(query, visitor);
        ASSERT_EQ(1u, visitor.ids.size());
        EXPECT_EQ(42, visitor.ids.front());
    }

    removeUtf8File(indexFile);
    removeUtf8File(dataFile);
}

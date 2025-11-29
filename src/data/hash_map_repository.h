#pragma once

#include "models.h"
#include <filesystem>

namespace fs = std::filesystem;

// Interface for hash map repository
class IHashMapRepository {
public:
    virtual ~IHashMapRepository() = default;
    virtual ContentHashMap Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const ContentHashMap& map) = 0;
};

// JSON-based hash map repository
class HashMapRepository : public IHashMapRepository {
public:
    ContentHashMap Load(const fs::path& file) override;
    void Save(const fs::path& file, const ContentHashMap& map) override;
};

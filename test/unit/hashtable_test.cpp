#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "hashtable.h"

namespace {

struct Entry {
    HNode node;
    std::string key;
};

bool entry_eq(HNode *lhs, HNode *rhs) {
    auto *le = reinterpret_cast<Entry *>(
        reinterpret_cast<char *>(lhs) - offsetof(Entry, node));
    auto *re = reinterpret_cast<Entry *>(
        reinterpret_cast<char *>(rhs) - offsetof(Entry, node));
    return le->key == re->key;
}

Entry make_entry(const std::string &key, uint64_t hcode) {
    Entry e;
    e.key = key;
    e.node.hcode = hcode;
    e.node.next = nullptr;
    return e;
}

Entry lookup_key(const std::string &key, uint64_t hcode) {
    return make_entry(key, hcode);
}

}  // namespace

class HMapTest : public ::testing::Test {
protected:
    void TearDown() override {
        hm_clear(&map);
    }

    HMap map{};
};

TEST_F(HMapTest, EmptyLookupReturnsNull) {
    Entry key = lookup_key("missing", 1);
    EXPECT_EQ(hm_lookup(&map, &key.node, entry_eq), nullptr);
    EXPECT_EQ(hm_size(&map), 0u);
}

TEST_F(HMapTest, InsertAndLookup) {
    Entry a = make_entry("a", 10);
    hm_insert(&map, &a.node);

    Entry key = lookup_key("a", 10);
    HNode *found = hm_lookup(&map, &key.node, entry_eq);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found, &a.node);
    EXPECT_EQ(hm_size(&map), 1u);
}

TEST_F(HMapTest, LookupDistinguishesKeysWithSameHash) {
    // Same hcode forces a collision chain; equality still uses the key string.
    Entry a = make_entry("alpha", 42);
    Entry b = make_entry("beta", 42);
    hm_insert(&map, &a.node);
    hm_insert(&map, &b.node);

    Entry key_a = lookup_key("alpha", 42);
    Entry key_b = lookup_key("beta", 42);
    EXPECT_EQ(hm_lookup(&map, &key_a.node, entry_eq), &a.node);
    EXPECT_EQ(hm_lookup(&map, &key_b.node, entry_eq), &b.node);
    EXPECT_EQ(hm_size(&map), 2u);
}

TEST_F(HMapTest, DeleteRemovesKey) {
    Entry a = make_entry("a", 7);
    hm_insert(&map, &a.node);

    Entry key = lookup_key("a", 7);
    HNode *removed = hm_delete(&map, &key.node, entry_eq);
    EXPECT_EQ(removed, &a.node);
    EXPECT_EQ(hm_lookup(&map, &key.node, entry_eq), nullptr);
    EXPECT_EQ(hm_size(&map), 0u);
}

TEST_F(HMapTest, DeleteMissingReturnsNull) {
    Entry key = lookup_key("nope", 3);
    EXPECT_EQ(hm_delete(&map, &key.node, entry_eq), nullptr);
}

TEST_F(HMapTest, ForeachVisitsAllKeys) {
    Entry a = make_entry("a", 1);
    Entry b = make_entry("b", 2);
    Entry c = make_entry("c", 3);
    hm_insert(&map, &a.node);
    hm_insert(&map, &b.node);
    hm_insert(&map, &c.node);

    std::vector<std::string> seen;
    hm_foreach(
        &map,
        [](HNode *node, void *arg) {
            auto *out = static_cast<std::vector<std::string> *>(arg);
            auto *ent = reinterpret_cast<Entry *>(
                reinterpret_cast<char *>(node) - offsetof(Entry, node));
            out->push_back(ent->key);
            return true;
        },
        &seen);

    ASSERT_EQ(seen.size(), 3u);
    EXPECT_NE(std::find(seen.begin(), seen.end(), "a"), seen.end());
    EXPECT_NE(std::find(seen.begin(), seen.end(), "b"), seen.end());
    EXPECT_NE(std::find(seen.begin(), seen.end(), "c"), seen.end());
}

TEST_F(HMapTest, RehashKeepsEntriesFindable) {
    // Initial table size is 4, load factor 8 => rehash triggers at 32 inserts.
    constexpr size_t n = 40;
    std::vector<Entry> entries;
    entries.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        entries.push_back(make_entry("k" + std::to_string(i), i * 2654435761ull));
        hm_insert(&map, &entries.back().node);
    }

    EXPECT_EQ(hm_size(&map), n);
    for (size_t i = 0; i < n; ++i) {
        Entry key = lookup_key(entries[i].key, entries[i].node.hcode);
        HNode *found = hm_lookup(&map, &key.node, entry_eq);
        ASSERT_NE(found, nullptr) << "missing key " << entries[i].key;
        EXPECT_EQ(found, &entries[i].node);
    }
}

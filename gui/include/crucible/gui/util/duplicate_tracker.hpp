#pragma once

#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace crucible
{

template<typename Key, typename Value>
class DuplicateTracker
{
public:
    struct Change
    {
        std::vector<Key> new_unique;
        std::vector<Key> new_duplicates;
    };

private:
    std::unordered_map<Key, Value> map_;
    std::unordered_map<Value, std::unordered_set<Key>> lut_;

public:
    Change check(Key key, Value value)
    {
        Change change{};
        if (auto it = map_.find(key); it != map_.end())
        {
            if (it->second == value)
                return change;

            removeFromDuplicates(change, key, it->second);
            it->second = std::move(value);
            addToDuplicates(change, lut_[it->second], key);
            return change;
        }
        else
        {
            addToDuplicates(change, lut_[value], key);
            map_.emplace(std::move(key), std::move(value));
            return change;
        }
    }

    Change remove(const Key& key)
    {
        auto it = map_.find(key);
        if (it == map_.end())
            return {};

        Change change{};
        removeFromDuplicates(change, key, it->second);
        map_.erase(it);
        return change;
    }

    void clear()
    {
        map_.clear();
        lut_.clear();
    }

private:
    void addToDuplicates(Change& change, std::unordered_set<Key>& duplicates, const Key& key)
    {
        if (duplicates.size() == 1)
        {
            change.new_duplicates.push_back(key);
            change.new_duplicates.push_back(*duplicates.begin());
        }
        else if (duplicates.size() > 1)
            change.new_duplicates.push_back(key);
        else
            change.new_unique.push_back(key);

        duplicates.insert(key);
    }
    
    void removeFromDuplicates(Change& change, const Key& key, const Value& value)
    {
        auto it = lut_.find(value);
        if (it == lut_.end())
            return;

        auto& duplicates = it->second;
        duplicates.erase(key);
        if (duplicates.empty())
            lut_.erase(it);
        else if (duplicates.size() == 1)
            change.new_unique.push_back(*duplicates.begin());
    }
};

} // crucible

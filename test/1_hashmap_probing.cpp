#include <cmath>
#include <vector>
#include <cstddef>
#include <utility>
#include <optional>

template <class Key, class Value, class Hash = std::hash<Key>>
class HashMap {
private:
    enum class State {EMPTY, OCCUPIED, DELETED};

    struct Slot {
        Key key{};
        Value val{};
        State state = State::EMPTY;
    };

    std::vector<Slot> table_;
    std::size_t size_ = 0;
    std::size_t deleted_ = 0;
    Hash hasher_{};

    static constexpr double kMaxLoadFactor = 0.7;

    std::size_t probe_index(const Key& key, std::size_t step, std::size_t cap) const {
        return (hasher_(key) + step) % cap;
    }

    void rehash(std::size_t new_cap) {
        std::vector<Slot> old_table = std::move(table_);
        table_.assign(new_cap, Slot{});
        size_ = 0;
        deleted_ = 0;

        for (auto& v : old_table) {
            if (v.state == State::OCCUPIED) {
                insert(std::move(v.key), std::move(v.value));
            }
        }
    }

public:
    explicit HashMap(std::size_t init_cap = 16)
        : table_(init_cap) {}

    bool insert(Key key, Value val) {
        if (static_cast<double>(size_ + deleted_ + 1) / table_.size() > kMaxLoadFactor) {
            rehash(table_.size() * 2);
        }

        std::optional<std::size_t> first_deleted;

        for (std::size_t step = 0; step < table_.size(); ++step) {
            std::size_t idx = probe_index(key, step, table_.size());
            Slot& slot = table_[idx];

            if (slot.state == State::EMPTY) {
                std::size_t target = first_deleted.value_or(idx);
                if (table_[target].state == State::DELETED) {
                    --deleted_;
                }
                table_[target].key = std::move(key);
                table_[target].val = std::move(val);
                table_[target].state = State::OCCUPIED;
                ++size_;
                return true;
            }

            if (slot.state == State::DELETED) {
                if (!first_deleted.has_value()) {
                    first_deleted = idx;
                }
            } else if (slot.key == key) {
                slot.val = std::move(val);
                return false;
            }
        }

        return false;
    }

    Value* find(const Key& key) {
        for (std::size_t step = 0; step < table_.size(); ++step) {
            std::size_t idx = probe_index(key, step, table_.size());
            Slot& slot = table_[idx];
            
            if (slot.state == State::EMPTY) {
                return nullptr;
            }

            if (slot.state == State::OCCUPIED && slot.key == key) {
                return &slot.val;
            }
        }

        return nullptr;
    }

    bool erase(const Key& key) {
        for (std::size_t step = 0; step < table_.size(); ++step) {
            std::size_t idx = probe_index(key, step, table_.size());
            Slot& slot = table_[idx];

            if (slot.state == State::EMPTY) {
                return false;
            }

            if (slot.state == State::OCCUPIED && slot.key == key) {
                slot.state = State::DELETED;
                slot.val = Value{};
                slot.key = Key{};
                --size_;
                ++deleted_;
                return true;
            }
        }

        return false;
    }

    std::size_t size() const noexcept { return size_; }
};
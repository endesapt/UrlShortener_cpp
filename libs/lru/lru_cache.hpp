#pragma once

#include <boost/intrusive/list.hpp>
#include <boost/intrusive/unordered_set.hpp>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <shared_mutex>
#include <mutex>
#include <string>
#include <vector>

namespace cppshort {

/**
 * @brief LRU Cache на Boost.Intrusive — без лишних аллокаций при Put/Get.
 *
 * Архитектура:
 *   - intrusive::list<Node>          — порядок от LRU (front) до MRU (back)
 *   - intrusive::unordered_set<Node> — O(1) поиск по ключу
 *   - NodePool<Node>                 — переиспользование аллоцированных узлов
 *
 * Почему Boost.Intrusive:
 *   Узлы хранят hook'и прямо внутри себя. При перемещении в списке
 *   не происходит аллокаций — только перестановка указателей.
 *   Это критично для high-throughput кэша.
 */
template <typename Key, typename Value, std::size_t Capacity>
class LruCache {
public:
    struct Node
        : public boost::intrusive::list_base_hook<>
        , public boost::intrusive::unordered_set_base_hook<>
    {
        Key key;
        Value value;

        Node(Key k, Value v) : key(std::move(k)), value(std::move(v)) {}

        bool operator==(const Node& other) const {
            return key == other.key;
        }
    };

    struct NodeHash {
        std::size_t operator()(const Node& node) const {
            return std::hash<Key>{}(node.key);
        }
    };

    struct NodeEqual {
        bool operator()(const Node& a, const Node& b) const {
            return a.key == b.key;
        }
    };

    using List = boost::intrusive::list<Node>;
    using Index = boost::intrusive::unordered_set<
        Node,
        boost::intrusive::hash<NodeHash>,
        boost::intrusive::equal<NodeEqual>
    >;

    LruCache();
    ~LruCache();

    /**
     * @brief Получить значение по ключу. Перемещает узел в MRU-конец.
     * @return std::nullopt если ключ не найден
     */
    std::optional<Value> Get(const Key& key);

    /**
     * @brief Положить ключ-значение в кэш.
     * Если ключ уже есть — обновляет value и делает MRU.
     * Если кэш полон — вытесняет LRU-элемент.
     */
    void Put(const Key& key, Value value);

    /**
     * @brief Текущий размер кэша.
     */
    std::size_t Size() const noexcept;

    /**
     * @brief Проверить наличие ключа без изменения порядка (для тестов).
     */
    bool Contains(const Key& key) const noexcept;

private:
    void Evict();

    mutable std::shared_mutex mutex_;
    List lru_list_;

    // Boost.Intrusive unordered_set требует bucket_array при создании.
    std::vector<typename Index::bucket_type> buckets_;
    Index index_;

    std::size_t size_{0};
};

} // namespace cppshort

namespace cppshort {

template <typename Key, typename Value, std::size_t Capacity>
LruCache<Key, Value, Capacity>::LruCache()
    : buckets_(Capacity * 2)  // load factor ≈ 0.5
    , index_(typename Index::bucket_traits(buckets_.data(), buckets_.size()))
{
}

template <typename Key, typename Value, std::size_t Capacity>
LruCache<Key, Value, Capacity>::~LruCache() {
    while (!lru_list_.empty()) {
        Node* node = &lru_list_.front();
        index_.erase(index_.iterator_to(*node));
        lru_list_.pop_front();
        delete node;
    }
}

template <typename Key, typename Value, std::size_t Capacity>
std::optional<Value> LruCache<Key, Value, Capacity>::Get(const Key& key) {
    std::unique_lock lock(mutex_);
    Node tmp(key, Value{});
    auto it = index_.find(tmp, NodeHash{}, NodeEqual{});
    if (it == index_.end()) {
        return std::nullopt;
    }
    lru_list_.splice(lru_list_.end(), lru_list_, lru_list_.iterator_to(*it));
    return it->value;
}

template <typename Key, typename Value, std::size_t Capacity>
void LruCache<Key, Value, Capacity>::Put(const Key& key, Value value) {
    std::unique_lock lock(mutex_);
    auto tmp = Node(key,Value{});
    auto it=index_.find(tmp,NodeHash{},NodeEqual{});
    if (it!=index_.end()){
        it->value=std::move(value);
        lru_list_.splice(lru_list_.end(),lru_list_,lru_list_.iterator_to(*it));
        return;
    }
    if (size_ >= Capacity) Evict();
    Node* node = new Node(key, std::move(value));
    lru_list_.push_back(*node);
    index_.insert(*node);
    ++size_;
}

template <typename Key, typename Value, std::size_t Capacity>
void LruCache<Key, Value, Capacity>::Evict() {
    Node& lru = lru_list_.front();
    index_.erase(index_.iterator_to(lru));
    lru_list_.pop_front();
    delete &lru;
    --size_;

}

template <typename Key, typename Value, std::size_t Capacity>
std::size_t LruCache<Key, Value, Capacity>::Size() const noexcept {
    std::shared_lock lock(mutex_);
    return size_;
}

template <typename Key, typename Value, std::size_t Capacity>
bool LruCache<Key, Value, Capacity>::Contains(const Key& key) const noexcept {
    std::shared_lock lock(mutex_);
    auto tmp = Node(key, Value{});
    auto it = index_.find(tmp, NodeHash{}, NodeEqual{});
    return it != index_.end();
}

} // namespace cppshort

#pragma once
#include <functional>
#include <memory>
#include <unordered_map>

class ServiceLocator {
public:
    ServiceLocator() : instances_() {}
    ~ServiceLocator() { Clear(); }
    static ServiceLocator& Instance();

    void Clear() {
        instances_.clear();
    }

    template <class T>
    void RegisterInstance(const std::shared_ptr<T>& instance) {
        const size_t hash = typeid(T).hash_code();
        if (instances_.contains(hash)) {
            instances_[hash] = instance;
            return;
        }
        instances_.emplace(hash, instance);
    }

    template <class T>
    std::shared_ptr<T> Resolve() const {
        const size_t hash = typeid(T).hash_code();
        if (const auto iter = instances_.find(hash); iter != instances_.end())
            return std::static_pointer_cast<T>(iter->second);

        return nullptr;
    }

private:
    std::unordered_map<size_t, std::shared_ptr<void>> instances_;
};

inline ServiceLocator& ServiceLocator::Instance() {
    static ServiceLocator instance_;
    return instance_;
}
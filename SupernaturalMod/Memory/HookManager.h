#pragma once
#include <memory>
#include <unordered_map>
#include <mutex>
#include <polyhook2/IHook.hpp>
#include <polyhook2/Detour/x64Detour.hpp>
#include <polyhook2/Virtuals/VFuncSwapHook.hpp>
#include <polyhook2/PE/IatHook.hpp>
#include <polyhook2/PE/EatHook.hpp>

class HookManager {
public:
    enum class HookType {
        DETOUR,
        VTABLE,
        IAT,
        EAT
    };

    struct HookResult {
        bool success;
        uint64_t originalAddress;
    };

private:
    struct HookData {
        std::unique_ptr<PLH::IHook> hook;
        uint64_t originalAddress;
        HookType type;

        std::unordered_map<uint16_t, uint64_t> vtableOriginals;
    };

    std::unordered_map<std::string, HookData> m_hooks;
    mutable std::mutex m_mutex;

public:
    ~HookManager() {
        RemoveAllHooks();
    }

    HookResult CreateDetour(const std::string& hookName, uint64_t targetFunc, uint64_t hookFunc) {
        std::lock_guard<std::mutex> lock(m_mutex);

        if (m_hooks.find(hookName) != m_hooks.end()) {
            return { false, 0 };
        }

        auto detour = std::make_unique<PLH::x64Detour>(targetFunc, hookFunc, &m_hooks[hookName].originalAddress);
        if (!detour->hook()) {
            return { false, 0 };
        }

        m_hooks[hookName] = { std::move(detour), m_hooks[hookName].originalAddress, HookType::DETOUR };
        return { true, m_hooks[hookName].originalAddress };
    }

    bool RemoveHook(const std::string& hookName) {
        std::lock_guard<std::mutex> lock(m_mutex);

        auto it = m_hooks.find(hookName);
        if (it == m_hooks.end()) {
            return false;
        }

        it->second.hook->unHook();
        m_hooks.erase(it);
        return true;
    }

    void RemoveAllHooks() {
        std::lock_guard<std::mutex> lock(m_mutex);

        for (auto& [name, data] : m_hooks) {
            data.hook->unHook();
        }
        m_hooks.clear();
    }

    template <typename T>
    T GetOriginal(const std::string& hookName) {
        std::lock_guard<std::mutex> lock(m_mutex);

        auto it = m_hooks.find(hookName);
        if (it == m_hooks.end() || it->second.originalAddress == 0) {
            return reinterpret_cast<T>(nullptr);
        }
        return reinterpret_cast<T>(it->second.originalAddress);
    }

    uint64_t GetOriginal(const std::string& hookName) {
        std::lock_guard<std::mutex> lock(m_mutex);

        auto it = m_hooks.find(hookName);
        if (it == m_hooks.end() || it->second.originalAddress == 0) {
            return 0;
        }
        return it->second.originalAddress;
    }

    bool HasHook(const std::string& hookName) const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_hooks.find(hookName) != m_hooks.end();
    }
};
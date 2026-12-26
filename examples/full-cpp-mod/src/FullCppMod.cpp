#include "ExampleConfig.hpp"

#include <mutex>
#include <optional>
#include <string>
#include <string_view>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace {

using fullcppmod::ExampleConfig;

constexpr std::string_view kModuleId = "levi_optimizer.main";

std::string boolValue(bool value) {
    return value ? "true" : "false";
}

bool parseBool(std::string_view value, bool fallback) {
    if (value == "true" || value == "1" || value == "on") return true;
    if (value == "false" || value == "0" || value == "off") return false;
    return fallback;
}

class FullCppMod {
public:
    static FullCppMod& instance() {
        static FullCppMod mod;
        return mod;
    }

    FullCppMod()
        : mSelf(*ll::mod::NativeMod::current()) {}

    bool load() {
        std::lock_guard lock(mConfigMutex);

        mConfigFile.emplace();

        if (!mConfigFile->load()) {
            mSelf.getLogger().error("Failed to load config");
            mConfigFile.reset();
            return false;
        }

        mConfigFile->value().version = 1;

        if (!mConfigFile->save()) {
            mSelf.getLogger().error("Failed to save config");
            mConfigFile.reset();
            return false;
        }

        return true;
    }

    bool enable() {
        ExampleConfig config;

        {
            std::lock_guard lock(mConfigMutex);
            if (!mConfigFile) return false;
            config = mConfigFile->value();
        }

        const bool registered =
            pl::modmenu::ModuleBuilder(
                std::string(kModuleId), "Levi Optimizer")
                .modId(mSelf.getId())
                .description("Minecraft performance optimizations.")
                .defaultEnabled(true)
                .onToggle(onModuleToggle)
                .config(
                    "entityOptimizer",
                    "Entity Optimizer",
                    pl::modmenu::ConfigType::Toggle,
                    boolValue(config.entityOptimizer))
                .config(
                    "worldOptimizer",
                    "World Optimizer",
                    pl::modmenu::ConfigType::Toggle,
                    boolValue(config.worldOptimizer))
                .config(
                    "smartVisibilityOptimizer",
                    "Smart Visibility Optimizer",
                    pl::modmenu::ConfigType::Toggle,
                    boolValue(config.smartVisibilityOptimizer))
                .onConfigChanged(onConfigChanged)
                .registerModule();

        if (!registered) {
            mSelf.getLogger().error("Failed to register Levi Optimizer menu");
            return false;
        }

        mSelf.getLogger().info("Levi Optimizer menu registered");
        return true;
    }

    bool disable() {
        pl::modmenu::unregisterModule(kModuleId);
        return true;
    }

    bool unload() {
        pl::modmenu::unregisterModule(kModuleId);

        std::lock_guard lock(mConfigMutex);

        if (mConfigFile) {
            mConfigFile->save();
            mConfigFile.reset();
        }

        return true;
    }

private:
    ll::mod::NativeMod& mSelf;
    std::mutex mConfigMutex;
    std::optional<pl::config::ConfigFile<ExampleConfig>> mConfigFile;

    static void onModuleToggle(
        std::string_view moduleId,
        bool enabled
    ) {
        if (moduleId != kModuleId) return;

        instance().mSelf.getLogger().info(
            "Levi Optimizer module {}",
            enabled ? "enabled" : "disabled"
        );
    }

    static void onConfigChanged(
        std::string_view moduleId,
        std::string_view key,
        std::string_view value
    ) {
        if (moduleId != kModuleId) return;

        instance().handleConfigChanged(key, value);
    }

    void handleConfigChanged(
        std::string_view key,
        std::string_view value
    ) {
        std::lock_guard lock(mConfigMutex);

        if (!mConfigFile) return;

        auto& config = mConfigFile->value();

        if (key == "entityOptimizer") {
            config.entityOptimizer =
                parseBool(value, config.entityOptimizer);
        } else if (key == "worldOptimizer") {
            config.worldOptimizer =
                parseBool(value, config.worldOptimizer);
        } else if (key == "smartVisibilityOptimizer") {
            config.smartVisibilityOptimizer =
                parseBool(value, config.smartVisibilityOptimizer);
        } else {
            return;
        }

        if (!mConfigFile->save()) {
            mSelf.getLogger().error("Failed to save optimizer settings");
        }
    }
};

} // namespace

PL_REGISTER_MOD(FullCppMod, FullCppMod::instance())
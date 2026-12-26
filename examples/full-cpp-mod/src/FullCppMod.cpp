#include "ExampleConfig.hpp"

#include <mutex>
#include <optional>

#include <pl/Mod.hpp>

namespace {

using fullcppmod::ExampleConfig;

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
            mSelf.getLogger().error("Failed to load Levi Optimizer config");
            mConfigFile.reset();
            return false;
        }

        // Keep the configuration version current.
        mConfigFile->value().version = 1;

        if (!mConfigFile->save()) {
            mSelf.getLogger().error("Failed to save Levi Optimizer config");
            mConfigFile.reset();
            return false;
        }

        mSelf.getLogger().info(
            "Loaded Levi Optimizer config from {}",
            mConfigFile->configPath().string()
        );

        return true;
    }

    bool enable() {
        mSelf.getLogger().info("Levi Optimizer enabled");
        return true;
    }

    bool disable() {
        mSelf.getLogger().info("Levi Optimizer disabled");
        return true;
    }

    bool unload() {
        std::lock_guard lock(mConfigMutex);

        if (mConfigFile) {
            if (!mConfigFile->save()) {
                mSelf.getLogger().warn(
                    "Failed to save Levi Optimizer config during unload"
                );
            }
            mConfigFile.reset();
        }

        mSelf.getLogger().info("Levi Optimizer unloaded");
        return true;
    }

private:
    ll::mod::NativeMod& mSelf;
    std::mutex mConfigMutex;
    std::optional<pl::config::ConfigFile<ExampleConfig>> mConfigFile;
};

} // namespace

PL_REGISTER_MOD(FullCppMod, FullCppMod::instance())
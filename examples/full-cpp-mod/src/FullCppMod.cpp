
#include "ExampleConfig.hpp"

#include <optional>
#include <string_view>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace {

using fullcppmod::ExampleConfig;

constexpr std::string_view kModuleId = "levi_optimizer.main";

class FullCppMod {
public:
    static FullCppMod& instance() {
        static FullCppMod mod;
        return mod;
    }

    FullCppMod()
        : mSelf(*ll::mod::NativeMod::current()) {
    }

    bool load() {
        mConfig.emplace();

        if (!mConfig->load()) {
            mSelf.getLogger().error(
                "Levi Optimizer: config loading failed"
            );
            return false;
        }

        mSelf.getLogger().info(
            "Levi Optimizer configuration loaded"
        );

        return true;
    }

    bool enable() {
        if (!mConfig) {
            return false;
        }

        const auto& config = mConfig->value();

        const bool registered =
            pl::modmenu::ModuleBuilder(
                std::string(kModuleId),
                "Levi Optimizer"
            )
            .modId(mSelf.getId())
            .description(
                "Performance optimization settings"
            )
            .defaultEnabled(true)

            .config(
                "entityOptimizer",
                "Entity Optimizer",
                pl::modmenu::ConfigType::Toggle,
                config.entityOptimizer ? "true" : "false"
            )

            .config(
                "worldOptimizer",
                "World Optimizer",
                pl::modmenu::ConfigType::Toggle,
                config.worldOptimizer ? "true" : "false"
            )

            .config(
                "smartVisibilityOptimizer",
                "Smart Visibility Optimizer",
                pl::modmenu::ConfigType::Toggle,
                config.smartVisibilityOptimizer ? "true" : "false"
            )

            .onConfigChanged(
                [](std::string_view moduleId,
                   std::string_view key,
                   std::string_view value) {
                    (void)moduleId;
                    instance().onConfigChanged(key, value);
                }
            )

            .registerModule();

        if (!registered) {
            mSelf.getLogger().error(
                "Levi Optimizer: module registration failed"
            );
            return false;
        }

        mSelf.getLogger().info(
            "Levi Optimizer module registered"
        );

        return true;
    }

private:
    void onConfigChanged(
        std::string_view key,
        std::string_view value
    ) {
        if (!mConfig) {
            return;
        }

        const bool enabled =
            value == "true" || value == "1";

        auto& config = mConfig->value();

        if (key == "entityOptimizer") {
            config.entityOptimizer = enabled;
        }
        else if (key == "worldOptimizer") {
            config.worldOptimizer = enabled;
        }
        else if (key == "smartVisibilityOptimizer") {
            config.smartVisibilityOptimizer = enabled;
        }
        else {
            return;
        }

        if (!mConfig->save()) {
            mSelf.getLogger().error(
                "Levi Optimizer: config save failed"
            );
        }
    }

    ll::mod::NativeMod& mSelf;
    std::optional<
        pl::config::ConfigFile<ExampleConfig>
    > mConfig;
};

}

PL_REGISTER_MOD(FullCppMod, FullCppMod::instance())


#pragma once

#include <optional>
#include <string_view>
#include <pl/Config.hpp>

namespace fullcppmod {

struct ExampleConfig {
    int version = 1;

    bool entityOptimizer = false;
    bool worldOptimizer = false;
    bool smartVisibilityOptimizer = false;
};

} // namespace fullcppmod

namespace pl::config {

template <>
struct Schema<fullcppmod::ExampleConfig> {
    static constexpr std::string_view title = "Levi Optimizer";

    static constexpr std::string_view description =
        "Performance optimization settings for Minecraft.";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version") {
            return {
                "Version",
                "Configuration version.",
                std::nullopt,
                std::nullopt,
                true
            };
        }

        if (name == "entityOptimizer") {
            return {
                "Entity Optimizer",
                "Optimize entity rendering workload.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        if (name == "worldOptimizer") {
            return {
                "World Optimizer",
                "Optimize world and chunk-related workload.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        if (name == "smartVisibilityOptimizer") {
            return {
                "Smart Visibility Optimizer",
                "Reduce unnecessary rendering of entities outside visible areas.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        return {};
    }
};

} // namespace pl::config

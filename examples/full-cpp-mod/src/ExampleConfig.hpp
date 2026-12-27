
#pragma once

#include <string_view>
#include <pl/Config.hpp>

namespace fullcppmod {

struct ExampleConfig {
    int version = 1;

    bool entityOptimizer = false;
    bool worldOptimizer = false;
    bool smartVisibilityOptimizer = false;
};

}

namespace pl::config {

template <>
struct Schema<fullcppmod::ExampleConfig> {
    static constexpr std::string_view title = "Levi Optimizer";

    static constexpr std::string_view description =
        "Minecraft performance optimization settings.";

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
                "Entity rendering optimization.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        if (name == "worldOptimizer") {
            return {
                "World Optimizer",
                "World rendering optimization.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        if (name == "smartVisibilityOptimizer") {
            return {
                "Smart Visibility Optimizer",
                "Visibility-based rendering optimization.",
                std::nullopt,
                std::nullopt,
                false
            };
        }

        return {};
    }
};

}

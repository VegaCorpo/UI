#pragma once

#include <GLFW/glfw3.h>
#include <vector>
#include "types/UICommand.hpp"
#include "types/World.hpp"
#include "types/RenderDataBuffer.hpp"

namespace ui {
    class ILayer {
        public:
            virtual ~ILayer() = default;

            // Init Methods
            virtual void init(GLFWwindow* window, const common::SpecificDataUI &dataUI) = 0;

            // Recover Worldstate Data
            virtual void updateWorldState(const common::WorldState &worldState) = 0;

            // Render ImGUI Interface
            virtual void render() = 0;

            // Shutdown / cleanup
            virtual void shutdown() = 0;

            // Get all the specificDataUI
            virtual const common::SpecificDataUI &publish() = 0;

            [[nodiscard]] virtual std::vector<common::UICommand> pollCommands() = 0;

            virtual void syncSimulation(const common::PublishedDataCore &simulation) = 0;

            virtual void updateBodies(const common::SpecificDataUI &bodies) = 0;
    };
} // namespace ui

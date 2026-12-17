#pragma once

#include "interfaces/IUIEngine.hpp"
#include "ILayer.hpp"
#include <memory>
#include <types/RenderDataBuffer.hpp>
#include "types/World.hpp"


namespace ui {

    // Core UI engine interface responsible for generating render data.
    class UIEngine : public common::IUIEngine {
        public:
            ~UIEngine() = default;

            void init(void* window, const common::SpecificDataUI &specificDataUI) override;

            // Update UI frame and convert it for the renderer
            void update(const common::WorldState &worldState) override;

            common::RenderDataBuffer getDataBuffer() override { return this->_renderBuffer; }

            void render() override;

            [[nodiscard]] std::vector<common::UICommand> pollCommands() override;

            void syncSimulation(const common::PublishedDataCore &simulation) override;

            void syncRender(const common::PublishedDataRender &render) override;

            void updateBodies(const common::SpecificDataUI &bodies) override;

        private:

            template<typename TLayer>
            void _initWithLayer(GLFWwindow* window);
            // Internal buffer containing all UI geometry and commands
            common::RenderDataBuffer _renderBuffer;

            // Layer depending on the GUI you want to use
            std::unique_ptr<ui::ILayer> _layer = nullptr;
    };

} // namespace ui

#include "UIEngine.hpp"
#include <types/World.hpp>
#include "ImGUILayer.hpp"

void ui::UIEngine::init(void* windowHandle, const common::SpecificDataUI &specificDataUI)
{
    auto* window = static_cast<GLFWwindow*>(windowHandle);
    auto layer = std::make_unique<ImGUILayer>();
    layer->init(window, specificDataUI);
    this->_layer = std::move(layer);
}

void ui::UIEngine::render()
{
    if (this->_layer) {
        this->_layer->render();
    }
}

void ui::UIEngine::update(const common::WorldState &worldState)
{
    this->_layer->updateWorldState(worldState);
}

std::vector<common::UICommand> ui::UIEngine::pollCommands()
{
    if (!this->_layer)
        return {};
    return this->_layer->pollCommands();
}

void ui::UIEngine::syncSimulation(const common::PublishedDataCore &simulation)
{
    if (this->_layer)
        this->_layer->syncSimulation(simulation);
}

void ui::UIEngine::syncRender(const common::PublishedDataRender &render)
{
    if (this->_layer)
        this->_layer->syncRender(render);
}

void ui::UIEngine::updateBodies(const common::SpecificDataUI &bodies)
{
    if (this->_layer)
        this->_layer->updateBodies(bodies);
}

#include "InfoInterfaceContent.hpp"
#include <algorithm>
#include <cstddef>
#include "TemplateContentFactory.hpp"
#include "TemplateType.hpp"
#include "imgui.h"
#include "FrameContent.hpp"

namespace {
        std::optional<size_t> findEntityIndex(const std::vector<size_t> &ids, size_t entityId) {
        auto it = std::find(ids.begin(), ids.end(), entityId);
        if (it == ids.end()) {
            return std::nullopt;
        }
        return static_cast<size_t>(std::distance(ids.begin(), it));
    }

    common::UICommand followCommandOf(size_t id) {
        return common::UICommand{common::RenderCommand{common::FollowBody{.id = id}}};
    }

}

void ui::InfoInterfaceContent::selectMenu(const std::vector<size_t> &ids, ui::worldData &data) {
    const std::string previewLabel = "Entity " + std::to_string(*this->_selectedEntityId);
    if (ImGui::BeginCombo("Entity", previewLabel.c_str())) {
        for (size_t id : ids) {
            bool isSelected = (id == *this->_selectedEntityId);
            std::string label = "Entity " + std::to_string(id);
            if (ImGui::Selectable(label.c_str(), isSelected)) {
                this->_selectedEntityId = id;
                data.commands.push_back(followCommandOf(id));
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
}

void drawEntityInfo(ui::worldData &data, const size_t entityId) {
    if (auto idx = findEntityIndex(data.specificDataUI.entitiesId, entityId); idx.has_value()) {
        ImGui::TextWrapped("Name: %s", data.specificDataUI.names[*idx].value);
        ImGui::TextWrapped("Mass: %.3f x 10^%d kg",
                    data.specificDataUI.masses[*idx].mantissa,
                    data.specificDataUI.masses[*idx].exponent);
    }

    if (auto idx = findEntityIndex(data.worldState.entitiesId, entityId); idx.has_value()) {
        const auto &pos = data.worldState.positions[*idx];
        const auto &vel = data.worldState.velocities[*idx];
        const auto &acc = data.worldState.accelerations[*idx];

        ImGui::TextWrapped("Position: (%.2f, %.2f, %.2f)", pos.x, pos.y, pos.z);
        ImGui::TextWrapped("Velocity: (%.2f, %.2f, %.2f)", vel.x, vel.y, vel.z);
        ImGui::TextWrapped("Acceleration: (%.2f, %.2f, %.2f)", acc.x, acc.y, acc.z);

        if (*idx < data.worldState.collided.size()) {
            ImGui::TextWrapped("Collided: %s", data.worldState.collided[*idx] ? "yes" : "no");
        }
    } else {
        ImGui::TextWrapped("No physics data for this entity.");
    }
}

void ui::InfoInterfaceContent::_ensureSelection(const std::vector<size_t> &ids) {
    if (this->_selectedEntityId.has_value() && std::ranges::find(ids, *this->_selectedEntityId) != ids.end())
        return;
    this->_selectedEntityId = ids.front();
}

void ui::InfoInterfaceContent::_renderFollowedBody(const worldData &data) {
    if (!data.renderState.followedBody.has_value()) {
        ImGui::TextUnformatted(FOLLOWED_NONE_LABEL);
        return;
    }
    ImGui::Text(FOLLOWED_BODY_FORMAT, *data.renderState.followedBody);
}

void ui::InfoInterfaceContent::_renderContent(worldData &data) {
    const auto &ids = data.specificDataUI.entitiesId;

    if (ids.empty()) {
        ImGui::TextWrapped("No entity available.");
        ImGui::End();
        return;
    }

    this->_ensureSelection(ids);

    this->selectMenu(ids, data);
    ui::InfoInterfaceContent::_renderFollowedBody(data);

    ImGui::Separator();

    const size_t entityId = *this->_selectedEntityId;

    drawEntityInfo(data, entityId);
}

namespace {
    struct AutoRegister {
        AutoRegister() {
            ui::registerTemplateContent(ui::templateType::INFO_INTERFACE, [] {
                return std::make_unique<ui::InfoInterfaceContent>();
            });
        }
    } autoRegister;
}
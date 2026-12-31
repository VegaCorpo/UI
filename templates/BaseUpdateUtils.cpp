#include "BaseTemplateContent.hpp"
#include <cstring>


namespace {
    std::optional<size_t> findEntityIndex(const std::vector<size_t> &ids, size_t entityId) {
        auto it = std::find(ids.begin(), ids.end(), entityId);
        if (it == ids.end()) {
            return std::nullopt;
        }
        return static_cast<size_t>(std::distance(ids.begin(), it));
    }

    template <typename V>
    bool differs(const V &a, const V &b) {
        return a.x != b.x || a.y != b.y || a.z != b.z;
    }
}

bool ui::BaseTemplateContent::_loadUpdateDraft(const worldData &data, size_t id)
{
    const auto uiIdx    = findEntityIndex(data.specificDataUI.entitiesId, id);
    const auto worldIdx = findEntityIndex(data.worldState.entitiesId, id);
    if (!uiIdx.has_value() || !worldIdx.has_value()) {
        return false;
    }

    UpdateDraft draft{};
    draft.id       = id;
    draft.name     = data.specificDataUI.names[*uiIdx];
    draft.mass     = data.specificDataUI.masses[*uiIdx];
    draft.position = data.worldState.positions[*worldIdx];
    draft.velocity = data.worldState.velocities[*worldIdx];

    this->_original = draft;
    this->_edited   = draft;
    return true;
}

std::optional<common::BodyPatch> ui::BaseTemplateContent::_buildPatch() const
{
    if (!_original.has_value() || !_edited.has_value()) {
        return std::nullopt;
    }
    const auto &o = *_original;
    const auto &e = *_edited;

    common::BodyPatch patch{};
    patch.id = e.id;
    bool changed = false;

    if (std::strcmp(e.name.value, o.name.value) != 0) {
        if (e.name.value[0] == '\0') return std::nullopt;
        patch.name = e.name;
        changed = true;
    }
    if (e.mass.mantissa != o.mass.mantissa || e.mass.exponent != o.mass.exponent) {
        if (e.mass.mantissa <= 0) return std::nullopt;
        patch.mass = e.mass;
        changed = true;
    }
    if (e.radius.value != o.radius.value) {
        if (e.radius.value <= 0) return std::nullopt;
        patch.radius = e.radius;
        changed = true;
    }
    if (differs(e.position, o.position)) { patch.position = e.position; changed = true; }
    if (differs(e.velocity, o.velocity)) { patch.velocity = e.velocity; changed = true; }

    return changed ? std::optional<common::BodyPatch>(patch) : std::nullopt;
}

// ====== Select Menu =========================

void ui::BaseTemplateContent::_selectDeleteMenu(const std::vector<size_t> &ids, ui::worldData &data) {
    if (!this->_selectedEntityId.has_value()) {
        return;
    }
    const std::string previewLabel = "Entity " + std::to_string(*this->_selectedEntityId);

    const ImGuiStyle &style = ImGui::GetStyle();
    const float available = ImGui::GetContentRegionAvail().x;

    const float minDelete = ImGui::CalcTextSize("Delete").x + style.FramePadding.x * 2.0f;
    const float deleteWidth = std::max(minDelete, available * 0.30f);

    ImGui::SetNextItemWidth(available - deleteWidth - style.ItemSpacing.x);
    if (ImGui::BeginCombo("##entity", previewLabel.c_str())) {
        for (size_t id : ids) {
            const bool isSelected = (id == *this->_selectedEntityId);
            const std::string label = "Entity " + std::to_string(id);
            if (ImGui::Selectable(label.c_str(), isSelected))
                this->_selectedEntityId = id;
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    ImGui::SameLine();
    if (ImGui::Button("Delete", ImVec2(deleteWidth, 0.0f))) {
        common::BodyRemove idToDelete {};
        idToDelete.id = this->_selectedEntityId.value();
        data.edits.emplace(idToDelete);
    }
}

void ui::BaseTemplateContent::_selectUpdateMenu(const std::vector<size_t> &ids, ui::worldData &data) {
    if (!this->_selectedEntityId.has_value()) {
        return;
    }
    const std::string previewLabel = "Entity " + std::to_string(*this->_selectedEntityId);

    if (ImGui::BeginCombo("##entity", previewLabel.c_str())) {
        for (size_t id : ids) {
            const bool isSelected = (id == *this->_selectedEntityId);
            const std::string label = "Entity " + std::to_string(id);
            if (ImGui::Selectable(label.c_str(), isSelected))
                this->_selectedEntityId = id;
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
}
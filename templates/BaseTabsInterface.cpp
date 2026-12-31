#include "BaseTemplateContent.hpp"

namespace {

    template <typename T>
    constexpr ImGuiDataType imguiDataType() {
        if constexpr (std::is_same_v<T, double>)
            return ImGuiDataType_Double;
        else if constexpr (std::is_same_v<T, float>)
            return ImGuiDataType_Float;
        else if constexpr (std::is_same_v<T, int>)
            return ImGuiDataType_S32;
        else
            static_assert(sizeof(T) == 0, "type not supported by imguiDataType");
    }

    void inputMass(common::components::Mass &mass) {
        using M = std::remove_cv_t<decltype(mass.mantissa)>;
        using E = std::remove_cv_t<decltype(mass.exponent)>;

        ImGui::PushID("Mass");
        ImGui::TextUnformatted("Mass");
        const float width = ImGui::GetContentRegionAvail().x;
        ImGui::SetNextItemWidth(width * 0.65f);
        ImGui::InputScalar("##mantissa", imguiDataType<M>(), &mass.mantissa);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputScalar("##exponent", imguiDataType<E>(), &mass.exponent);
        ImGui::PopID();
    }

    void inputRadius(common::components::Radius &radius) {
        using R = std::remove_cv_t<decltype(radius.value)>;

        ImGui::PushID("Radius");
        ImGui::TextUnformatted("Radius");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputScalar("##radius", imguiDataType<R>(), &radius.value);
        ImGui::PopID();
    }

    template <typename V>
    void inputVec3(const char *label, V &v) {
        using T = std::remove_cv_t<decltype(V::x)>;
        static_assert(sizeof(V) == 3 * sizeof(T), "V must be exactly {x, y, z}");

        ImGui::PushID(label);
        ImGui::TextUnformatted(label);
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputScalarN("##value", imguiDataType<T>(), &v.x, 3);
        ImGui::PopID();
    }

    template <typename Q>
    void inputQuat(const char *label, Q &q) {
        using T = std::remove_cv_t<decltype(Q::x)>;
        static_assert(sizeof(Q) == 4 * sizeof(T), "Q must be exactly 4 components");

        ImGui::PushID(label);
        ImGui::TextUnformatted(label);
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputScalarN("##value", imguiDataType<T>(), &q.x, 4);
        ImGui::PopID();
    }
}

void ui::BaseTemplateContent::_creationTab(worldData &data) {
    ImGui::TextUnformatted("Preset");
    for (const auto &preset : *data.presets) {
        if (ImGui::Selectable(preset.body.name.value)) {
            this->_draft = preset;
        }
    }

    if (!this->_draft.has_value())
        return;
    auto &draft = *this->_draft;

    ImGui::Separator();

    ImGui::TextUnformatted("Name");
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputText("##name", draft.body.name.value, sizeof(draft.body.name.value));

    inputMass(draft.body.mass);
    inputRadius(draft.body.radius);
    inputVec3("Position", draft.body.position);
    inputVec3("Velocity", draft.body.velocity);
    inputVec3("Acceleration", draft.body.acceleration);
    inputQuat("Orientation", draft.body.orientation);

    ImGui::Spacing();
    const bool valid = draft.body.name.value[0] != '\0'
                    && draft.body.mass.mantissa > 0
                    && draft.body.radius.value > 0;
    ImGui::BeginDisabled(!valid);
    if (ImGui::Button("Add entity", ImVec2(-FLT_MIN, 0.0f))) {
        data.edits.emplace(draft);
    }
    ImGui::EndDisabled();
}

void ui::BaseTemplateContent::_updateTab(worldData &data) {
    const auto &ids = data.specificDataUI.entitiesId;

    if (ids.empty()) {
        ImGui::TextWrapped("No entity available.");
        return;
    }

    if (!this->_selectedEntityId.has_value() ||
        std::find(ids.begin(), ids.end(), *this->_selectedEntityId) == ids.end()) {
        this->_selectedEntityId = ids.front();
    }

    this->_selectUpdateMenu(ids, data);

    ImGui::Separator();

    if (!this->_edited.has_value() || this->_edited->id != *this->_selectedEntityId) {
        if (!this->_loadUpdateDraft(data, *this->_selectedEntityId)) {
            this->_original.reset();
            this->_edited.reset();
            ImGui::TextWrapped("Data unavailable for this entity.");
            return;
        }
    }
    auto &e = *this->_edited;

    ImGui::TextUnformatted("Name");
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputText("##update_name", e.name.value, sizeof(e.name.value));

    inputMass(e.mass);
    inputRadius(e.radius);
    inputVec3("Position", e.position);
    inputVec3("Velocity", e.velocity);

    ImGui::Spacing();
    const auto patch = this->_buildPatch();
    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    const float buttonWidth = (ImGui::GetContentRegionAvail().x - spacing) * 0.5f;

    ImGui::BeginDisabled(!patch.has_value());
    if (ImGui::Button("Apply", ImVec2(buttonWidth, 0.0f))) {
        data.edits.emplace(*patch);
        this->_original = this->_edited;
    }
    ImGui::EndDisabled();

    ImGui::SameLine();
    if (ImGui::Button("Reload", ImVec2(-FLT_MIN, 0.0f))) {
        this->_loadUpdateDraft(data, *this->_selectedEntityId);
    }
}

void ui::BaseTemplateContent::_deleteTab(worldData &data) {
    const auto &ids = data.specificDataUI.entitiesId;

    if (ids.empty()) {
        ImGui::TextWrapped("No entity available.");
        return;
    }

    if (!this->_selectedEntityId.has_value() ||
        std::find(ids.begin(), ids.end(), *this->_selectedEntityId) == ids.end()) {
        this->_selectedEntityId = ids.front();
    }

    this->_selectDeleteMenu(ids, data);

    ImGui::Separator();

    const size_t entityId = *this->_selectedEntityId;
}

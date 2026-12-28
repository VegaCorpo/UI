#include "BaseTemplateContent.hpp"
#include <components/mass.hpp>
#include "FrameContent.hpp"
#include "WorldData.hpp"
#include "imgui.h"
#include <cfloat>
#include <type_traits>
#include <imgui_internal.h>
#include <types/BodyEdit.hpp>
#include <cstring>
#include <algorithm>

namespace {

bool lockButton(const char *id, bool &locked)
{
    constexpr float hoverRounding = 4.0f;
    constexpr float bodyRounding = 2.0f;
    constexpr float strokeThickness = 1.8f;

    constexpr float bodyTopRatio = 0.48f;
    constexpr float bodyBottomRatio = 0.82f;
    constexpr float bodyLeftRatio = 0.25f;
    constexpr float bodyRightRatio = 0.75f;

    constexpr float shackleRadiusRatio = 0.17f;
    constexpr float shackleCenterXRatio = 0.5f;
    constexpr float shackleLiftRatio = 0.14f;
    constexpr float shackleStartAngle = IM_PI;
    constexpr float shackleEndAngle = 2.0f * IM_PI;
    constexpr int shackleArcSegments = 12;

    const float buttonSize = ImGui::GetFrameHeight();
    const ImVec2 topLeft = ImGui::GetCursorScreenPos();
    const ImVec2 bottomRight = ImVec2(topLeft.x + buttonSize, topLeft.y + buttonSize);

    const bool clicked = ImGui::InvisibleButton(id, ImVec2(buttonSize, buttonSize));
    if (clicked) {
        locked = !locked;
    }

    ImDrawList *drawList = ImGui::GetWindowDrawList();
    if (ImGui::IsItemHovered()) {
        drawList->AddRectFilled(topLeft, bottomRight,
                                ImGui::GetColorU32(ImGuiCol_ButtonHovered), hoverRounding);
    }

    const ImU32 iconColor = ImGui::GetColorU32(ImGuiCol_Text);
    const float bodyTop = topLeft.y + bodyTopRatio * buttonSize;
    const float bodyBottom = topLeft.y + bodyBottomRatio * buttonSize;
    const float bodyLeft = topLeft.x + bodyLeftRatio * buttonSize;
    const float bodyRight = topLeft.x + bodyRightRatio * buttonSize;

    drawList->AddRectFilled(ImVec2(bodyLeft, bodyTop),
                            ImVec2(bodyRight, bodyBottom), iconColor, bodyRounding);

    const float shackleRadius = shackleRadiusRatio * buttonSize;
    const float shackleCenterX = topLeft.x + shackleCenterXRatio * buttonSize;
    const float shackleLift = locked ? 0.0f : shackleLiftRatio * buttonSize;
    const float shackleCenterY = bodyTop - shackleLift;

    drawList->PathArcTo(ImVec2(shackleCenterX, shackleCenterY), shackleRadius,
                        shackleStartAngle, shackleEndAngle, shackleArcSegments);
    drawList->PathStroke(iconColor, 0, strokeThickness);

    const float shackleLeftX = shackleCenterX - shackleRadius;
    const float shackleRightX = shackleCenterX + shackleRadius;
    drawList->AddLine(ImVec2(shackleLeftX, shackleCenterY),
                      ImVec2(shackleLeftX, bodyTop), iconColor, strokeThickness);

    if (locked) {
        drawList->AddLine(ImVec2(shackleRightX, shackleCenterY),
                          ImVec2(shackleRightX, bodyTop), iconColor, strokeThickness);
    }

    return clicked;
}

std::optional<size_t> findEntityIndex(const std::vector<size_t> &ids, size_t entityId) {
    auto it = std::find(ids.begin(), ids.end(), entityId);
    if (it == ids.end()) {
        return std::nullopt;
    }
    return static_cast<size_t>(std::distance(ids.begin(), it));
}

} // namespace

void ui::BaseTemplateContent::renderWidgets(const std::string &windowTitle,
                                const frameContent &content,
                                [[maybe_unused]] worldData &data) {
    ImGui::SetNextWindowPos(content.position, content.condition);
    ImGui::SetNextWindowSize(content.size, content.condition);
    ImGui::Begin(windowTitle.c_str(), nullptr, this->lockBtn());

    ImGuiWindow *window = ImGui::GetCurrentWindow();
    if (!window->SkipItems) {
        const ImRect titleBar = window->TitleBarRect();
        const float s = ImGui::GetFrameHeight();
        const ImVec2 savedCursor = ImGui::GetCursorScreenPos();

        ImGui::PushClipRect(titleBar.Min, titleBar.Max, false);
        ImGui::SetCursorScreenPos(ImVec2(titleBar.Max.x - s - ImGui::GetStyle().FramePadding.x,
                                         titleBar.Min.y));
        lockButton("##lock", this->_locked);
        ImGui::PopClipRect();

        ImGui::SetCursorScreenPos(savedCursor);
    }

    const ImVec2 size = ImGui::GetWindowSize();
    float scale = 1.0f;
    if (content.size.x > 0.0f && content.size.y > 0.0f) {
        scale = std::min(size.x / content.size.x, size.y / content.size.y);
    }
    scale = std::clamp(scale, 0.7f, 2.0f);
    ImGui::SetWindowFontScale(scale);

    this->_renderContent(data);

    ImGui::End();
}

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

template <typename V>
bool differs(const V &a, const V &b) {
    return a.x != b.x || a.y != b.y || a.z != b.z;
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

} // namespace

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

// ====== Tabs of the Edition Menu =========================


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

void ui::BaseTemplateContent::_renderContent(worldData &data) {
    if (ImGui::BeginTabBar("main_tabs")) {
        if (ImGui::BeginTabItem("Creation")) {
            this->_creationTab(data);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Update")) {
            this->_updateTab(data);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Delete")) {
            this->_deleteTab(data);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}
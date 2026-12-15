#include "TimeInterfaceContent.hpp"
#include "TemplateContentFactory.hpp"
#include "TemplateType.hpp"
#include "FrameContent.hpp"

void ui::TimeInterfaceContent::_renderContent(worldData &data) {
    ImGui::TextUnformatted("Time scale");
    ImGui::Separator();

    ImGui::TextDisabled("Simulated days per real second");

    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    const float inputWidth = ImGui::GetFontSize() * 5.0f;

    bool changed = false;

    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - inputWidth - spacing);
    changed |= ImGui::SliderInt("##days_slider", &this->_days, MIN_DAYS, MAX_DAYS,
                                "%d d", ImGuiSliderFlags_AlwaysClamp);

    ImGui::SameLine();
    ImGui::SetNextItemWidth(inputWidth);
    changed |= ImGui::InputInt("##days_input", &this->_days, 0, 0);

    this->_days = std::clamp(this->_days, MIN_DAYS, MAX_DAYS);

    if (changed || !this->_isInit) {
        data.specificDataUI.timeScale = this->_days * SECONDS_PER_DAY;
        this->_isInit = true;
    }

    ImGui::Spacing();
    ImGui::Text("1 second = %d day(s)", this->_days);
}

namespace {
    struct AutoRegister {
        AutoRegister() {
            ui::registerTemplateContent(ui::templateType::TIME_INTERFACE, [] {
                return std::make_unique<ui::TimeInterfaceContent>();
            });
        }
    } autoRegister;
}
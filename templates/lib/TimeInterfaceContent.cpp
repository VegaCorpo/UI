#include "TimeInterfaceContent.hpp"
#include "TemplateContentFactory.hpp"
#include "TemplateType.hpp"
#include "FrameContent.hpp"
#include <algorithm>
#include <cmath>
#include <types/SimulationCommand.hpp>
#include <utils/physicalConstants.hpp>

void ui::TimeInterfaceContent::_renderContent(worldData &data) {
    ImGui::TextUnformatted("Time scale");
    ImGui::Separator();

    ImGui::TextDisabled("Simulated days per real second");

    ui::TimeInterfaceContent::_renderTimeScale(data);
}

void ui::TimeInterfaceContent::_renderTimeScale(worldData &data) {
    int days = ui::TimeInterfaceContent::_publishedDays(data.coreState);
    const bool changed = ui::TimeInterfaceContent::_renderDaysInputs(days);

    days = std::clamp(days, MIN_DAYS, MAX_DAYS);
    if (changed)
        data.commands.emplace_back(common::SimulationCommand{
            common::SetTimeScale{.simulatedSecondsPerSecond = days * common::constants::SECONDS_PER_DAY}});

    ImGui::Spacing();
    ImGui::Text("1 second = %d day(s)", days);
}

bool ui::TimeInterfaceContent::_renderDaysInputs(int &days) {
    const float spacing = ImGui::GetStyle().ItemSpacing.x;
    const float inputWidth = ImGui::GetFontSize() * INPUT_WIDTH_IN_FONT_SIZES;

    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - inputWidth - spacing);
    bool changed = ImGui::SliderInt("##days_slider", &days, MIN_DAYS, MAX_DAYS, "%d d", ImGuiSliderFlags_AlwaysClamp);

    ImGui::SameLine();
    ImGui::SetNextItemWidth(inputWidth);
    changed |= ImGui::InputInt("##days_input", &days, 0, 0);
    return changed;
}

int ui::TimeInterfaceContent::_publishedDays(const common::PublishedDataCore &core) {
    const double days = std::clamp(core.timeScale / common::constants::SECONDS_PER_DAY, static_cast<double>(MIN_DAYS),
                                   static_cast<double>(MAX_DAYS));

    return static_cast<int>(std::lround(days));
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
#include "FrameContent.hpp"
#include "LoadInterfaceContent.hpp"
#include "TemplateContentFactory.hpp"
#include "TemplateType.hpp"

void ui::LoadInterfaceContent::_renderContent(worldData& data)
{
    ImGui::TextUnformatted("Files to import");
    ImGui::Separator();

    ImGui::Spacing();
    ImGui::TextDisabled("Test");
    ImGui::TextWrapped("orbital_simulation1.json");
    ImGui::TextWrapped("orbital_simulation2.json");
    ImGui::TextWrapped("orbital_simulation3.json");
}

namespace {
    struct AutoRegister {
            AutoRegister()
            {
                ui::registerTemplateContent(ui::templateType::LOAD_INTERFACE,
                                            [] { return std::make_unique<ui::LoadInterfaceContent>(); });
            }
    } autoRegister;
} // namespace

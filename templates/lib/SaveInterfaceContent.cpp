#include "FrameContent.hpp"
#include "SaveInterfaceContent.hpp"
#include "TemplateContentFactory.hpp"
#include "TemplateType.hpp"

static char name[128] = "";

void ui::SaveInterfaceContent::_renderContent(worldData& data)
{
    ImGui::TextUnformatted("Filename :");
    ImGui::Separator();

    ImGui::Spacing();
    
    ImGui::InputText("##name", name, sizeof(name));
    if (ImGui::Button("Save")) {
        // TODO: save
    }
}

namespace {
    struct AutoRegister {
            AutoRegister()
            {
                ui::registerTemplateContent(ui::templateType::SAVE_INTERFACE,
                                            [] { return std::make_unique<ui::SaveInterfaceContent>(); });
            }
    } autoRegister;
} // namespace

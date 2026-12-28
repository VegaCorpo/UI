#pragma once

#include "ITemplateContent.hpp"
#include "WorldData.hpp"

namespace ui {
    class BaseTemplateContent : public ITemplateContent {
        public:
            BaseTemplateContent() = default;
            ~BaseTemplateContent() override = default;
            void renderWidgets(const std::string &windowTitle,
                                const frameContent &content,
                                worldData &data) final;
            ImGuiWindowFlags lockBtn() {
                const ImGuiWindowFlags flags = this->_locked
                ? (ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse)
                : ImGuiWindowFlags_None;
                return flags;
            }

        private:
            virtual void _renderContent(worldData &data);

            std::optional<common::BodyAdd> _draft;
            struct UpdateDraft {
                size_t id = 0;
                common::components::Name name{};
                common::components::Mass mass{};
                common::components::Radius radius{};
                common::components::Position position{};
                common::components::Velocity velocity{};
            };

            bool _loadUpdateDraft(const worldData &data, size_t id);
            std::optional<common::BodyPatch> _buildPatch() const;

            std::optional<UpdateDraft> _original;
            std::optional<UpdateDraft> _edited;

            bool _locked = false;
            std::optional<size_t> _selectedEntityId;


            void _selectDeleteMenu(const std::vector<size_t> &ids, ui::worldData &data);
            void _selectUpdateMenu(const std::vector<size_t> &ids, ui::worldData &data);

            void _creationTab(worldData &data);
            void _updateTab(worldData &data);
            void _deleteTab(worldData &data);


    };
}
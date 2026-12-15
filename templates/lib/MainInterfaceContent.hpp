#pragma once

#include "BaseTemplateContent.hpp"
#include "TemplateContentFactory.hpp"
#include "WorldData.hpp"

namespace ui {
    class MainInterfaceContent : public BaseTemplateContent {
        private:
            void _renderContent(worldData &data) override;

            void _renderFileTab(worldData &data);
            void _renderMenuTab(worldData &data);
            void _renderHelpTab();
    };
}
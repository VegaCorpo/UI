#pragma once

#include <array>
#include "BaseTemplateContent.hpp"

namespace ui {

    class SaveInterfaceContent : public BaseTemplateContent {
        private:
            void _renderContent(worldData& data) override;
    };

} // namespace ui

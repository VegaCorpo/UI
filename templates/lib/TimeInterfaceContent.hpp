#pragma once

#include <array>
#include "BaseTemplateContent.hpp"

namespace ui {

class TimeInterfaceContent : public BaseTemplateContent {
    private:

        void _renderContent(worldData &data) override;

        static constexpr int MIN_DAYS = 1;
        static constexpr int MAX_DAYS = 365;
        static constexpr double SECONDS_PER_DAY = 86400.0;

        int _days = 1;
        bool _isInit = false;
    };

} // namespace ui
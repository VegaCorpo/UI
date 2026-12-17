#pragma once

#include <array>
#include "BaseTemplateContent.hpp"

namespace ui {

class TimeInterfaceContent : public BaseTemplateContent {
    private:

        void _renderContent(worldData &data) override;

        static void _renderTimeScale(worldData &data);
        [[nodiscard]] static bool _renderDaysInputs(int &days);
        [[nodiscard]] static int _publishedDays(const common::PublishedDataCore &core);

        static constexpr int MIN_DAYS = 1;
        static constexpr int MAX_DAYS = 365;
        static constexpr float INPUT_WIDTH_IN_FONT_SIZES = 5.0f;
    };

} // namespace ui
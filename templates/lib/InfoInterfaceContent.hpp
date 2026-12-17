#pragma once
#include "BaseTemplateContent.hpp"

namespace ui {
    class InfoInterfaceContent : public BaseTemplateContent {
        public:
            void selectMenu(const std::vector<size_t> &ids, ui::worldData &data);

        private:
            void _renderContent(worldData &data) override;
            std::optional<size_t> _selectedEntityId;

            void _ensureSelection(const std::vector<size_t> &ids);
            static void _renderFollowedBody(const worldData &data);

            static constexpr const char *FOLLOWED_NONE_LABEL = "Followed: none";
            static constexpr const char *FOLLOWED_BODY_FORMAT = "Followed: Entity %zu";
    };
}
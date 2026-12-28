#pragma once

#include <string>
#include <types/BodyEdit.hpp>
#include <vector>

namespace ui {

    std::vector<common::BodyAdd> loadPresets(const std::string &path);
} // namespace ui
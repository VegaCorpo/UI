#include "PresetLoader.hpp"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <types/BodyEdit.hpp>

namespace {

template <typename V>
void readVec3(const nlohmann::json &item, const char *key, V &out)
{
    if (!item.contains(key)) {
        return;
    }
    const auto &arr = item[key];
    if (!arr.is_array() || arr.size() != 3) {
        throw std::runtime_error(std::string(key) + " must be an array of 3 numbers");
    }
    out.x = arr[0].get<double>();
    out.y = arr[1].get<double>();
    out.z = arr[2].get<double>();
}

common::BodyAdd parsePreset(const nlohmann::json &item)
{
    common::BodyAdd preset{};

    const std::string label = item.at("label").get<std::string>();
    std::snprintf(preset.body.name.value, sizeof(preset.body.name.value), "%s", label.c_str());


    if (item.contains("mass")) {
        preset.body.mass.mantissa = item["mass"].at("mantissa").get<float>();
        preset.body.mass.exponent = item["mass"].at("exponent").get<int>();
    }

    if (item.contains("texture") && !item["texture"].is_null()) {
        const std::string texture = item["texture"].get<std::string>();
        std::snprintf(preset.body.texture.path, sizeof(preset.body.texture.path), "%s", texture.c_str());
    }
    preset.body.radius.value = item.value("radius", 0.0);

    readVec3(item, "position", preset.body.position);
    readVec3(item, "velocity", preset.body.velocity);
    readVec3(item, "acceleration", preset.body.acceleration);

    return preset;
}

} // namespace

std::vector<common::BodyAdd> ui::loadPresets(const std::string &path)
{
    std::vector<common::BodyAdd> result;

    std::ifstream file(path);
    if (!file) {
        std::cerr << "Presets: cannot open " << path << std::endl;
        return result;
    }

    const auto root = nlohmann::json::parse(file, nullptr, false);
    if (root.is_discarded() || !root.contains("presets") || !root["presets"].is_array()) {
        std::cerr << "Presets: invalid format in " << path << std::endl;
        return result;
    }

    for (const auto &item : root["presets"]) {
        try {
            result.push_back(parsePreset(item));
        } catch (const std::exception &e) {
            std::cerr << "Presets: entry skipped (" << e.what() << ")" << std::endl;
        }
    }
    return result;
}